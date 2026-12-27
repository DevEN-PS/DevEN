/* ============================================================================
 * DevEN Power System Studio — Custom Result Exporter Native DLL SDK (ABI v1)
 * Language-agnostic Pure C99 / C++ / Rust / Zig ABI for `.deven` Custom Exports
 * ============================================================================
 *
 * Compile examples:
 *   MSVC (C/C++): cl /LD /O2 example_exporter.c /Fe:my_exporter.dll
 *   MinGW GCC:    gcc -shared -O2 example_exporter.c -o my_exporter.dll
 *   Rust:         rustc --crate-type cdylib -O example_exporter.rs -o my_exporter.dll
 *
 * How DevEN interacts with your DLL:
 *   1. On load (or startup reload), DevEN calls:
 *        - deven_export_abi_version() -> must return 1
 *        - deven_export_get_manifest(out_json, out_cap, &out_written)
 *      Your DLL returns JSON describing plugin name, version, and custom formats
 *      (checkboxes shown inside DevEN -> Results -> Custom Export).
 *
 *   2. When the user checks 1..N formats and clicks "Export":
 *      DevEN syncs the active `.deven` SQLite database and builds a full JSON snapshot,
 *      then calls for each checked format:
 *        - deven_export_run(&host_api, format_id, output_file_path, err_buf, err_cap)
 *
 * Available `.deven` Data APIs inside `DevEnHostApiV1`:
 *   - host->deven_db_path : UTF-8 path to the `.deven` SQLite database containing:
 *       Input tables:  projects, study_settings, buses, branches, generators, loads,
 *                      shunts, swshunts, three_w_xfmrs, twotermdc, vscdc, facts,
 *                      areas, zones, owners, multi_section, transfers, sysswd,
 *                      indmach, impcor, ntermdc, ntermdcconv, ntermdcbus,
 *                      ntermdclink, zero_seq_mutuals, gne_devices, substations,
 *                      sub_nodes, sub_switches, sub_terminals, swd_rat_sets,
 *                      case_meta, harmonic_libraries, harmonic_spectrum_points,
 *                      sld_diagrams
 *       Result tables: results_buses, results_branches, results_generators,
 *                      results_loads, results_shunts, results_swshunts,
 *                      results_hvdc, results_vsc, results_facts
 *
 *   - host->case_json : Full UTF-8 JSON containing metadata, KPIs, all network
 *     elements, all solved results, and Zone/Area NxN matrices.
 *
 *   - host->query_sql_json(ctx, sql, out_buf, out_cap, &out_len) :
 *     Execute ANY read-only SQL query on `.deven` using DevEN's built-in SQLite
 *     engine (no sqlite3.lib needed in your DLL!) and receive JSON row objects.
 *
 *   - host->get_table_json(ctx, table_or_section_name, &out_len) :
 *     Retrieve any full `.deven` SQLite table or solved section as JSON string
 *     (must be released via host->free_host_string(ctx, ptr)).
 *
 *   - host->log_message(ctx, level, msg) :
 *     Log directly into DevEN Studio's Output Bar (0=info, 1=warn, 2=error).
 * ============================================================================ */

#ifndef DEVEN_EXPORT_SDK_H
#define DEVEN_EXPORT_SDK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEVEN_EXPORT_ABI_VERSION 1u

#ifdef _WIN32
#define DEVEN_DLL_EXPORT __declspec(dllexport)
#else
#define DEVEN_DLL_EXPORT __attribute__((visibility("default")))
#endif

typedef struct DevEnHostApiV1 {
    uint32_t    struct_size;      /* sizeof(DevEnHostApiV1) */
    uint32_t    api_version;      /* DEVEN_EXPORT_ABI_VERSION (1) */
    const char* deven_db_path;    /* UTF-8 path to synced .deven SQLite database */
    const char* case_json;        /* UTF-8 full model + solved results + KPI JSON */
    uint64_t    case_json_len;    /* Byte length of case_json (excluding NUL) */

    /* Log a message into DevEN Output Bar (level: 0=INFO, 1=WARN, 2=ERROR) */
    void (*log_message)(void* user_ctx, int32_t level, const char* utf8_msg);

    /* Run any SQL SELECT against .deven SQLite database and get JSON array response.
     * Returns 0 on success, >0 required buffer size if out_cap is too small, <0 on error. */
    int32_t (*query_sql_json)(
        void* user_ctx,
        const char* sql_utf8,
        char* out_buf,
        uint64_t out_cap,
        uint64_t* out_len
    );

    /* Fetch any table ("buses", "results_buses", "branches", "results_branches",
     * "generators", "results_generators", "loads", "results_loads", "three_w_xfmrs",
     * "summary", "zone_matrix", etc.) as a newly allocated NUL-terminated UTF-8 JSON string.
     * Caller must pass returned pointer to free_host_string when done. */
    const char* (*get_table_json)(
        void* user_ctx,
        const char* table_name_utf8,
        uint64_t* out_len
    );

    /* Release a pointer previously returned by get_table_json */
    void (*free_host_string)(void* user_ctx, const char* ptr);

    /* Fast count / status accessors */
    int32_t (*get_bus_count)(void* user_ctx);
    int32_t (*get_branch_count)(void* user_ctx);
    int32_t (*get_gen_count)(void* user_ctx);
    int32_t (*get_load_count)(void* user_ctx);
    int32_t (*is_solved)(void* user_ctx);

    void* user_ctx;
} DevEnHostApiV1;

/* Required DLL Exports: */

/* 1. Return DEVEN_EXPORT_ABI_VERSION (1) */
DEVEN_DLL_EXPORT uint32_t deven_export_abi_version(void);

/* 2. Return UTF-8 JSON manifest:
 *    {
 *      "plugin_name": "Custom Grid Exporter",
 *      "version": "1.0.0",
 *      "author": "Your Org",
 *      "formats": [
 *        {"id": "csv",  "label": "Custom Bus/Branch CSV", "extension": "csv",  "default_checked": true},
 *        {"id": "json", "label": "Full Grid JSON",        "extension": "json", "default_checked": false},
 *        {"id": "txt",  "label": "Custom Summary Report", "extension": "txt",  "default_checked": true}
 *      ]
 *    }
 *    Returns 0 on success, >0 required byte buffer size if out_cap is too small, <0 on error. */
DEVEN_DLL_EXPORT int32_t deven_export_get_manifest(
    char* out_json,
    uint64_t out_cap,
    uint64_t* out_written
);

/* 3. Execute export for a single checked `format_id` writing directly to `output_file_path`.
 *    Returns 0 on success; nonzero on failure (write message into err_buf). */
DEVEN_DLL_EXPORT int32_t deven_export_run(
    const DevEnHostApiV1* host,
    const char* format_id,
    const char* output_file_path,
    char* err_buf,
    uint64_t err_cap
);

#ifdef __cplusplus
}
#endif

#endif /* DEVEN_EXPORT_SDK_H */
