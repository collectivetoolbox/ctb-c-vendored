use super::parse::{DisplayInfo, Protocol};
use super::Error;

use std::env;
use std::fs::File;
use std::io::{BufReader, ErrorKind, Read};
use std::net::{IpAddr, Ipv4Addr, Ipv6Addr, ToSocketAddrs};
use std::path::{Path, PathBuf};

const FAMILY_INTERNET: u16 = 0;
const FAMILY_SERVER_INTERPRETED: u16 = 5;
const FAMILY_INTERNET6: u16 = 6;
const FAMILY_LOCAL: u16 = 256;
const FAMILY_WILD: u16 = 65535;

const MIT_MAGIC_COOKIE_1: &[u8] = b"MIT-MAGIC-COOKIE-1";

#[derive(Debug, Clone, Default, PartialEq, Eq)]
pub struct Entry {
    pub family: u16,
    pub address: Vec<u8>,
    pub number: Vec<u8>,
    pub name: Vec<u8>,
    pub data: Vec<u8>,
}

impl Entry {
    pub fn empty() -> Self {
        Self::default()
    }
}

fn read_u16_be<R: Read>(reader: &mut R) -> std::io::Result<Option<u16>> {
    let mut first = [0u8; 1];
    match reader.read(&mut first)? {
        0 => return Ok(None),
        1 => {}
        _ => unreachable!(),
    }
    let mut second = [0u8; 1];
    reader.read_exact(&mut second)?;
    Ok(Some(u16::from_be_bytes([first[0], second[0]])))
}

fn read_counted_bytes<R: Read>(reader: &mut R) -> std::io::Result<Vec<u8>> {
    let mut len_buf = [0u8; 2];
    reader.read_exact(&mut len_buf)?;
    let len = u16::from_be_bytes(len_buf) as usize;
    let mut buf = vec![0u8; len];
    reader.read_exact(&mut buf)?;
    Ok(buf)
}

pub fn parse_entries_from_reader<R: Read>(mut reader: R) -> Vec<Entry> {
    let mut entries = Vec::new();
    loop {
        let family = match read_u16_be(&mut reader) {
            Ok(Some(f)) => f,
            Ok(None) | Err(_) => break,
        };
        let Ok(address) = read_counted_bytes(&mut reader) else {
            break;
        };
        let Ok(number) = read_counted_bytes(&mut reader) else {
            break;
        };
        let Ok(name) = read_counted_bytes(&mut reader) else {
            break;
        };
        let Ok(data) = read_counted_bytes(&mut reader) else {
            break;
        };
        entries.push(Entry {
            family,
            address,
            number,
            name,
            data,
        });
    }
    entries
}

pub fn resolve_xauthority_path() -> Option<PathBuf> {
    if let Some(xauth) = env::var_os("XAUTHORITY") {
        if !xauth.is_empty() {
            return Some(PathBuf::from(xauth));
        }
    }
    if let Some(home) = env::var_os("HOME").filter(|h| !h.is_empty()) {
        return Some(PathBuf::from(home).join(".Xauthority"));
    }
    if let Some(profile) = env::var_os("USERPROFILE").filter(|h| !h.is_empty()) {
        return Some(PathBuf::from(profile).join(".Xauthority"));
    }
    None
}

fn local_hostname() -> Option<Vec<u8>> {
    #[cfg(unix)]
    {
        extern "C" {
            fn gethostname(name: *mut u8, len: usize) -> i32;
        }
        let mut buf = [0u8; 256];
        // SAFETY: `buf` is a valid mutable byte buffer of length 256.
        let rc = unsafe { gethostname(buf.as_mut_ptr(), buf.len()) };
        if rc == 0 {
            let len = buf.iter().position(|&b| b == 0).unwrap_or(buf.len());
            if len > 0 {
                return Some(buf[..len].to_vec());
            }
        }
    }
    if let Ok(host) = env::var("HOSTNAME") {
        if !host.is_empty() {
            return Some(host.into_bytes());
        }
    }
    if let Ok(contents) = std::fs::read_to_string("/etc/hostname") {
        let trimmed = contents.trim();
        if !trimmed.is_empty() {
            return Some(trimmed.as_bytes().to_vec());
        }
    }
    None
}

fn short_hostname(host: &[u8]) -> &[u8] {
    match host.iter().position(|&b| b == b'.') {
        Some(pos) if pos > 0 => &host[..pos],
        _ => host,
    }
}

fn hostnames_match(a: &[u8], b: &[u8]) -> bool {
    a.eq_ignore_ascii_case(b) || short_hostname(a).eq_ignore_ascii_case(short_hostname(b))
}

fn score_entry(
    entry: &Entry,
    info: &DisplayInfo,
    local_host: Option<&[u8]>,
    resolved_ips: &[IpAddr],
) -> Option<u32> {
    let disp_bytes = info.display.to_string().into_bytes();
    let display_score = if entry.number == disp_bytes {
        100
    } else if entry.number.is_empty() {
        20
    } else {
        return None;
    };

    let proto_bonus = if entry.name == MIT_MAGIC_COOKIE_1 {
        10
    } else if !entry.name.is_empty() {
        2
    } else {
        0
    };

    let family_score = match info.protocol {
        Protocol::UnixSocket => match entry.family {
            FAMILY_LOCAL => {
                let explicit_host = if !info.host.is_empty() && !info.host.starts_with('/') {
                    Some(info.host.as_bytes())
                } else {
                    None
                };
                if explicit_host.is_some_and(|h| hostnames_match(&entry.address, h))
                    || local_host.is_some_and(|h| hostnames_match(&entry.address, h))
                    || entry.address.eq_ignore_ascii_case(b"localhost")
                {
                    50
                } else {
                    // Fallback for container/VM hostname drift when a FamilyLocal cookie exists
                    // for this exact display number.
                    15
                }
            }
            FAMILY_WILD => 40,
            FAMILY_SERVER_INTERPRETED => 30,
            FAMILY_INTERNET if entry.address == Ipv4Addr::LOCALHOST.octets() => 25,
            FAMILY_INTERNET6 if entry.address == Ipv6Addr::LOCALHOST.octets() => 25,
            _ => return None,
        },
        Protocol::TcpSocket => {
            let is_loopback = info.host.is_empty()
                || info.host.eq_ignore_ascii_case("localhost")
                || resolved_ips.iter().any(IpAddr::is_loopback);
            match entry.family {
                FAMILY_INTERNET => {
                    let matches_ip = resolved_ips.iter().any(|ip| match ip {
                        IpAddr::V4(v4) => entry.address == v4.octets(),
                        IpAddr::V6(_) => false,
                    }) || (is_loopback && entry.address == Ipv4Addr::LOCALHOST.octets());
                    if matches_ip {
                        50
                    } else {
                        return None;
                    }
                }
                FAMILY_INTERNET6 => {
                    let matches_ip6 = resolved_ips.iter().any(|ip| match ip {
                        IpAddr::V6(v6) => entry.address == v6.octets(),
                        IpAddr::V4(_) => false,
                    }) || (is_loopback && entry.address == Ipv6Addr::LOCALHOST.octets());
                    if matches_ip6 {
                        50
                    } else {
                        return None;
                    }
                }
                FAMILY_LOCAL if is_loopback => {
                    if local_host.is_some_and(|h| hostnames_match(&entry.address, h))
                        || entry.address.eq_ignore_ascii_case(b"localhost")
                    {
                        45
                    } else {
                        15
                    }
                }
                FAMILY_LOCAL if hostnames_match(&entry.address, info.host.as_bytes()) => 45,
                FAMILY_WILD => 40,
                FAMILY_SERVER_INTERPRETED => 30,
                _ => return None,
            }
        }
    };

    Some(display_score + family_score + proto_bonus)
}

pub fn select_best_entry(
    entries: &[Entry],
    info: &DisplayInfo,
    local_host: Option<&[u8]>,
    resolved_ips: &[IpAddr],
) -> Option<Entry> {
    let mut best: Option<(u32, &Entry)> = None;
    for entry in entries {
        if let Some(score) = score_entry(entry, info, local_host, resolved_ips) {
            if best.is_none_or(|(best_score, _)| score > best_score) {
                best = Some((score, entry));
            }
        }
    }
    best.map(|(_, e)| e.clone())
}

fn resolve_target_ips(info: &DisplayInfo) -> Vec<IpAddr> {
    if info.protocol != Protocol::TcpSocket {
        return Vec::new();
    }
    if info.host.is_empty() {
        return vec![IpAddr::V4(Ipv4Addr::LOCALHOST)];
    }
    if let Ok(ip) = info.host.parse::<IpAddr>() {
        return vec![ip];
    }
    if let Ok(addrs) = (info.host.as_str(), 6000u16).to_socket_addrs() {
        return addrs.map(|sa| sa.ip()).collect();
    }
    Vec::new()
}

pub fn lookup_from_path(path: &Path, info: Option<&DisplayInfo>) -> Result<Entry, Error> {
    let file = match File::open(path) {
        Ok(f) => f,
        Err(err)
            if matches!(
                err.kind(),
                ErrorKind::NotFound | ErrorKind::PermissionDenied
            ) =>
        {
            // Missing or inaccessible .Xauthority (e.g. unauthenticated display, `xhost +local:`,
            // or `SI:localuser:` across users) falls back to empty auth in SetupRequest.
            return Ok(Entry::empty());
        }
        Err(_) => return Ok(Entry::empty()),
    };

    let entries = parse_entries_from_reader(BufReader::new(file));
    if entries.is_empty() {
        return Ok(Entry::empty());
    }

    if let Some(info) = info {
        let host = local_hostname();
        let ips = resolve_target_ips(info);
        Ok(select_best_entry(&entries, info, host.as_deref(), &ips).unwrap_or_else(Entry::empty))
    } else {
        Ok(entries
            .into_iter()
            .find(|e| e.name == MIT_MAGIC_COOKIE_1)
            .unwrap_or_else(Entry::empty))
    }
}

pub fn entry_for_display(info: Option<&DisplayInfo>) -> Result<Entry, Error> {
    let Some(path) = resolve_xauthority_path() else {
        return Ok(Entry::empty());
    };
    lookup_from_path(&path, info)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn encode_entry(
        family: u16,
        address: &[u8],
        number: &[u8],
        name: &[u8],
        data: &[u8],
    ) -> Vec<u8> {
        let mut out = Vec::new();
        out.extend_from_slice(&family.to_be_bytes());
        for field in [address, number, name, data] {
            out.extend_from_slice(&(field.len() as u16).to_be_bytes());
            out.extend_from_slice(field);
        }
        out
    }

    #[test]
    fn parses_multiple_entries_and_selects_matching_display() {
        let mut blob = Vec::new();
        blob.extend_from_slice(&encode_entry(
            FAMILY_LOCAL,
            b"workstation",
            b"10",
            MIT_MAGIC_COOKIE_1,
            b"cookie-disp-10!!",
        ));
        blob.extend_from_slice(&encode_entry(
            FAMILY_WILD,
            b"",
            b"0",
            MIT_MAGIC_COOKIE_1,
            b"cookie-wild-0!!!",
        ));
        blob.extend_from_slice(&encode_entry(
            FAMILY_LOCAL,
            b"workstation.local",
            b"0",
            MIT_MAGIC_COOKIE_1,
            b"cookie-local-0!!",
        ));

        let entries = parse_entries_from_reader(&blob[..]);
        assert_eq!(entries.len(), 3);

        let disp0 = DisplayInfo::new(String::new(), Protocol::UnixSocket, 0, 0);
        let chosen0 = select_best_entry(&entries, &disp0, Some(b"workstation"), &[]).unwrap();
        assert_eq!(chosen0.data, b"cookie-local-0!!");

        let disp10 = DisplayInfo::new(String::new(), Protocol::UnixSocket, 10, 0);
        let chosen10 = select_best_entry(&entries, &disp10, Some(b"workstation"), &[]).unwrap();
        assert_eq!(chosen10.data, b"cookie-disp-10!!");

        let disp99 = DisplayInfo::new(String::new(), Protocol::UnixSocket, 99, 0);
        assert!(select_best_entry(&entries, &disp99, Some(b"workstation"), &[]).is_none());
    }

    #[test]
    fn matches_tcp_loopback_against_inet_and_local_entries() {
        let mut blob = Vec::new();
        blob.extend_from_slice(&encode_entry(
            FAMILY_LOCAL,
            b"mybox",
            b"11",
            MIT_MAGIC_COOKIE_1,
            b"ssh-local-cookie",
        ));
        blob.extend_from_slice(&encode_entry(
            FAMILY_INTERNET,
            &[127, 0, 0, 1],
            b"12",
            MIT_MAGIC_COOKIE_1,
            b"tcp-loop-cookie!",
        ));
        let entries = parse_entries_from_reader(&blob[..]);

        let ssh_disp = DisplayInfo::new("localhost".to_string(), Protocol::TcpSocket, 11, 0);
        let chosen_ssh = select_best_entry(
            &entries,
            &ssh_disp,
            Some(b"mybox"),
            &[IpAddr::V4(Ipv4Addr::LOCALHOST)],
        )
        .unwrap();
        assert_eq!(chosen_ssh.data, b"ssh-local-cookie");

        let tcp_disp = DisplayInfo::new("127.0.0.1".to_string(), Protocol::TcpSocket, 12, 0);
        let chosen_tcp = select_best_entry(
            &entries,
            &tcp_disp,
            Some(b"mybox"),
            &[IpAddr::V4(Ipv4Addr::LOCALHOST)],
        )
        .unwrap();
        assert_eq!(chosen_tcp.data, b"tcp-loop-cookie!");
    }

    #[test]
    fn readonly_and_missing_xauthority_files_succeed() {
        let dir = std::env::temp_dir().join(format!("yaxi-xauth-test-{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&dir);
        std::fs::create_dir_all(&dir).unwrap();

        let missing = dir.join("nonexistent-Xauthority");
        let disp = DisplayInfo::new(String::new(), Protocol::UnixSocket, 0, 0);
        assert_eq!(lookup_from_path(&missing, Some(&disp)).unwrap(), Entry::empty());

        let ro_path = dir.join("readonly-Xauthority");
        let raw = encode_entry(
            FAMILY_WILD,
            b"",
            b"0",
            MIT_MAGIC_COOKIE_1,
            b"0123456789abcdef",
        );
        std::fs::write(&ro_path, &raw).unwrap();
        #[cfg(unix)]
        {
            use std::os::unix::fs::PermissionsExt;
            std::fs::set_permissions(&ro_path, std::fs::Permissions::from_mode(0o400)).unwrap();
        }
        let loaded = lookup_from_path(&ro_path, Some(&disp)).unwrap();
        assert_eq!(loaded.data, b"0123456789abcdef");

        #[cfg(unix)]
        {
            use std::os::unix::fs::PermissionsExt;
            let _ = std::fs::set_permissions(&ro_path, std::fs::Permissions::from_mode(0o600));
        }
        let _ = std::fs::remove_dir_all(&dir);
    }
}
