//! DevEN Custom Result Exporter Plugin #4 — Pure Rust (No external crates)
//! Compile: rustc --crate-type cdylib -O rust_svg_html_plugin.rs -o deven_rust_svg_html.dll
//! Formats: Vector Visual Charts (.svg) + Interactive HTML Dashboard (.html)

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
            if !key.empty() { obj.insert(key, val); }
        }
        if i < n && b[i] == b'}' { i += 1; }
        if !obj.empty() { out.push(obj); }
    }
    out
}

trait StrNonEmpty {
    fn empty(&self) -> bool;
}
impl StrNonEmpty for String {
    fn empty(&self) -> bool { self.is_empty() }
}
impl<T> StrNonEmpty for BTreeMap<String, T> {
    fn empty(&self) -> bool { self.is_empty() }
}

fn get_f(m: &BTreeMap<String, String>, k: &str, d: f64) -> f64 {
    m.get(k).and_then(|v| v.parse::<f64>().ok()).unwrap_or(d)
}

fn get_s<'a>(m: &'a BTreeMap<String, String>, k: &str, d: &'a str) -> &'a str {
    m.get(k).map(|s| s.as_str()).filter(|s| *s != "null" && !s.is_empty()).unwrap_or(d)
}

fn esc(s: &str) -> String {
    s.replace('&', "&amp;").replace('<', "&lt;").replace('>', "&gt;").replace('"', "&quot;")
}

fn build_svg_string(h: &DevEnHostApiV1) -> String {
    let sum_objs = parse_flat_objects(&get_tbl(h, "summary"));
    let sum = sum_objs.first().cloned().unwrap_or_default();
    let buses = parse_flat_objects(&query_sql(h,
        "SELECT b.bus_id, b.name, COALESCE(r.vm_pu, b.vm) AS vm_pu FROM buses b LEFT JOIN results_buses r ON r.bus_id=b.bus_id ORDER BY b.bus_id"));
    let branches = parse_flat_objects(&query_sql(h,
        "SELECT from_bus, to_bus, ckt, loading_pct FROM results_branches ORDER BY loading_pct DESC"));

    let mut svg = String::from(
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1200\" height=\"760\" viewBox=\"0 0 1200 760\" style=\"font-family:'Segoe UI',Arial,sans-serif;background:#F8FAFC;\">\n"
    );
    svg.push_str("<rect width=\"1200\" height=\"64\" fill=\"#1E293B\"/>\n");
    svg.push_str("<text x=\"28\" y=\"39\" fill=\"#FFFFFF\" font-size=\"22\" font-weight=\"bold\">DevEN Rust Visual Exporter — Vector Dashboard (.svg)</text>\n");

    let cards = [
        ("TOTAL GEN", format!("{:.2} MW", get_f(&sum, "total_gen_mw", 0.0)), "#107C41"),
        ("TOTAL LOAD", format!("{:.2} MW", get_f(&sum, "total_load_mw", 0.0)), "#2563EB"),
        ("LOSSES", format!("{:.2} MW", get_f(&sum, "total_losses_mw", 0.0)), "#DC2626"),
        ("VOLTAGE RANGE", format!("{:.3}..{:.3} pu", get_f(&sum, "min_v_pu", 0.0), get_f(&sum, "max_v_pu", 0.0)), "#D97706"),
    ];
    for (idx, (lbl, val, col)) in cards.iter().enumerate() {
        let x = 28 + idx * 290;
        svg.push_str(&format!(
            "<rect x=\"{x}\" y=\"82\" width=\"270\" height=\"74\" rx=\"8\" fill=\"#FFFFFF\" stroke=\"#CBD5E1\"/>\n\
             <text x=\"{lx}\" y=\"106\" fill=\"#64748B\" font-size=\"11\" font-weight=\"bold\">{lbl}</text>\n\
             <text x=\"{lx}\" y=\"138\" fill=\"{col}\" font-size=\"22\" font-weight=\"bold\">{val}</text>\n",
            x = x, lx = x + 16, lbl = lbl, col = col, val = esc(val)
        ));
    }

    // Left Panel: Top-14 Bus Voltage Bars
    svg.push_str("<rect x=\"28\" y=\"174\" width=\"560\" height=\"556\" rx=\"8\" fill=\"#FFFFFF\" stroke=\"#CBD5E1\"/>\n");
    svg.push_str("<text x=\"46\" y=\"204\" fill=\"#1E293B\" font-size=\"15\" font-weight=\"bold\">Bus Voltage Profile (Top 14 Buses, pu)</text>\n");
    for (i, b) in buses.iter().take(14).enumerate() {
        let vm = get_f(b, "vm_pu", 1.0);
        let y = 228 + i * 35;
        let fill = if vm < 0.95 { "#DC2626" } else if vm > 1.05 { "#D97706" } else { "#10B981" };
        let bw = ((vm / 1.2) * 300.0).clamp(6.0, 310.0);
        svg.push_str(&format!(
            "<text x=\"46\" y=\"{ty}\" fill=\"#334155\" font-size=\"12\">{id}: {nm}</text>\n\
             <rect x=\"210\" y=\"{by}\" width=\"{bw:.1}\" height=\"18\" rx=\"3\" fill=\"{fill}\"/>\n\
             <text x=\"{vx:.1}\" y=\"{ty}\" fill=\"#0F172A\" font-size=\"12\" font-weight=\"bold\">{vm:.4} pu</text>\n",
            ty = y + 13, by = y,
            id = get_s(b, "bus_id", "0"),
            nm = esc(&get_s(b, "name", "BUS").chars().take(12).collect::<String>()),
            bw = bw, fill = fill, vx = 218.0 + bw, vm = vm
        ));
    }

    // Right Panel: Top-14 Branch Loading Bars
    svg.push_str("<rect x=\"608\" y=\"174\" width=\"564\" height=\"556\" rx=\"8\" fill=\"#FFFFFF\" stroke=\"#CBD5E1\"/>\n");
    svg.push_str("<text x=\"626\" y=\"204\" fill=\"#1E293B\" font-size=\"15\" font-weight=\"bold\">Top Branch Thermal Loading (%)</text>\n");
    for (i, r) in branches.iter().take(14).enumerate() {
        let ldg = get_f(r, "loading_pct", 0.0);
        let y = 228 + i * 35;
        let fill = if ldg > 100.0 { "#DC2626" } else if ldg > 80.0 { "#F59E0B" } else { "#3B82F6" };
        let bw = ((ldg / 150.0) * 300.0).clamp(4.0, 310.0);
        svg.push_str(&format!(
            "<text x=\"626\" y=\"{ty}\" fill=\"#334155\" font-size=\"12\">{f}->{t} ({c})</text>\n\
             <rect x=\"780\" y=\"{by}\" width=\"{bw:.1}\" height=\"18\" rx=\"3\" fill=\"{fill}\"/>\n\
             <text x=\"{vx:.1}\" y=\"{ty}\" fill=\"#0F172A\" font-size=\"12\" font-weight=\"bold\">{ldg:.1}%</text>\n",
            ty = y + 13, by = y,
            f = get_s(r, "from_bus", "0"), t = get_s(r, "to_bus", "0"), c = esc(get_s(r, "ckt", "1")),
            bw = bw, fill = fill, vx = 788.0 + bw, ldg = ldg
        ));
    }
    svg.push_str("</svg>\n");
    svg
}

fn write_svg_file(h: &DevEnHostApiV1, out_path: &str) -> Result<(), String> {
    let svg = build_svg_string(h);
    std::fs::write(out_path, svg.as_bytes()).map_err(|e| e.to_string())
}

fn write_html_file(h: &DevEnHostApiV1, out_path: &str) -> Result<(), String> {
    let svg = build_svg_string(h);
    let buses = parse_flat_objects(&query_sql(h,
        "SELECT b.bus_id, b.name, b.base_kv, COALESCE(r.vm_pu, b.vm) AS vm_pu, COALESCE(r.va_deg, b.va) AS va_deg FROM buses b LEFT JOIN results_buses r ON r.bus_id=b.bus_id ORDER BY b.bus_id"));
    let mut rows_html = String::new();
    for b in &buses {
        let vm = get_f(b, "vm_pu", 1.0);
        let cls = if vm < 0.95 || vm > 1.05 { "alert" } else { "ok" };
        rows_html.push_str(&format!(
            "<tr><td>{}</td><td>{}</td><td>{:.1}</td><td class='{}'>{:.4}</td><td>{:.2}</td></tr>\n",
            get_s(b, "bus_id", "0"), esc(get_s(b, "name", "BUS")), get_f(b, "base_kv", 0.0),
            cls, vm, get_f(b, "va_deg", 0.0)
        ));
    }

    let html = format!(
        r#"<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><title>DevEN Interactive HTML Report</title>
<style>
body{{font-family:'Segoe UI',Arial,sans-serif;background:#F8FAFC;margin:24px;color:#0F172A;}}
.card{{background:#FFF;border:1px solid #CBD5E1;border-radius:8px;padding:16px;margin-bottom:18px;}}
input{{padding:8px 12px;width:280px;border:1px solid #CBD5E1;border-radius:6px;margin-bottom:12px;}}
table{{width:100%;border-collapse:collapse;font-size:13px;}}
th{{background:#1E293B;color:#FFF;padding:8px;text-align:left;}}
td{{padding:7px 8px;border-bottom:1px solid #E2E8F0;}}
.alert{{color:#DC2626;font-weight:bold;}}.ok{{color:#107C41;font-weight:600;}}
</style></head><body>
<div class="card">{svg}</div>
<div class="card">
  <h3>Interactive Bus Results Table</h3>
  <input id="q" placeholder="Filter buses..." oninput="flt()"/>
  <table id="t"><thead><tr><th>Bus ID</th><th>Name</th><th>Base kV</th><th>V (pu)</th><th>Angle (deg)</th></tr></thead><tbody>
  {rows}
  </tbody></table>
</div>
<script>
function flt(){{const q=document.getElementById('q').value.toLowerCase();
for(const r of document.querySelectorAll('#t tbody tr')){{
r.style.display=r.innerText.toLowerCase().includes(q)?'':'none';}}}}
</script></body></html>"#,
        svg = svg,
        rows = rows_html
    );
    std::fs::write(out_path, html.as_bytes()).map_err(|e| e.to_string())
}

#[no_mangle]
pub extern "C" fn deven_export_abi_version() -> u32 { 1 }

#[no_mangle]
pub extern "C" fn deven_export_get_manifest(
    out_json: *mut c_char,
    out_cap: u64,
    out_written: *mut u64,
) -> i32 {
    let manifest = br#"{"plugin_name":"Rust SVG Charts & HTML Dashboard Exporter","version":"1.0.0","author":"DevEN Rust SDK","formats":[{"id":"svg","label":"Scalable Vector Charts (Rust)","extension":"svg","default_checked":true},{"id":"html","label":"Interactive HTML5 Report (Rust)","extension":"html","default_checked":true}]}"#;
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
    let res = if fmt == "html" {
        write_html_file(h, out_path.as_ref())
    } else {
        write_svg_file(h, out_path.as_ref())
    };
    match res {
        Ok(()) => {
            if let Some(log_fn) = h.log_message {
                if let Ok(cm) = CString::new(format!("Rust SVG/HTML exporter wrote {}", out_path)) {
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
