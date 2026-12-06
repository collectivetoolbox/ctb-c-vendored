pub(crate) mod utf8 {
    use boa_engine::JsString;
    use boa_engine::string::CodePoint;

    pub(crate) fn encode(input: &JsString) -> Vec<u8> {
        input
            .code_points()
            .flat_map(|s| match s {
                CodePoint::Unicode(c) => c.to_string().as_bytes().to_vec(),
                CodePoint::UnpairedSurrogate(_) => "\u{FFFD}".as_bytes().to_vec(),
            })
            .collect()
    }

    pub(crate) fn decode(mut input: &[u8], strip_bom: bool) -> JsString {
        if strip_bom {
            input = input.strip_prefix(&[0xEF, 0xBB, 0xBF]).unwrap_or(input);
        }
        let string = String::from_utf8_lossy(input);
        JsString::from(string.as_ref())
    }
}

pub(crate) mod utf16le {
    use boa_engine::{JsString, js_string};

    pub(crate) fn decode(mut input: &[u8], strip_bom: bool) -> JsString {
        if strip_bom {
            input = input.strip_prefix(&[0xFF, 0xFE]).unwrap_or(input);
        }

        // After this point, input is of even length.
        let dangling = if input.len().is_multiple_of(2) {
            false
        } else {
            input = &input[0..input.len() - 1];
            true
        };

        let units: Vec<u16> = input
            .chunks_exact(2)
            .map(|c| u16::from_le_bytes([c[0], c[1]]))
            .collect();

        if dangling {
            JsString::from(&[JsString::from(units.as_slice()), js_string!("\u{FFFD}")])
        } else {
            JsString::from(units.as_slice())
        }
    }
}

pub(crate) mod utf16be {
    use boa_engine::{JsString, js_string};

    pub(crate) fn decode(mut input: Vec<u8>, strip_bom: bool) -> JsString {
        if strip_bom && input.starts_with(&[0xFE, 0xFF]) {
            input.drain(..2);
        }

        let mut input = input.as_slice();
        // After this point, input is of even length.
        let dangling = if input.len().is_multiple_of(2) {
            false
        } else {
            input = &input[0..input.len() - 1];
            true
        };

        let units: Vec<u16> = input
            .chunks_exact(2)
            .map(|c| u16::from_be_bytes([c[0], c[1]]))
            .collect();

        if dangling {
            JsString::from(&[JsString::from(units.as_slice()), js_string!("\u{FFFD}")])
        } else {
            JsString::from(units.as_slice())
        }
    }
}
