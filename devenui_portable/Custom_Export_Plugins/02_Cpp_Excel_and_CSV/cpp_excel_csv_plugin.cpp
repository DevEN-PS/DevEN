/* ============================================================================
 * DevEN Custom Result Exporter Plugin #2 — C++17
 * Language : C++17 (MSVC cl.exe /LD /O2 /EHsc /TP)
 * Formats  : Multi-Sheet Excel Workbook (.xls) + Clean Multi-Table CSV (.csv)
 * ============================================================================ */

#define _CRT_SECURE_NO_WARNINGS
#include "../../sdk/deven_export_sdk.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::map<std::string, std::string>> parse_json_array_rows(const std::string& json) {
    std::vector<std::map<std::string, std::string>> rows;
    size_t i = 0;
    const size_t n = json.size();
    while (i < n) {
        while (i < n && json[i] != '{') i++;
        if (i >= n) break;
        i++; // skip '{'
        std::map<std::string, std::string> row;
        while (i < n && json[i] != '}') {
            while (i < n && (std::isspace((unsigned char)json[i]) || json[i] == ',')) i++;
            if (i >= n || json[i] == '}') break;
            if (json[i] != '"') { i++; continue; }
            i++;
            std::string key;
            while (i < n && json[i] != '"') {
                if (json[i] == '\\' && i + 1 < n) i++;
                key.push_back(json[i++]);
            }
            if (i < n && json[i] == '"') i++;
            while (i < n && (std::isspace((unsigned char)json[i]) || json[i] == ':')) i++;
            std::string val;
            if (i < n && json[i] == '"') {
                i++;
                while (i < n && json[i] != '"') {
                    if (json[i] == '\\' && i + 1 < n) i++;
                    val.push_back(json[i++]);
                }
                if (i < n && json[i] == '"') i++;
            } else {
                while (i < n && json[i] != ',' && json[i] != '}' && !std::isspace((unsigned char)json[i])) {
                    val.push_back(json[i++]);
                }
            }
            if (!key.empty()) row[key] = val;
        }
        if (i < n && json[i] == '}') i++;
        if (!row.empty()) rows.push_back(std::move(row));
    }
    return rows;
}

std::string query_sql(const DevEnHostApiV1* host, const char* sql) {
    if (!host || !host->query_sql_json) return "[]";
    uint64_t len = 0;
    std::string buf(65536, '\0');
    int32_t rc = host->query_sql_json(host->user_ctx, sql, &buf[0], buf.size(), &len);
    if (rc > 0) {
        buf.assign((size_t)rc + 256, '\0');
        rc = host->query_sql_json(host->user_ctx, sql, &buf[0], buf.size(), &len);
    }
    if (rc != 0) return "[]";
    buf.resize(std::strlen(buf.c_str()));
    return buf;
}

std::string get_table(const DevEnHostApiV1* host, const char* name) {
    if (!host || !host->get_table_json) return "{}";
    uint64_t len = 0;
    const char* ptr = host->get_table_json(host->user_ctx, name, &len);
    if (!ptr) return "{}";
    std::string out(ptr, (size_t)len);
    if (host->free_host_string) host->free_host_string(host->user_ctx, ptr);
    return out;
}

std::string xml_esc(const std::string& s) {
    std::string o;
    o.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '&': o += "&amp;"; break;
            case '<': o += "&lt;"; break;
            case '>': o += "&gt;"; break;
            case '"': o += "&quot;"; break;
            default: o.push_back(c); break;
        }
    }
    return o;
}

std::string csv_esc(const std::string& s) {
    if (s.find_first_of(",\"\n\r") != std::string::npos) {
        std::string out = "\"";
        for (char c : s) {
            if (c == '"') out += "\"\"";
            else out.push_back(c);
        }
        out += "\"";
        return out;
    }
    return s;
}

double as_num(const std::map<std::string, std::string>& m, const char* k, double def = 0.0) {
    auto it = m.find(k);
    if (it == m.end() || it->second.empty() || it->second == "null") return def;
    try { return std::stod(it->second); } catch (...) { return def; }
}

std::string as_str(const std::map<std::string, std::string>& m, const char* k, const char* def = "") {
    auto it = m.find(k);
    return (it == m.end() || it->second == "null") ? std::string(def) : it->second;
}

bool export_cpp_excel_xls(const DevEnHostApiV1* host, const char* out_path) {
    auto sum_rows = parse_json_array_rows(get_table(host, "summary"));
    std::map<std::string, std::string> sum = sum_rows.empty() ? std::map<std::string, std::string>{} : sum_rows[0];

    auto buses = parse_json_array_rows(query_sql(host,
        "SELECT b.bus_id, b.name, b.base_kv, b.ide, b.area, b.zone, "
        "COALESCE(r.vm_pu, b.vm) AS vm_pu, COALESCE(r.va_deg, b.va) AS va_deg, "
        "COALESCE(r.v_kv, b.vm*b.base_kv) AS v_kv "
        "FROM buses b LEFT JOIN results_buses r ON r.bus_id = b.bus_id ORDER BY b.bus_id"));

    auto branches = parse_json_array_rows(query_sql(host,
        "SELECT br.from_bus, br.to_bus, br.ckt, br.is_transformer, br.rate_a, "
        "COALESCE(r.p_from_mw, 0) AS p_from_mw, COALESCE(r.q_from_mvar, 0) AS q_from_mvar, "
        "COALESCE(r.loss_p_mw, 0) AS loss_p_mw, COALESCE(r.loading_pct, 0) AS loading_pct "
        "FROM branches br LEFT JOIN results_branches r ON r.from_bus=br.from_bus AND r.to_bus=br.to_bus AND trim(r.ckt)=trim(br.ckt) "
        "ORDER BY loading_pct DESC"));

    auto gens = parse_json_array_rows(query_sql(host,
        "SELECT g.bus, g.id, COALESCE(r.p_gen_mw, g.p_mw) AS p_gen_mw, "
        "COALESCE(r.q_gen_mvar, g.q_mvar) AS q_gen_mvar, g.status "
        "FROM generators g LEFT JOIN results_generators r ON r.bus_id=g.bus AND trim(r.gen_id)=trim(g.id)"));

    std::ofstream f(out_path, std::ios::binary);
    if (!f) return false;

    f << "<?xml version=\"1.0\"?>\n"
      << "<?mso-application progid=\"Excel.Sheet\"?>\n"
      << "<Workbook xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\"\n"
      << " xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\">\n"
      << "<Styles>\n"
      << " <Style ss:ID=\"sTitle\"><Font ss:Bold=\"1\" ss:Size=\"14\" ss:Color=\"#107C41\"/></Style>\n"
      << " <Style ss:ID=\"sHdr\"><Font ss:Bold=\"1\" ss:Color=\"#FFFFFF\"/><Interior ss:Color=\"#1E293B\" ss:Pattern=\"Solid\"/></Style>\n"
      << " <Style ss:ID=\"sAlert\"><Font ss:Bold=\"1\" ss:Color=\"#DC2626\"/><Interior ss:Color=\"#FEE2E2\" ss:Pattern=\"Solid\"/></Style>\n"
      << " <Style ss:ID=\"sNum\"><NumberFormat ss:Format=\"0.000\"/></Style>\n"
      << "</Styles>\n";

    // Sheet 1: Summary
    f << "<Worksheet ss:Name=\"Summary\"><Table>\n"
      << "<Row><Cell ss:StyleID=\"sTitle\"><Data ss:Type=\"String\">DevEN C++17 Custom Exporter — Summary</Data></Cell></Row>\n"
      << "<Row><Cell ss:StyleID=\"sHdr\"><Data ss:Type=\"String\">Metric</Data></Cell>"
      << "<Cell ss:StyleID=\"sHdr\"><Data ss:Type=\"String\">Value</Data></Cell></Row>\n";
    auto write_kpi = [&](const char* k, double v) {
        f << "<Row><Cell><Data ss:Type=\"String\">" << xml_esc(k) << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << std::fixed << std::setprecision(4) << v << "</Data></Cell></Row>\n";
    };
    write_kpi("Total Generation (MW)", as_num(sum, "total_gen_mw"));
    write_kpi("Total Load (MW)", as_num(sum, "total_load_mw"));
    write_kpi("Total Losses (MW)", as_num(sum, "total_losses_mw"));
    write_kpi("Minimum Voltage (pu)", as_num(sum, "min_v_pu"));
    write_kpi("Maximum Voltage (pu)", as_num(sum, "max_v_pu"));
    write_kpi("Overloaded Branches (>100%)", as_num(sum, "overloaded_branches"));
    f << "</Table></Worksheet>\n";

    // Sheet 2: Bus_Voltages
    f << "<Worksheet ss:Name=\"Bus_Voltages\"><Table>\n<Row>";
    for (const char* h : {"Bus_ID", "Name", "Base_kV", "Type", "V_pu", "V_kV", "Angle_deg", "Area", "Zone"}) {
        f << "<Cell ss:StyleID=\"sHdr\"><Data ss:Type=\"String\">" << h << "</Data></Cell>";
    }
    f << "</Row>\n";
    for (const auto& b : buses) {
        double vpu = as_num(b, "vm_pu", 1.0);
        const char* st = (vpu < 0.95 || vpu > 1.05) ? "sAlert" : "sNum";
        f << "<Row>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(b, "bus_id", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"String\">" << xml_esc(as_str(b, "name")) << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(b, "base_kv", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(b, "ide", "1") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"" << st << "\"><Data ss:Type=\"Number\">" << as_str(b, "vm_pu", "1.0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(b, "v_kv", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(b, "va_deg", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(b, "area", "1") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(b, "zone", "1") << "</Data></Cell>"
          << "</Row>\n";
    }
    f << "</Table></Worksheet>\n";

    // Sheet 3: Branch_Flows
    f << "<Worksheet ss:Name=\"Branch_Flows\"><Table>\n<Row>";
    for (const char* h : {"From_Bus", "To_Bus", "Ckt", "Kind", "Rate_A", "P_Fwd_MW", "Q_Fwd_Mvar", "Loss_MW", "Loading_Pct"}) {
        f << "<Cell ss:StyleID=\"sHdr\"><Data ss:Type=\"String\">" << h << "</Data></Cell>";
    }
    f << "</Row>\n";
    for (const auto& r : branches) {
        double ldg = as_num(r, "loading_pct", 0.0);
        const char* st = (ldg > 100.0) ? "sAlert" : "sNum";
        f << "<Row>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(r, "from_bus", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(r, "to_bus", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"String\">" << xml_esc(as_str(r, "ckt", "1")) << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"String\">" << (as_num(r, "is_transformer") > 0.5 ? "XFMR" : "LINE") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(r, "rate_a", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(r, "p_from_mw", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(r, "q_from_mvar", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(r, "loss_p_mw", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"" << st << "\"><Data ss:Type=\"Number\">" << as_str(r, "loading_pct", "0") << "</Data></Cell>"
          << "</Row>\n";
    }
    f << "</Table></Worksheet>\n";

    // Sheet 4: Generators
    f << "<Worksheet ss:Name=\"Generators\"><Table>\n<Row>";
    for (const char* h : {"Bus", "Gen_ID", "P_Gen_MW", "Q_Gen_Mvar", "Status"}) {
        f << "<Cell ss:StyleID=\"sHdr\"><Data ss:Type=\"String\">" << h << "</Data></Cell>";
    }
    f << "</Row>\n";
    for (const auto& g : gens) {
        f << "<Row>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(g, "bus", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"String\">" << xml_esc(as_str(g, "id", "1")) << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(g, "p_gen_mw", "0") << "</Data></Cell>"
          << "<Cell ss:StyleID=\"sNum\"><Data ss:Type=\"Number\">" << as_str(g, "q_gen_mvar", "0") << "</Data></Cell>"
          << "<Cell><Data ss:Type=\"Number\">" << as_str(g, "status", "1") << "</Data></Cell>"
          << "</Row>\n";
    }
    f << "</Table></Worksheet>\n</Workbook>\n";
    return true;
}

bool export_cpp_csv(const DevEnHostApiV1* host, const char* out_path) {
    auto buses = parse_json_array_rows(query_sql(host,
        "SELECT b.bus_id, b.name, b.base_kv, COALESCE(r.vm_pu, b.vm) AS vm_pu, "
        "COALESCE(r.va_deg, b.va) AS va_deg FROM buses b LEFT JOIN results_buses r ON r.bus_id=b.bus_id ORDER BY b.bus_id"));
    auto branches = parse_json_array_rows(query_sql(host,
        "SELECT from_bus, to_bus, ckt, p_from_mw, q_from_mvar, loss_p_mw, loading_pct FROM results_branches ORDER BY loading_pct DESC"));

    std::ofstream f(out_path, std::ios::binary);
    if (!f) return false;
    f << "# DevEN C++17 Custom Export — Structured CSV\n";
    f << "[BUSES]\nBusID,Name,BaseKV,VmPU,VaDeg\n";
    for (const auto& b : buses) {
        f << as_str(b, "bus_id") << "," << csv_esc(as_str(b, "name")) << ","
          << as_str(b, "base_kv") << "," << as_str(b, "vm_pu") << "," << as_str(b, "va_deg") << "\n";
    }
    f << "\n[BRANCH_FLOWS]\nFromBus,ToBus,Ckt,PFwdMW,QFwdMvar,LossMW,LoadingPct\n";
    for (const auto& r : branches) {
        f << as_str(r, "from_bus") << "," << as_str(r, "to_bus") << "," << csv_esc(as_str(r, "ckt")) << ","
          << as_str(r, "p_from_mw") << "," << as_str(r, "q_from_mvar") << ","
          << as_str(r, "loss_p_mw") << "," << as_str(r, "loading_pct") << "\n";
    }
    return true;
}

} // namespace

extern "C" {

DEVEN_DLL_EXPORT uint32_t deven_export_abi_version(void) {
    return DEVEN_EXPORT_ABI_VERSION;
}

DEVEN_DLL_EXPORT int32_t deven_export_get_manifest(
    char* out_json,
    uint64_t out_cap,
    uint64_t* out_written
) {
    static const char* kManifest =
        "{"
        "\"plugin_name\":\"C++17 Multi-Sheet Excel & CSV Exporter\","
        "\"version\":\"1.0.0\","
        "\"author\":\"DevEN C++ SDK\","
        "\"formats\":["
          "{\"id\":\"excel\",\"label\":\"Excel Multi-Sheet Workbook (C++)\",\"extension\":\"xls\",\"default_checked\":true},"
          "{\"id\":\"csv\",\"label\":\"Multi-Table Engineering CSV (C++)\",\"extension\":\"csv\",\"default_checked\":true}"
        "]"
        "}";
    size_t len = std::strlen(kManifest);
    uint64_t need = (uint64_t)len + 1;
    if (out_written) *out_written = (uint64_t)len;
    if (!out_json || out_cap < need) return (int32_t)need;
    std::memcpy(out_json, kManifest, len + 1);
    return 0;
}

DEVEN_DLL_EXPORT int32_t deven_export_run(
    const DevEnHostApiV1* host,
    const char* format_id,
    const char* output_file_path,
    char* err_buf,
    uint64_t err_cap
) {
    if (!host || !format_id || !output_file_path) {
        if (err_buf && err_cap > 0) std::snprintf(err_buf, (size_t)err_cap, "Null parameter");
        return -1;
    }
    bool ok = (std::strcmp(format_id, "csv") == 0)
        ? export_cpp_csv(host, output_file_path)
        : export_cpp_excel_xls(host, output_file_path);
    if (!ok) {
        if (err_buf && err_cap > 0) std::snprintf(err_buf, (size_t)err_cap, "Failed writing output file");
        return -2;
    }
    if (host->log_message) {
        std::string msg = std::string("C++17 exporter wrote ") + output_file_path;
        host->log_message(host->user_ctx, 0, msg.c_str());
    }
    return 0;
}

} // extern "C"
