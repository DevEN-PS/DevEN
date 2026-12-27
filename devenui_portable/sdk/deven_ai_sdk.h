/* ============================================================================
 * DevEN Power System Studio — External AI Assistant Plugin Native DLL SDK (v1)
 * Language-agnostic C99 / C++ / Rust / Zig ABI (Plus direct Microsoft onnxruntime.dll)
 * ============================================================================
 *
 * DevEN UI never statically links AI models or ONNX Runtime into deven_ui.exe.
 * You can point Settings -> DevEN AI at EITHER:
 *   1) Microsoft `onnxruntime.dll` + ONNX model (`all-MiniLM-L6-v2` INT8 + `tokenizer.json`)
 *   2) Any custom native `.dll` implementing the C-ABI exports below.
 *
 * Required Exports for Custom AI Plugin DLLs:
 *   1. uint32_t deven_ai_abi_version(void);          // must return 1
 *   2. const char* deven_ai_get_manifest_json(void); // JSON plugin metadata
 *   3. const char* deven_ai_query_json(const char* request_json);
 *   4. void deven_ai_free_string(const char* ptr);
 *
 * `request_json` fields passed by DevEN Studio:
 *   {
 *     "prompt": "...",
 *     "case_name": "...",
 *     "is_solved": true,
 *     "default_line_loading_pct": 80.0,
 *     "default_vmax_pu": 1.05,
 *     "default_vmin_pu": 0.95,
 *     "case_summary": { ... },
 *     "bus_results": [ ... ],
 *     "branch_results": [ ... ]
 *   }
 *
 * Expected `deven_ai_query_json` response JSON:
 *   {
 *     "reply": "Markdown/plain engineering response text",
 *     "dvs_snippet": "# Optional runnable .dvs script for Code Studio",
 *     "outbar_lines": ["Optional lines to push into Output Bar"]
 *   }
 * ============================================================================ */

#ifndef DEVEN_AI_SDK_H
#define DEVEN_AI_SDK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEVEN_AI_ABI_VERSION 1u

#ifdef _WIN32
#define DEVEN_AI_EXPORT __declspec(dllexport)
#else
#define DEVEN_AI_EXPORT __attribute__((visibility("default")))
#endif

DEVEN_AI_EXPORT uint32_t deven_ai_abi_version(void);
DEVEN_AI_EXPORT const char* deven_ai_get_manifest_json(void);
DEVEN_AI_EXPORT const char* deven_ai_query_json(const char* request_json_utf8);
DEVEN_AI_EXPORT void deven_ai_free_string(const char* ptr);

#ifdef __cplusplus
}
#endif

#endif /* DEVEN_AI_SDK_H */
