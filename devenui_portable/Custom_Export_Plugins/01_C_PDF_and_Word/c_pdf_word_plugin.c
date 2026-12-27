/* ============================================================================
 * DevEN Custom Result Exporter Plugin #1 — Pure C99
 * Language : C99 (MSVC cl.exe /LD /O2 /TC)
 * Formats  : Executive Vector PDF (.pdf) + Styled Word Document (.doc)
 * ============================================================================ */

#define _CRT_SECURE_NO_WARNINGS
#include "../../sdk/deven_export_sdk.h"

#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int bus_id;
    char name[64];
    double base_kv;
    double vm_pu;
    double va_deg;
    double v_kv;
    int area;
    int zone;
} BusRec;

typedef struct {
    int from_bus;
    int to_bus;
    char ckt[16];
    int is_xfmr;
    double p_from_mw;
    double q_from_mvar;
    double loss_p_mw;
    double loading_pct;
} BrRec;

typedef struct {
    char* data;
    size_t len;
    size_t cap;
} StrBuf;

static void sb_init(StrBuf* sb, size_t initial_cap) {
    sb->cap = initial_cap > 256 ? initial_cap : 256;
    sb->len = 0;
    sb->data = (char*)malloc(sb->cap);
    if (sb->data) sb->data[0] = '\0';
}

static void sb_append_n(StrBuf* sb, const char* s, size_t n) {
    if (!sb->data || !s || n == 0) return;
    if (sb->len + n + 1 > sb->cap) {
        size_t next = sb->cap * 2 + n + 1024;
        char* p = (char*)realloc(sb->data, next);
        if (!p) return;
        sb->data = p;
        sb->cap = next;
    }
    memcpy(sb->data + sb->len, s, n);
    sb->len += n;
    sb->data[sb->len] = '\0';
}

static void sb_append(StrBuf* sb, const char* s) {
    if (s) sb_append_n(sb, s, strlen(s));
}

static void sb_appendf(StrBuf* sb, const char* fmt, ...) {
    char tmp[4096];
    va_list args;
    va_start(args, fmt);
    int n = vsnprintf(tmp, sizeof(tmp), fmt, args);
    va_end(args);
    if (n > 0) {
        size_t copy_len = (size_t)n < sizeof(tmp) ? (size_t)n : sizeof(tmp) - 1;
        sb_append_n(sb, tmp, copy_len);
    }
}

static void sb_free(StrBuf* sb) {
    free(sb->data);
    sb->data = NULL;
    sb->len = 0;
    sb->cap = 0;
}

static char* host_sql_alloc(const DevEnHostApiV1* host, const char* sql) {
    if (!host || !host->query_sql_json) return NULL;
    uint64_t out_len = 0;
    uint64_t cap = 65536;
    char* buf = (char*)malloc((size_t)cap);
    if (!buf) return NULL;
    int32_t rc = host->query_sql_json(host->user_ctx, sql, buf, cap, &out_len);
    if (rc > 0) {
        free(buf);
        cap = (uint64_t)rc + 128;
        buf = (char*)malloc((size_t)cap);
        if (!buf) return NULL;
        rc = host->query_sql_json(host->user_ctx, sql, buf, cap, &out_len);
    }
    if (rc != 0) {
        free(buf);
        return NULL;
    }
    return buf;
}

static int json_get_num(const char* obj_start, const char* obj_end, const char* key, double* out) {
    char pat[96];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    const char* p = obj_start;
    while (p < obj_end) {
        const char* hit = strstr(p, pat);
        if (!hit || hit >= obj_end) return 0;
        const char* q = hit + strlen(pat);
        while (q < obj_end && isspace((unsigned char)*q)) q++;
        if (q < obj_end && *q == ':') {
            q++;
            while (q < obj_end && isspace((unsigned char)*q)) q++;
            if (q < obj_end && (isdigit((unsigned char)*q) || *q == '-' || *q == '+')) {
                *out = strtod(q, NULL);
                return 1;
            }
            return 0;
        }
        p = hit + 1;
    }
    return 0;
}

static int json_get_str(const char* obj_start, const char* obj_end, const char* key, char* out, size_t cap) {
    char pat[96];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    const char* p = obj_start;
    while (p < obj_end) {
        const char* hit = strstr(p, pat);
        if (!hit || hit >= obj_end) return 0;
        const char* q = hit + strlen(pat);
        while (q < obj_end && isspace((unsigned char)*q)) q++;
        if (q < obj_end && *q == ':') {
            q++;
            while (q < obj_end && isspace((unsigned char)*q)) q++;
            if (q < obj_end && *q == '"') {
                q++;
                size_t i = 0;
                while (q < obj_end && *q != '"' && i + 1 < cap) {
                    if (*q == '\\' && q + 1 < obj_end) q++;
                    out[i++] = *q++;
                }
                out[i] = '\0';
                return 1;
            }
            return 0;
        }
        p = hit + 1;
    }
    return 0;
}

static BusRec* load_buses(const DevEnHostApiV1* host, size_t* out_count) {
    *out_count = 0;
    const char* sql =
        "SELECT b.bus_id, b.name, b.base_kv, b.area, b.zone, "
        "COALESCE(r.vm_pu, b.vm) AS vm_pu, COALESCE(r.va_deg, b.va) AS va_deg, "
        "COALESCE(r.v_kv, b.vm * b.base_kv) AS v_kv "
        "FROM buses b LEFT JOIN results_buses r ON r.bus_id = b.bus_id ORDER BY b.bus_id";
    char* json = host_sql_alloc(host, sql);
    if (!json) return NULL;

    size_t cap = 128;
    BusRec* arr = (BusRec*)calloc(cap, sizeof(BusRec));
    size_t cnt = 0;
    const char* cur = json;
    while ((cur = strchr(cur, '{')) != NULL) {
        const char* end = strchr(cur, '}');
        if (!end) break;
        if (cnt >= cap) {
            cap *= 2;
            arr = (BusRec*)realloc(arr, cap * sizeof(BusRec));
        }
        BusRec rec;
        memset(&rec, 0, sizeof(rec));
        double tmp = 0;
        if (json_get_num(cur, end, "bus_id", &tmp)) rec.bus_id = (int)tmp;
        if (!json_get_str(cur, end, "name", rec.name, sizeof(rec.name))) strcpy(rec.name, "BUS");
        if (json_get_num(cur, end, "base_kv", &tmp)) rec.base_kv = tmp;
        if (json_get_num(cur, end, "area", &tmp)) rec.area = (int)tmp;
        if (json_get_num(cur, end, "zone", &tmp)) rec.zone = (int)tmp;
        if (json_get_num(cur, end, "vm_pu", &tmp)) rec.vm_pu = tmp;
        if (json_get_num(cur, end, "va_deg", &tmp)) rec.va_deg = tmp;
        if (json_get_num(cur, end, "v_kv", &tmp)) rec.v_kv = tmp;
        arr[cnt++] = rec;
        cur = end + 1;
    }
    free(json);
    *out_count = cnt;
    return arr;
}

static BrRec* load_branches(const DevEnHostApiV1* host, size_t* out_count) {
    *out_count = 0;
    const char* sql =
        "SELECT br.from_bus, br.to_bus, br.ckt, br.is_transformer, "
        "COALESCE(r.p_from_mw, 0.0) AS p_from_mw, COALESCE(r.q_from_mvar, 0.0) AS q_from_mvar, "
        "COALESCE(r.loss_p_mw, 0.0) AS loss_p_mw, COALESCE(r.loading_pct, 0.0) AS loading_pct "
        "FROM branches br LEFT JOIN results_branches r "
        "ON r.from_bus = br.from_bus AND r.to_bus = br.to_bus AND trim(r.ckt) = trim(br.ckt) "
        "ORDER BY loading_pct DESC";
    char* json = host_sql_alloc(host, sql);
    if (!json) return NULL;

    size_t cap = 128;
    BrRec* arr = (BrRec*)calloc(cap, sizeof(BrRec));
    size_t cnt = 0;
    const char* cur = json;
    while ((cur = strchr(cur, '{')) != NULL) {
        const char* end = strchr(cur, '}');
        if (!end) break;
        if (cnt >= cap) {
            cap *= 2;
            arr = (BrRec*)realloc(arr, cap * sizeof(BrRec));
        }
        BrRec rec;
        memset(&rec, 0, sizeof(rec));
        double tmp = 0;
        if (json_get_num(cur, end, "from_bus", &tmp)) rec.from_bus = (int)tmp;
        if (json_get_num(cur, end, "to_bus", &tmp)) rec.to_bus = (int)tmp;
        if (!json_get_str(cur, end, "ckt", rec.ckt, sizeof(rec.ckt))) strcpy(rec.ckt, "1");
        if (json_get_num(cur, end, "is_transformer", &tmp)) rec.is_xfmr = (int)tmp;
        if (json_get_num(cur, end, "p_from_mw", &tmp)) rec.p_from_mw = tmp;
        if (json_get_num(cur, end, "q_from_mvar", &tmp)) rec.q_from_mvar = tmp;
        if (json_get_num(cur, end, "loss_p_mw", &tmp)) rec.loss_p_mw = tmp;
        if (json_get_num(cur, end, "loading_pct", &tmp)) rec.loading_pct = tmp;
        arr[cnt++] = rec;
        cur = end + 1;
    }
    free(json);
    *out_count = cnt;
    return arr;
}

static void pdf_escape_copy(const char* src, char* dst, size_t cap) {
    size_t j = 0;
    for (size_t i = 0; src && src[i] && j + 3 < cap; i++) {
        unsigned char c = (unsigned char)src[i];
        if (c < 32 || c > 126) c = '?';
        if (c == '(' || c == ')' || c == '\\') {
            dst[j++] = '\\';
        }
        dst[j++] = (char)c;
    }
    dst[j] = '\0';
}

static int export_c_pdf(
    const DevEnHostApiV1* host,
    const char* out_path,
    const BusRec* buses,
    size_t n_bus,
    const BrRec* brs,
    size_t n_br
) {
    double tot_gen = 0.0, tot_load = 0.0, tot_loss = 0.0, min_v = 1.0, max_v = 1.0;
    uint64_t slen = 0;
    const char* sum_json = host->get_table_json ? host->get_table_json(host->user_ctx, "summary", &slen) : NULL;
    if (sum_json) {
        const char* end = sum_json + strlen(sum_json);
        json_get_num(sum_json, end, "total_gen_mw", &tot_gen);
        json_get_num(sum_json, end, "total_load_mw", &tot_load);
        json_get_num(sum_json, end, "total_losses_mw", &tot_loss);
        json_get_num(sum_json, end, "min_v_pu", &min_v);
        json_get_num(sum_json, end, "max_v_pu", &max_v);
        if (host->free_host_string) host->free_host_string(host->user_ctx, sum_json);
    }

    int solved = host->is_solved ? host->is_solved(host->user_ctx) : 0;
    int gen_cnt = host->get_gen_count ? host->get_gen_count(host->user_ctx) : 0;
    int load_cnt = host->get_load_count ? host->get_load_count(host->user_ctx) : 0;

    /* Build multi-page PDF streams */
    StrBuf pages[32];
    int page_idx = 0;
    sb_init(&pages[0], 16384);
    double y = 740.0;

    /* Page 1 Banner */
    sb_append(&pages[0], "0.063 0.486 0.255 rg 36 720 540 42 re f\n");
    sb_append(&pages[0], "BT /F2 15 Tf 1 1 1 rg 46 741 Td (DevEN C99 Custom Plugin - Vector PDF Report) Tj ET\n");
    sb_appendf(&pages[0], "BT /F1 9 Tf 0.90 0.96 0.92 rg 46 727 Td (Status: %s  |  Buses: %zu  |  Branches: %zu  |  Gens: %d  |  Loads: %d) Tj ET\n",
               solved ? "SOLVED" : "UNSOLVED", n_bus, n_br, gen_cnt, load_cnt);

    sb_append(&pages[0], "0.96 0.97 0.98 rg 36 668 540 42 re f 0.8 0.84 0.88 RG 0.6 w 36 668 540 42 re S\n");
    sb_appendf(&pages[0], "BT /F2 10 Tf 0.12 0.16 0.23 rg 46 692 Td (Total Gen: %.2f MW    Total Load: %.2f MW    Total Loss: %.2f MW) Tj ET\n",
               tot_gen, tot_load, tot_loss);
    sb_appendf(&pages[0], "BT /F1 9 Tf 0.35 0.40 0.48 rg 46 677 Td (Voltage Range: %.4f pu to %.4f pu) Tj ET\n",
               min_v, max_v);

    y = 642.0;
    sb_append(&pages[0], "BT /F2 11 Tf 0.12 0.16 0.23 rg 36 644 Td (Bus Voltage Summary) Tj ET\n");
    y -= 16.0;
    sb_append(&pages[0], "0.118 0.161 0.231 rg 36 612 540 16 re f BT /F2 8 Tf 1 1 1 rg 42 617 Td (ID        NAME                  BASE kV     V (pu)     V (kV)     ANG (deg)   STATUS) Tj ET\n");
    y = 612.0;

    for (size_t i = 0; i < n_bus && i < 120; i++) {
        if (y < 60.0) {
            if (page_idx + 1 >= 32) break;
            page_idx++;
            sb_init(&pages[page_idx], 16384);
            y = 740.0;
            sb_append(&pages[page_idx], "0.118 0.161 0.231 rg 36 740 540 16 re f BT /F2 8 Tf 1 1 1 rg 42 745 Td (ID        NAME                  BASE kV     V (pu)     V (kV)     ANG (deg)   STATUS) Tj ET\n");
        }
        y -= 14.0;
        const BusRec* b = &buses[i];
        char nm[24];
        char esc_nm[48];
        snprintf(nm, sizeof(nm), "%-18.18s", b->name);
        pdf_escape_copy(nm, esc_nm, sizeof(esc_nm));
        const char* st = (b->vm_pu < 0.95) ? "UNDER-V" : (b->vm_pu > 1.05 ? "OVER-V" : "NORMAL");
        if (i % 2 == 1) sb_appendf(&pages[page_idx], "0.97 0.98 0.99 rg 36 %.1f 540 14 re f\n", y - 3.0);
        sb_appendf(&pages[page_idx],
                   "BT /F3 8 Tf 0.08 0.10 0.14 rg 42 %.1f Td (%-7d %s %8.1f   %8.4f   %8.2f   %9.2f   %s) Tj ET\n",
                   y, b->bus_id, esc_nm, b->base_kv, b->vm_pu, b->v_kv, b->va_deg, st);
    }

    /* Critical Branch Section */
    if (y < 140.0 && page_idx + 1 < 32) {
        page_idx++;
        sb_init(&pages[page_idx], 16384);
        y = 750.0;
    } else {
        y -= 26.0;
    }
    sb_appendf(&pages[page_idx], "BT /F2 11 Tf 0.12 0.16 0.23 rg 36 %.1f Td (Top Loaded Branches & Transformers) Tj ET\n", y);
    y -= 18.0;
    sb_appendf(&pages[page_idx], "0.118 0.161 0.231 rg 36 %.1f 540 16 re f BT /F2 8 Tf 1 1 1 rg 42 %.1f Td (FROM -> TO    CKT  TYPE   P_FWD (MW)   Q_FWD (Mvar)   LOSS (MW)   LOADING %%) Tj ET\n", y - 3.0, y + 2.0);
    for (size_t i = 0; i < n_br && i < 80; i++) {
        if (y < 54.0) {
            if (page_idx + 1 >= 32) break;
            page_idx++;
            sb_init(&pages[page_idx], 16384);
            y = 740.0;
        }
        y -= 14.0;
        const BrRec* r = &brs[i];
        char ckt_esc[24];
        pdf_escape_copy(r->ckt, ckt_esc, sizeof(ckt_esc));
        if (i % 2 == 1) sb_appendf(&pages[page_idx], "0.97 0.98 0.99 rg 36 %.1f 540 14 re f\n", y - 3.0);
        sb_appendf(&pages[page_idx],
                   "BT /F3 8 Tf 0.08 0.10 0.14 rg 42 %.1f Td (%-5d->%-5d  %-4s %-5s  %10.2f   %12.2f   %9.2f   %8.1f%%) Tj ET\n",
                   y, r->from_bus, r->to_bus, ckt_esc, r->is_xfmr ? "XFMR" : "LINE",
                   r->p_from_mw, r->q_from_mvar, r->loss_p_mw, r->loading_pct);
    }

    int num_pages = page_idx + 1;
    FILE* f = fopen(out_path, "wb");
    if (!f) {
        for (int p = 0; p < num_pages; p++) sb_free(&pages[p]);
        return -2;
    }

    long offsets[128];
    int obj_cnt = 5 + num_pages * 2;
    fputs("%PDF-1.4\n", f);

    offsets[1] = ftell(f);
    fputs("1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n", f);

    offsets[2] = ftell(f);
    fputs("2 0 obj\n<< /Type /Pages /Kids [", f);
    for (int p = 0; p < num_pages; p++) fprintf(f, "%d 0 R ", 6 + p * 2);
    fprintf(f, "] /Count %d >>\nendobj\n", num_pages);

    offsets[3] = ftell(f);
    fputs("3 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>\nendobj\n", f);
    offsets[4] = ftell(f);
    fputs("4 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold >>\nendobj\n", f);
    offsets[5] = ftell(f);
    fputs("5 0 obj\n<< /Type /Font /Subtype /Type1 /BaseFont /Courier >>\nendobj\n", f);

    for (int p = 0; p < num_pages; p++) {
        int pg_id = 6 + p * 2;
        int cnt_id = pg_id + 1;
        offsets[pg_id] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 3 0 R /F2 4 0 R /F3 5 0 R >> >> /Contents %d 0 R >>\nendobj\n", pg_id, cnt_id);
        offsets[cnt_id] = ftell(f);
        fprintf(f, "%d 0 obj\n<< /Length %zu >>\nstream\n%sendstream\nendobj\n", cnt_id, pages[p].len, pages[p].data);
        sb_free(&pages[p]);
    }

    long xref = ftell(f);
    fprintf(f, "xref\n0 %d\n0000000000 65535 f \n", obj_cnt + 1);
    for (int id = 1; id <= obj_cnt; id++) {
        fprintf(f, "%010ld 00000 n \n", offsets[id]);
    }
    fprintf(f, "trailer\n<< /Size %d /Root 1 0 R >>\nstartxref\n%ld\n%%%%EOF\n", obj_cnt + 1, xref);
    fclose(f);
    return 0;
}

static void xml_escape_fputs(FILE* f, const char* s) {
    for (size_t i = 0; s && s[i]; i++) {
        switch (s[i]) {
            case '&': fputs("&amp;", f); break;
            case '<': fputs("&lt;", f); break;
            case '>': fputs("&gt;", f); break;
            case '"': fputs("&quot;", f); break;
            default: fputc(s[i], f); break;
        }
    }
}

static int export_c_word_doc(
    const DevEnHostApiV1* host,
    const char* out_path,
    const BusRec* buses,
    size_t n_bus,
    const BrRec* brs,
    size_t n_br
) {
    FILE* f = fopen(out_path, "wb");
    if (!f) return -2;

    double tot_gen = 0.0, tot_load = 0.0, tot_loss = 0.0;
    uint64_t slen = 0;
    const char* sum_json = host->get_table_json ? host->get_table_json(host->user_ctx, "summary", &slen) : NULL;
    if (sum_json) {
        const char* end = sum_json + strlen(sum_json);
        json_get_num(sum_json, end, "total_gen_mw", &tot_gen);
        json_get_num(sum_json, end, "total_load_mw", &tot_load);
        json_get_num(sum_json, end, "total_losses_mw", &tot_loss);
        if (host->free_host_string) host->free_host_string(host->user_ctx, sum_json);
    }

    /* WordprocessingML 2003 XML (.doc) — natively opened with styling & tables in Microsoft Word */
    fputs("<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
          "<?mso-application progid=\"Word.Document\"?>\n"
          "<w:wordDocument xmlns:w=\"http://schemas.microsoft.com/office/word/2003/wordml\">\n"
          "<w:body>\n", f);
    fputs("<w:p><w:r><w:rPr><w:b/><w:sz w:val=\"36\"/><w:color w:val=\"107C41\"/></w:rPr>"
          "<w:t>DevEN C99 Custom Plugin — Word Engineering Report</w:t></w:r></w:p>\n", f);
    fprintf(f, "<w:p><w:r><w:rPr><w:sz w:val=\"20\"/><w:color w:val=\"475569\"/></w:rPr>"
               "<w:t>Buses: %zu  |  Branches: %zu  |  Total Gen: %.2f MW  |  Total Load: %.2f MW  |  Losses: %.2f MW</w:t></w:r></w:p>\n",
            n_bus, n_br, tot_gen, tot_load, tot_loss);

    fputs("<w:p><w:r><w:rPr><w:b/><w:sz w:val=\"26\"/><w:color w:val=\"1E293B\"/></w:rPr>"
          "<w:t>1. Bus Voltage Schedule</w:t></w:r></w:p>\n", f);
    fputs("<w:tbl><w:tblPr><w:tblW w:w=\"5000\" w:type=\"pct\"/><w:tblBorders>"
          "<w:top w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/>"
          "<w:left w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/>"
          "<w:bottom w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/>"
          "<w:right w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/>"
          "<w:insideH w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/>"
          "<w:insideV w:val=\"single\" w:sz=\"4\" w:color=\"CBD5E1\"/></w:tblBorders></w:tblPr>\n", f);

    const char* b_cols[6] = {"Bus ID", "Bus Name", "Base kV", "V (pu)", "Angle (deg)", "Status"};
    fputs("<w:tr>", f);
    for (int c = 0; c < 6; c++) {
        fprintf(f, "<w:tc><w:tcPr><w:shd w:val=\"clear\" w:fill=\"1E293B\"/></w:tcPr><w:p><w:r><w:rPr><w:b/><w:color w:val=\"FFFFFF\"/></w:rPr><w:t>%s</w:t></w:r></w:p></w:tc>", b_cols[c]);
    }
    fputs("</w:tr>\n", f);

    for (size_t i = 0; i < n_bus && i < 200; i++) {
        const BusRec* b = &buses[i];
        const char* col_hex = (b->vm_pu < 0.95 || b->vm_pu > 1.05) ? "DC2626" : "0F172A";
        const char* st = (b->vm_pu < 0.95) ? "UNDER-V" : (b->vm_pu > 1.05 ? "OVER-V" : "NORMAL");
        fputs("<w:tr>", f);
        fprintf(f, "<w:tc><w:p><w:r><w:t>%d</w:t></w:r></w:p></w:tc>", b->bus_id);
        fputs("<w:tc><w:p><w:r><w:t>", f);
        xml_escape_fputs(f, b->name);
        fputs("</w:t></w:r></w:p></w:tc>", f);
        fprintf(f, "<w:tc><w:p><w:r><w:t>%.1f</w:t></w:r></w:p></w:tc>", b->base_kv);
        fprintf(f, "<w:tc><w:p><w:r><w:rPr><w:color w:val=\"%s\"/></w:rPr><w:t>%.4f</w:t></w:r></w:p></w:tc>", col_hex, b->vm_pu);
        fprintf(f, "<w:tc><w:p><w:r><w:t>%.2f</w:t></w:r></w:p></w:tc>", b->va_deg);
        fprintf(f, "<w:tc><w:p><w:r><w:rPr><w:b/><w:color w:val=\"%s\"/></w:rPr><w:t>%s</w:t></w:r></w:p></w:tc>", col_hex, st);
        fputs("</w:tr>\n", f);
    }
    fputs("</w:tbl>\n</w:body>\n</w:wordDocument>\n", f);
    fclose(f);
    return 0;
}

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
        "\"plugin_name\":\"C99 Executive PDF & Word Exporter\","
        "\"version\":\"1.0.0\","
        "\"author\":\"DevEN C SDK\","
        "\"formats\":["
          "{\"id\":\"pdf\",\"label\":\"Vector PDF Report (C99)\",\"extension\":\"pdf\",\"default_checked\":true},"
          "{\"id\":\"word\",\"label\":\"Word Engineering Report (C99)\",\"extension\":\"doc\",\"default_checked\":true}"
        "]"
        "}";
    size_t len = strlen(kManifest);
    uint64_t need = (uint64_t)len + 1;
    if (out_written) *out_written = (uint64_t)len;
    if (!out_json || out_cap < need) return (int32_t)need;
    memcpy(out_json, kManifest, len + 1);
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
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "Invalid null argument");
        return -1;
    }

    size_t n_bus = 0, n_br = 0;
    BusRec* buses = load_buses(host, &n_bus);
    BrRec* brs = load_branches(host, &n_br);

    int rc = 0;
    if (strcmp(format_id, "word") == 0) {
        rc = export_c_word_doc(host, output_file_path, buses, n_bus, brs, n_br);
    } else {
        rc = export_c_pdf(host, output_file_path, buses, n_bus, brs, n_br);
    }

    free(buses);
    free(brs);

    if (rc != 0) {
        if (err_buf && err_cap > 0) snprintf(err_buf, (size_t)err_cap, "Failed writing output file");
        return rc;
    }
    if (host->log_message) {
        char log[512];
        snprintf(log, sizeof(log), "C99 exporter wrote %s (%zu buses, %zu branches)", output_file_path, n_bus, n_br);
        host->log_message(host->user_ctx, 0, log);
    }
    return 0;
}
