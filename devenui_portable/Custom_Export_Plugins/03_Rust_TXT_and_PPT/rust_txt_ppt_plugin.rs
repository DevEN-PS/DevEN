//! DevEN Custom Result Exporter Plugin #3 — Pure Rust (No external crates)
//! Compile: rustc --crate-type cdylib -O rust_txt_ppt_plugin.rs -o deven_rust_txt_ppt.dll
//! Formats: Detailed ASCII Engineering Report (.txt) + Executive PowerPoint Slide Deck (.pptx)

use std::collections::BTreeMap;
use std::ffi::{CStr, CString};
use std::os::raw::{c_char, c_int, c_void};

#[repr(C)]
pub struct DevEnHostApiV1 {
    pub struct_size: u32,
    pub api_version: u32,
    pub deven_db_path: *const c_char,
    pub case_json: *const c_char,
    pub case_json_len: u64,
    pub log_message: Option<extern "C" fn(*mut c_void, i32, *const c_char)>,
    pub query_sql_json: Option<extern "C" fn(*mut c_void, *const c_char, *mut c_char, u64, *mut u64) -> i32>,
    pub get_table_json: Option<extern "C" fn(*mut c_void, *const c_char, *mut u64) -> *const c_char>,
    pub free_host_string: Option<extern "C" fn(*mut c_void, *const c_char)>,
    pub get_bus_count: Option<extern "C" fn(*mut c_void) -> i32>,
    pub get_branch_count: Option<extern "C" fn(*mut c_void) -> i32>,
    pub get_gen_count: Option<extern "C" fn(*mut c_void) -> i32>,
    pub get_load_count: Option<extern "C" fn(*mut c_void) -> i32>,
    pub is_solved: Option<extern "C" fn(*mut c_void) -> i32>,
    pub user_ctx: *mut c_void,
}

fn query_sql(h: &DevEnHostApiV1, sql: &str) -> String {
    let Some(qfn) = h.query_sql_json else { return "[]".into(); };
    let Ok(csql) = CString::new(sql) else { return "[]".into(); };
    let mut cap = 65536u64;
    let mut buf = vec![0u8; cap as usize];
    let mut written = 0u64;
    let mut rc = qfn(h.user_ctx, csql.as_ptr(), buf.as_mut_ptr() as *mut c_char, cap, &mut written);
    if rc > 0 {
        cap = (rc as u64).max(written + 1) + 256;
        buf.resize(cap as usize, 0);
        rc = qfn(h.user_ctx, csql.as_ptr(), buf.as_mut_ptr() as *mut c_char, cap, &mut written);
    }
    if rc != 0 { return "[]".into(); }
    let end = buf.iter().position(|&b| b == 0).unwrap_or(written as usize);
    String::from_utf8_lossy(&buf[..end]).to_string()
}

fn get_tbl(h: &DevEnHostApiV1, name: &str) -> String {
    let Some(gfn) = h.get_table_json else { return "{}".into(); };
    let Ok(cn) = CString::new(name) else { return "{}".into(); };
    let mut len = 0u64;
    let ptr = gfn(h.user_ctx, cn.as_ptr(), &mut len);
    if ptr.is_null() { return "{}".into(); }
    let s = unsafe { CStr::from_ptr(ptr) }.to_string_lossy().to_string();
    if let Some(ffn) = h.free_host_string {
        ffn(h.user_ctx, ptr);
    }
    s
}

fn parse_flat_objects(json: &str) -> Vec<BTreeMap<String, String>> {
    let b = json.as_bytes();
    let n = b.len();
    let mut i = 0usize;
    let mut out = Vec::new();
    while i < n {
        while i < n && b[i] != b'{' { i += 1; }
        if i >= n { break; }
        i += 1;
        let mut obj = BTreeMap::new();
        while i < n && b[i] != b'}' {
            while i < n && (b[i].is_ascii_whitespace() || b[i] == b',') { i += 1; }
            if i >= n || b[i] == b'}' { break; }
            if b[i] != b'"' { i += 1; continue; }
            i += 1;
            let k0 = i;
            while i < n && b[i] != b'"' {
                if b[i] == b'\\' && i + 1 < n { i += 2; } else { i += 1; }
            }
            let key = String::from_utf8_lossy(&b[k0..i.min(n)]).to_string();
            if i < n && b[i] == b'"' { i += 1; }
            while i < n && (b[i].is_ascii_whitespace() || b[i] == b':') { i += 1; }
            let val = if i < n && b[i] == b'"' {
                i += 1;
                let v0 = i;
                while i < n && b[i] != b'"' {
                    if b[i] == b'\\' && i + 1 < n { i += 2; } else { i += 1; }
                }
                let s = String::from_utf8_lossy(&b[v0..i.min(n)]).to_string();
                if i < n && b[i] == b'"' { i += 1; }
                s
            } else {
                let v0 = i;
                while i < n && b[i] != b',' && b[i] != b'}' && !b[i].is_ascii_whitespace() { i += 1; }
                String::from_utf8_lossy(&b[v0..i.min(n)]).to_string()
            };
            if !key.is_empty() { obj.insert(key, val); }
        }
        if i < n && b[i] == b'}' { i += 1; }
        if !obj.is_empty() { out.push(obj); }
    }
    out
}

fn get_f(m: &BTreeMap<String, String>, k: &str, d: f64) -> f64 {
    m.get(k).and_then(|v| v.parse::<f64>().ok()).unwrap_or(d)
}

fn get_s<'a>(m: &'a BTreeMap<String, String>, k: &str, d: &'a str) -> &'a str {
    m.get(k).map(|s| s.as_str()).filter(|s| *s != "null" && !s.is_empty()).unwrap_or(d)
}

fn write_txt_report(h: &DevEnHostApiV1, out_path: &str) -> Result<(), String> {
    let sum_objs = parse_flat_objects(&get_tbl(h, "summary"));
    let sum = sum_objs.first().cloned().unwrap_or_default();
    let buses = parse_flat_objects(&query_sql(h,
        "SELECT b.bus_id, b.name, b.base_kv, COALESCE(r.vm_pu, b.vm) AS vm_pu, COALESCE(r.va_deg, b.va) AS va_deg FROM buses b LEFT JOIN results_buses r ON r.bus_id=b.bus_id ORDER BY b.bus_id"));
    let branches = parse_flat_objects(&query_sql(h,
        "SELECT br.from_bus, br.to_bus, br.ckt, br.is_transformer, COALESCE(r.p_from_mw,0) AS p_from_mw, COALESCE(r.loss_p_mw,0) AS loss_p_mw, COALESCE(r.loading_pct,0) AS loading_pct FROM branches br LEFT JOIN results_branches r ON r.from_bus=br.from_bus AND r.to_bus=br.to_bus AND trim(r.ckt)=trim(br.ckt) ORDER BY loading_pct DESC"));

    let solved = h.is_solved.map(|f| f(h.user_ctx) != 0).unwrap_or(false);
    let mut s = String::new();
    s.push_str("====================================================================================\n");
    s.push_str("         DevEN PRO (Rust Custom Exporter Plugin #3) — TEXT SUMMARY REPORT\n");
    s.push_str("====================================================================================\n");
    s.push_str(&format!(
        "Solve Status : {}\nTotal Gen    : {:.2} MW\nTotal Load   : {:.2} MW\nLosses       : {:.2} MW\nVoltage Range: {:.4} pu .. {:.4} pu\nBuses / Brs  : {} / {}\n\n",
        if solved { "CONVERGED / SOLVED" } else { "UNSOLVED" },
        get_f(&sum, "total_gen_mw", 0.0),
        get_f(&sum, "total_load_mw", 0.0),
        get_f(&sum, "total_losses_mw", 0.0),
        get_f(&sum, "min_v_pu", 0.0),
        get_f(&sum, "max_v_pu", 0.0),
        buses.len(),
        branches.len(),
    ));

    s.push_str("------------------------------------------------------------------------------------\n");
    s.push_str("BUS ID   NAME               BASE kV      V (pu)    ANG (deg)  ALERT\n");
    s.push_str("------------------------------------------------------------------------------------\n");
    for b in &buses {
        let vm = get_f(b, "vm_pu", 1.0);
        let flag = if vm < 0.95 { "LOW (<0.95)" } else if vm > 1.05 { "HIGH (>1.05)" } else { "OK" };
        s.push_str(&format!(
            "{:<8} {:<18.18} {:>7.1}    {:>8.4}    {:>9.2}  {}\n",
            get_s(b, "bus_id", "0"),
            get_s(b, "name", "BUS"),
            get_f(b, "base_kv", 0.0),
            vm,
            get_f(b, "va_deg", 0.0),
            flag
        ));
    }

    s.push_str("\n------------------------------------------------------------------------------------\n");
    s.push_str("FROM -> TO        CKT  KIND   P_FWD (MW)    LOSS (MW)   LOADING %   STATUS\n");
    s.push_str("------------------------------------------------------------------------------------\n");
    for r in branches.iter().take(100) {
        let ldg = get_f(r, "loading_pct", 0.0);
        let st = if ldg > 100.0 { "OVERLOADED" } else if ldg > 80.0 { "HEAVY" } else { "NORMAL" };
        let link = format!("{}->{}", get_s(r, "from_bus", "0"), get_s(r, "to_bus", "0"));
        s.push_str(&format!(
            "{:<17} {:<4} {:<5} {:>10.2}   {:>10.2}   {:>8.1}%   {}\n",
            link,
            get_s(r, "ckt", "1"),
            if get_f(r, "is_transformer", 0.0) > 0.5 { "XFMR" } else { "LINE" },
            get_f(r, "p_from_mw", 0.0),
            get_f(r, "loss_p_mw", 0.0),
            ldg,
            st
        ));
    }
    std::fs::write(out_path, s.as_bytes()).map_err(|e| e.to_string())
}

// ---------------- Minimal Dependency-Free CRC32 + Stored ZIP Builder (.pptx) ----------------

fn crc32_ieee(data: &[u8]) -> u32 {
    let mut crc = 0xFFFF_FFFFu32;
    for &byte in data {
        crc ^= byte as u32;
        for _ in 0..8 {
            let mask = (crc & 1).wrapping_neg();
            crc = (crc >> 1) ^ (0xEDB8_8320 & mask);
        }
    }
    !crc
}

fn build_stored_zip(entries: &[(&str, &[u8])]) -> Vec<u8> {
    let mut out = Vec::new();
    let mut cd = Vec::new();
    for &(name, data) in entries {
        let nb = name.as_bytes();
        let crc = crc32_ieee(data);
        let len = data.len() as u32;
        let offset = out.len() as u32;

        out.extend_from_slice(&0x0403_4B50u32.to_le_bytes());
        out.extend_from_slice(&20u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes()); // Stored
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(&crc.to_le_bytes());
        out.extend_from_slice(&len.to_le_bytes());
        out.extend_from_slice(&len.to_le_bytes());
        out.extend_from_slice(&(nb.len() as u16).to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(nb);
        out.extend_from_slice(data);

        cd.extend_from_slice(&0x0201_4B50u32.to_le_bytes());
        cd.extend_from_slice(&20u16.to_le_bytes()); // version made by
        cd.extend_from_slice(&20u16.to_le_bytes()); // version needed
        cd.extend_from_slice(&0u16.to_le_bytes());  // flags
        cd.extend_from_slice(&0u16.to_le_bytes());  // compression
        cd.extend_from_slice(&0u16.to_le_bytes());  // mod time
        cd.extend_from_slice(&0u16.to_le_bytes());  // mod date
        cd.extend_from_slice(&crc.to_le_bytes());
        cd.extend_from_slice(&len.to_le_bytes());
        cd.extend_from_slice(&len.to_le_bytes());
        cd.extend_from_slice(&(nb.len() as u16).to_le_bytes());
        cd.extend_from_slice(&0u16.to_le_bytes());
        cd.extend_from_slice(&0u16.to_le_bytes());
        cd.extend_from_slice(&0u16.to_le_bytes());
        cd.extend_from_slice(&0u16.to_le_bytes());
        cd.extend_from_slice(&0u32.to_le_bytes());
        cd.extend_from_slice(&offset.to_le_bytes());
        cd.extend_from_slice(nb);
    }
    let cd_offset = out.len() as u32;
    let cd_size = cd.len() as u32;
    let cnt = entries.len() as u16;
    out.extend_from_slice(&cd);
    out.extend_from_slice(&0x0605_4B50u32.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes());
    out.extend_from_slice(&cnt.to_le_bytes());
    out.extend_from_slice(&cnt.to_le_bytes());
    out.extend_from_slice(&cd_size.to_le_bytes());
    out.extend_from_slice(&cd_offset.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes());
    out
}

fn xml_esc(s: &str) -> String {
    s.replace('&', "&amp;").replace('<', "&lt;").replace('>', "&gt;").replace('"', "&quot;")
}

fn ppt_slide_xml(title: &str, lines: &[String]) -> String {
    let mut paras = String::new();
    for line in lines {
        paras.push_str(&format!(
            r#"<a:p><a:r><a:rPr lang="en-US" sz="1400"/><a:t>{}</a:t></a:r></a:p>"#,
            xml_esc(line)
        ));
    }
    format!(
        r#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<p:sld xmlns:a="http://schemas.openxmlformats.org/drawingml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships" xmlns:p="http://schemas.openxmlformats.org/presentationml/2006/main">
<p:cSld><p:spTree>
<p:nvGrpSpPr><p:cNvPr id="1" name=""/><p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr/>
<p:sp>
  <p:nvSpPr><p:cNvPr id="2" name="Title"/><p:cNvSpPr><a:spLocks noGrp="1"/></p:cNvSpPr><p:nvPr><p:ph type="title"/></p:nvPr></p:nvSpPr>
  <p:spPr><a:xfrm><a:off x="457200" y="274320"/><a:ext cx="8229600" cy="760000"/></a:xfrm><a:prstGeom prst="rect"><a:avLst/></a:prstGeom><a:solidFill><a:srgbClr val="107C41"/></a:solidFill></p:spPr>
  <p:txBody><a:bodyPr/><a:lstStyle/><a:p><a:r><a:rPr lang="en-US" sz="2400" b="1"><a:solidFill><a:srgbClr val="FFFFFF"/></a:solidFill></a:rPr><a:t>{}</a:t></a:r></a:p></p:txBody>
</p:sp>
<p:sp>
  <p:nvSpPr><p:cNvPr id="3" name="Content"/><p:cNvSpPr><a:spLocks noGrp="1"/></p:cNvSpPr><p:nvPr><p:ph idx="1"/></p:nvPr></p:nvSpPr>
  <p:spPr><a:xfrm><a:off x="457200" y="1200000"/><a:ext cx="8229600" cy="5200000"/></a:xfrm><a:prstGeom prst="rect"><a:avLst/></a:prstGeom></p:spPr>
  <p:txBody><a:bodyPr/><a:lstStyle/>{}</p:txBody>
</p:sp>
</p:spTree></p:cSld>
</p:sld>"#,
        xml_esc(title),
        paras
    )
}

fn write_pptx_deck(h: &DevEnHostApiV1, out_path: &str) -> Result<(), String> {
    let sum_objs = parse_flat_objects(&get_tbl(h, "summary"));
    let sum = sum_objs.first().cloned().unwrap_or_default();
    let mut buses = parse_flat_objects(&query_sql(h,
        "SELECT b.bus_id, b.name, COALESCE(r.vm_pu, b.vm) AS vm_pu, COALESCE(r.va_deg, b.va) AS va_deg FROM buses b LEFT JOIN results_buses r ON r.bus_id=b.bus_id"));
    buses.sort_by(|a, b| {
        let da = (get_f(a, "vm_pu", 1.0) - 1.0).abs();
        let db = (get_f(b, "vm_pu", 1.0) - 1.0).abs();
        db.partial_cmp(&da).unwrap_or(std::cmp::Ordering::Equal)
    });
    let branches = parse_flat_objects(&query_sql(h,
        "SELECT from_bus, to_bus, ckt, p_from_mw, loss_p_mw, loading_pct FROM results_branches ORDER BY loading_pct DESC"));

    let solved = h.is_solved.map(|f| f(h.user_ctx) != 0).unwrap_or(false);
    let s1 = ppt_slide_xml("DevEN PRO — Executive Power Flow Summary", &[
        format!("Study Status: {}", if solved { "CONVERGED / SOLVED" } else { "UNSOLVED" }),
        format!("Total Generation: {:.2} MW   ({} Generators)", get_f(&sum, "total_gen_mw", 0.0), get_s(&sum, "generator_count", "0")),
        format!("Total System Load: {:.2} MW   ({} Loads)", get_f(&sum, "total_load_mw", 0.0), get_s(&sum, "load_count", "0")),
        format!("Active Network Losses: {:.2} MW", get_f(&sum, "total_losses_mw", 0.0)),
        format!("Bus Voltage Envelope: {:.4} pu (min)  to  {:.4} pu (max)", get_f(&sum, "min_v_pu", 0.0), get_f(&sum, "max_v_pu", 0.0)),
        format!("Overloaded Branches (>100%): {}", get_s(&sum, "overloaded_branches", "0")),
    ]);

    let mut s2_lines = vec!["Top Buses by Voltage Deviation from 1.0000 pu:".to_string()];
    for b in buses.iter().take(12) {
        s2_lines.push(format!(
            "• Bus {} ({}):  V = {:.4} pu  |  Angle = {:.2} deg",
            get_s(b, "bus_id", "0"), get_s(b, "name", "BUS"), get_f(b, "vm_pu", 1.0), get_f(b, "va_deg", 0.0)
        ));
    }
    let s2 = ppt_slide_xml("Critical Bus Voltage Profile", &s2_lines);

    let mut s3_lines = vec!["Highest Loaded Transmission Lines & Transformers:".to_string()];
    for r in branches.iter().take(12) {
        s3_lines.push(format!(
            "• Branch {} -> {} (ckt {}):  Loading = {:.1}%  |  P = {:.2} MW  |  Loss = {:.2} MW",
            get_s(r, "from_bus", "0"), get_s(r, "to_bus", "0"), get_s(r, "ckt", "1"),
            get_f(r, "loading_pct", 0.0), get_f(r, "p_from_mw", 0.0), get_f(r, "loss_p_mw", 0.0)
        ));
    }
    let s3 = ppt_slide_xml("Branch Loading & Thermal Highlights", &s3_lines);

    let ct = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
<Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
<Default Extension="xml" ContentType="application/xml"/>
<Override PartName="/ppt/presentation.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.presentation.main+xml"/>
<Override PartName="/ppt/slides/slide1.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.slide+xml"/>
<Override PartName="/ppt/slides/slide2.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.slide+xml"/>
<Override PartName="/ppt/slides/slide3.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.slide+xml"/>
<Override PartName="/ppt/slideLayouts/slideLayout1.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.slideLayout+xml"/>
<Override PartName="/ppt/slideMasters/slideMaster1.xml" ContentType="application/vnd.openxmlformats-officedocument.presentationml.slideMaster+xml"/>
</Types>"#;
    let rels = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="ppt/presentation.xml"/>
</Relationships>"#;
    let pres = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<p:presentation xmlns:a="http://schemas.openxmlformats.org/drawingml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships" xmlns:p="http://schemas.openxmlformats.org/presentationml/2006/main">
<p:sldMasterIdLst><p:sldMasterId id="2147483648" r:id="rIdMaster"/></p:sldMasterIdLst>
<p:sldIdLst><p:sldId id="256" r:id="rId1"/><p:sldId id="257" r:id="rId2"/><p:sldId id="258" r:id="rId3"/></p:sldIdLst>
<p:sldSz cx="9144000" cy="6858000" type="screen4x3"/><p:notesSz cx="6858000" cy="9144000"/>
</p:presentation>"#;
    let pres_rels = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slide" Target="slides/slide1.xml"/>
<Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slide" Target="slides/slide2.xml"/>
<Relationship Id="rId3" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slide" Target="slides/slide3.xml"/>
<Relationship Id="rIdMaster" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slideMaster" Target="slideMasters/slideMaster1.xml"/>
</Relationships>"#;
    let sld_rel = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slideLayout" Target="../slideLayouts/slideLayout1.xml"/>
</Relationships>"#;
    let layout = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<p:sldLayout xmlns:a="http://schemas.openxmlformats.org/drawingml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships" xmlns:p="http://schemas.openxmlformats.org/presentationml/2006/main" type="obj"><p:cSld><p:spTree><p:nvGrpSpPr><p:cNvPr id="1" name=""/><p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr/></p:spTree></p:cSld></p:sldLayout>"#;
    let layout_rel = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slideMaster" Target="../slideMasters/slideMaster1.xml"/>
</Relationships>"#;
    let master = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<p:sldMaster xmlns:a="http://schemas.openxmlformats.org/drawingml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships" xmlns:p="http://schemas.openxmlformats.org/presentationml/2006/main"><p:cSld><p:spTree><p:nvGrpSpPr><p:cNvPr id="1" name=""/><p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr><p:grpSpPr/></p:spTree></p:cSld><p:clrMap bg1="lt1" tx1="dk1" bg2="lt2" tx2="dk2" accent1="accent1" accent2="accent2" accent3="accent3" accent4="accent4" accent5="accent5" accent6="accent6" hlink="hlink" folHlink="folHlink"/><p:sldLayoutIdLst><p:sldLayoutId id="2147483649" r:id="rId1"/></p:sldLayoutIdLst></p:sldMaster>"#;
    let master_rel = br#"<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/slideLayout" Target="../slideLayouts/slideLayout1.xml"/>
</Relationships>"#;

    let zip = build_stored_zip(&[
        ("[Content_Types].xml", ct),
        ("_rels/.rels", rels),
        ("ppt/presentation.xml", pres),
        ("ppt/_rels/presentation.xml.rels", pres_rels),
        ("ppt/slides/slide1.xml", s1.as_bytes()),
        ("ppt/slides/slide2.xml", s2.as_bytes()),
        ("ppt/slides/slide3.xml", s3.as_bytes()),
        ("ppt/slides/_rels/slide1.xml.rels", sld_rel),
        ("ppt/slides/_rels/slide2.xml.rels", sld_rel),
        ("ppt/slides/_rels/slide3.xml.rels", sld_rel),
        ("ppt/slideLayouts/slideLayout1.xml", layout),
        ("ppt/slideLayouts/_rels/slideLayout1.xml.rels", layout_rel),
        ("ppt/slideMasters/slideMaster1.xml", master),
        ("ppt/slideMasters/_rels/slideMaster1.xml.rels", master_rel),
    ]);
    std::fs::write(out_path, zip).map_err(|e| e.to_string())
}

#[no_mangle]
pub extern "C" fn deven_export_abi_version() -> u32 { 1 }

#[no_mangle]
pub extern "C" fn deven_export_get_manifest(
    out_json: *mut c_char,
    out_cap: u64,
    out_written: *mut u64,
) -> i32 {
    let manifest = br#"{"plugin_name":"Rust Engineering TXT & PowerPoint Exporter","version":"1.0.0","author":"DevEN Rust SDK","formats":[{"id":"txt","label":"ASCII Engineering Summary (Rust)","extension":"txt","default_checked":true},{"id":"ppt","label":"PowerPoint Executive Deck (Rust)","extension":"pptx","default_checked":true}]}"#;
    let need = manifest.len() as u64 + 1;
    if !out_written.is_null() { unsafe { *out_written = manifest.len() as u64 }; }
    if out_json.is_null() || out_cap < need { return need as i32; }
    unsafe {
        std::ptr::copy_nonoverlapping(manifest.as_ptr(), out_json as *mut u8, manifest.len());
        *out_json.add(manifest.len()) = 0;
    }
    0
}

#[no_mangle]
pub extern "C" fn deven_export_run(
    host: *const DevEnHostApiV1,
    format_id: *const c_char,
    output_file_path: *const c_char,
    err_buf: *mut c_char,
    err_cap: u64,
) -> c_int {
    let set_err = |msg: &str| {
        if !err_buf.is_null() && err_cap > 0 {
            let b = msg.as_bytes();
            let n = b.len().min(err_cap as usize - 1);
            unsafe {
                std::ptr::copy_nonoverlapping(b.as_ptr(), err_buf as *mut u8, n);
                *err_buf.add(n) = 0;
            }
        }
    };
    if host.is_null() || format_id.is_null() || output_file_path.is_null() {
        set_err("Null pointer passed");
        return -1;
    }
    let h = unsafe { &*host };
    let fmt = unsafe { CStr::from_ptr(format_id) }.to_string_lossy();
    let out_path = unsafe { CStr::from_ptr(output_file_path) }.to_string_lossy();
    let res = if fmt == "ppt" {
        write_pptx_deck(h, out_path.as_ref())
    } else {
        write_txt_report(h, out_path.as_ref())
    };
    match res {
        Ok(()) => {
            if let Some(log_fn) = h.log_message {
                if let Ok(cm) = CString::new(format!("Rust TXT/PPT exporter wrote {}", out_path)) {
                    log_fn(h.user_ctx, 0, cm.as_ptr());
                }
            }
            0
        }
        Err(e) => {
            set_err(&e);
            -2
        }
    }
}
