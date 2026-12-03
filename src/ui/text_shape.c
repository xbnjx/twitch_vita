/* Twitch Vita — Arabic/Urdu contextual shaping and visual RTL reordering
 * for FreeType / vita2d_font rendering. */
#include "ui/text_shape.h"

#include <stdint.h>

typedef struct {
    uint16_t cp;
    uint16_t iso;
    uint16_t fin;
    uint16_t ini;
    uint16_t med;
} ArabicForm;

/* Presentation Forms-A/B for Arabic and Urdu letters.
 * ini == 0 means right-joining only (connects to preceding letter, not next).
 * fin == 0 && ini == 0 means non-joining (isolated only). */
static const ArabicForm g_forms[] = {
    { 0x0621, 0xFE80, 0x0000, 0x0000, 0x0000 }, /* HAMZA */
    { 0x0622, 0xFE81, 0xFE82, 0x0000, 0x0000 }, /* ALEF WITH MADDA ABOVE */
    { 0x0623, 0xFE83, 0xFE84, 0x0000, 0x0000 }, /* ALEF WITH HAMZA ABOVE */
    { 0x0624, 0xFE85, 0xFE86, 0x0000, 0x0000 }, /* WAW WITH HAMZA ABOVE */
    { 0x0625, 0xFE87, 0xFE88, 0x0000, 0x0000 }, /* ALEF WITH HAMZA BELOW */
    { 0x0626, 0xFE89, 0xFE8A, 0xFE8B, 0xFE8C }, /* YEH WITH HAMZA ABOVE */
    { 0x0627, 0xFE8D, 0xFE8E, 0x0000, 0x0000 }, /* ALEF */
    { 0x0628, 0xFE8F, 0xFE90, 0xFE91, 0xFE92 }, /* BEH */
    { 0x0629, 0xFE93, 0xFE94, 0x0000, 0x0000 }, /* TEH MARBUTA */
    { 0x062A, 0xFE95, 0xFE96, 0xFE97, 0xFE98 }, /* TEH */
    { 0x062B, 0xFE99, 0xFE9A, 0xFE9B, 0xFE9C }, /* THEH */
    { 0x062C, 0xFE9D, 0xFE9E, 0xFE9F, 0xFEA0 }, /* JEEM */
    { 0x062D, 0xFEA1, 0xFEA2, 0xFEA3, 0xFEA4 }, /* HAH */
    { 0x062E, 0xFEA5, 0xFEA6, 0xFEA7, 0xFEA8 }, /* KHAH */
    { 0x062F, 0xFEA9, 0xFEAA, 0x0000, 0x0000 }, /* DAL */
    { 0x0630, 0xFEAB, 0xFEAC, 0x0000, 0x0000 }, /* THAL */
    { 0x0631, 0xFEAD, 0xFEAE, 0x0000, 0x0000 }, /* REH */
    { 0x0632, 0xFEAF, 0xFEB0, 0x0000, 0x0000 }, /* ZAIN */
    { 0x0633, 0xFEB1, 0xFEB2, 0xFEB3, 0xFEB4 }, /* SEEN */
    { 0x0634, 0xFEB5, 0xFEB6, 0xFEB7, 0xFEB8 }, /* SHEEN */
    { 0x0635, 0xFEB9, 0xFEBA, 0xFEBB, 0xFEBC }, /* SAD */
    { 0x0636, 0xFEBD, 0xFEBE, 0xFEBF, 0xFEC0 }, /* DAD */
    { 0x0637, 0xFEC1, 0xFEC2, 0xFEC3, 0xFEC4 }, /* TAH */
    { 0x0638, 0xFEC5, 0xFEC6, 0xFEC7, 0xFEC8 }, /* ZAH */
    { 0x0639, 0xFEC9, 0xFECA, 0xFECB, 0xFECC }, /* AIN */
    { 0x063A, 0xFECD, 0xFECE, 0xFECF, 0xFED0 }, /* GHAIN */
    { 0x0640, 0x0640, 0x0640, 0x0640, 0x0640 }, /* TATWEEL */
    { 0x0641, 0xFED1, 0xFED2, 0xFED3, 0xFED4 }, /* FEH */
    { 0x0642, 0xFED5, 0xFED6, 0xFED7, 0xFED8 }, /* QAF */
    { 0x0643, 0xFED9, 0xFEDA, 0xFEDB, 0xFEDC }, /* KAF */
    { 0x0644, 0xFEDD, 0xFEDE, 0xFEDF, 0xFEE0 }, /* LAM */
    { 0x0645, 0xFEE1, 0xFEE2, 0xFEE3, 0xFEE4 }, /* MEEM */
    { 0x0646, 0xFEE5, 0xFEE6, 0xFEE7, 0xFEE8 }, /* NOON */
    { 0x0647, 0xFEE9, 0xFEEA, 0xFEEB, 0xFEEC }, /* HEH */
    { 0x0648, 0xFEED, 0xFEEE, 0x0000, 0x0000 }, /* WAW */
    { 0x0649, 0xFEEF, 0xFEF0, 0x0000, 0x0000 }, /* ALEF MAKSURA */
    { 0x064A, 0xFEF1, 0xFEF2, 0xFEF3, 0xFEF4 }, /* YEH */
    /* Urdu / Persian extensions */
    { 0x0679, 0xFB66, 0xFB67, 0xFB68, 0xFB69 }, /* TTEH */
    { 0x067E, 0xFB56, 0xFB57, 0xFB58, 0xFB59 }, /* PEH */
    { 0x0686, 0xFB7A, 0xFB7B, 0xFB7C, 0xFB7D }, /* TCHEH */
    { 0x0688, 0xFB88, 0xFB89, 0x0000, 0x0000 }, /* DDAL */
    { 0x0691, 0xFB8C, 0xFB8D, 0x0000, 0x0000 }, /* RREH */
    { 0x0698, 0xFB8A, 0xFB8B, 0x0000, 0x0000 }, /* JEH */
    { 0x06A9, 0xFB8E, 0xFB8F, 0xFB90, 0xFB91 }, /* KEHEH */
    { 0x06AF, 0xFB92, 0xFB93, 0xFB94, 0xFB95 }, /* GAF */
    { 0x06BA, 0xFB9E, 0xFB9F, 0x0000, 0x0000 }, /* NOON GHUNNA */
    { 0x06BE, 0xFBAA, 0xFBAB, 0xFBAC, 0xFBAD }, /* HEH DOACHASHMEE */
    { 0x06C1, 0xFBA6, 0xFBA7, 0xFBA8, 0xFBA9 }, /* HEH GOAL */
    { 0x06C3, 0xFBA4, 0xFBA5, 0x0000, 0x0000 }, /* TEH MARBUTA GOAL */
    { 0x06CC, 0xFBFC, 0xFBFD, 0xFBFE, 0xFBFF }, /* FARSI YEH */
    { 0x06D2, 0xFBAE, 0xFBAF, 0x0000, 0x0000 }, /* YEH BARREE */
};

static const ArabicForm *find_form(uint32_t cp) {
    int lo = 0;
    int hi = (int)(sizeof g_forms / sizeof g_forms[0]) - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (g_forms[mid].cp == cp) return &g_forms[mid];
        if (g_forms[mid].cp < cp) lo = mid + 1;
        else hi = mid - 1;
    }
    return NULL;
}

static int is_transparent(uint32_t cp) {
    return (cp >= 0x064B && cp <= 0x065F) || cp == 0x0670 ||
           (cp >= 0x06D6 && cp <= 0x06ED);
}

static int is_arabic_cp(uint32_t cp) {
    return (cp >= 0x0600 && cp <= 0x06FF) ||
           (cp >= 0x0750 && cp <= 0x077F) ||
           (cp >= 0x08A0 && cp <= 0x08FF);
}

static int utf8_next_cp(const unsigned char *p, uint32_t *cp) {
    int len = *p >= 0xf0 ? 4 : *p >= 0xe0 ? 3 : *p >= 0xc0 ? 2 : 1;
    for (int i = 1; i < len; i++) {
        if ((p[i] & 0xc0) != 0x80) { len = 1; break; }
    }
    switch (len) {
    case 4: *cp = ((p[0] & 0x07u) << 18) | ((p[1] & 0x3fu) << 12) |
                  ((p[2] & 0x3fu) << 6) | (p[3] & 0x3fu); break;
    case 3: *cp = ((p[0] & 0x0fu) << 12) | ((p[1] & 0x3fu) << 6) |
                  (p[2] & 0x3fu); break;
    case 2: *cp = ((p[0] & 0x1fu) << 6) | (p[1] & 0x3fu); break;
    default: *cp = p[0]; break;
    }
    return len;
}

static int utf8_put_cp(char *dst, uint32_t cp) {
    if (cp < 0x80) { dst[0] = (char)cp; return 1; }
    if (cp < 0x800) {
        dst[0] = (char)(0xc0 | (cp >> 6));
        dst[1] = (char)(0x80 | (cp & 0x3f));
        return 2;
    }
    if (cp < 0x10000) {
        dst[0] = (char)(0xe0 | (cp >> 12));
        dst[1] = (char)(0x80 | ((cp >> 6) & 0x3f));
        dst[2] = (char)(0x80 | (cp & 0x3f));
        return 3;
    }
    dst[0] = (char)(0xf0 | (cp >> 18));
    dst[1] = (char)(0x80 | ((cp >> 12) & 0x3f));
    dst[2] = (char)(0x80 | ((cp >> 6) & 0x3f));
    dst[3] = (char)(0x80 | (cp & 0x3f));
    return 4;
}

static int is_ltr_strong(uint32_t cp) {
    return (cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z') ||
           (cp >= '0' && cp <= '9') ||
           (cp >= 0x00C0 && cp <= 0x02AF);
}

static int is_ltr_weak_sep(uint32_t cp) {
    return cp == '.' || cp == ':' || cp == '-' || cp == '_' ||
           cp == '/' || cp == '@' || cp == '%' || cp == '+';
}

static uint32_t mirror_bracket(uint32_t cp) {
    switch (cp) {
    case '(': return ')';
    case ')': return '(';
    case '[': return ']';
    case ']': return '[';
    case '<': return '>';
    case '>': return '<';
    case '{': return '}';
    case '}': return '{';
    case 0x00AB: return 0x00BB;
    case 0x00BB: return 0x00AB;
    default: return cp;
    }
}

const char *vt_text_shape_utf8(const char *src, char *dst, size_t dst_cap) {
    if (!src || !*src || !dst || dst_cap < 8) return src;

    /* Fast path: check if any Arabic/Urdu code point is present. */
    int has_arabic = 0;
    const unsigned char *scan = (const unsigned char *)src;
    while (*scan) {
        if (*scan >= 0xd8) {
            uint32_t cp = 0;
            int len = utf8_next_cp(scan, &cp);
            if (is_arabic_cp(cp)) { has_arabic = 1; break; }
            scan += len;
        } else {
            scan++;
        }
    }
    if (!has_arabic) return src;

    enum { MAX_CPS = 512 };
    uint32_t raw[MAX_CPS];
    int n = 0;
    const unsigned char *p = (const unsigned char *)src;
    while (*p && n < MAX_CPS) {
        uint32_t cp = 0;
        int len = utf8_next_cp(p, &cp);
        raw[n++] = cp;
        p += len;
    }

    /* Contextual shaping + Lam-Alif ligatures */
    uint32_t shaped[MAX_CPS];
    int sn = 0;
    for (int i = 0; i < n; i++) {
        uint32_t cur = raw[i];
        if (is_transparent(cur)) {
            shaped[sn++] = cur;
            continue;
        }
        const ArabicForm *f = find_form(cur);
        if (!f) {
            shaped[sn++] = cur;
            continue;
        }

        /* Look backward for previous non-transparent character */
        int prev_joins_next = 0;
        for (int j = i - 1; j >= 0; j--) {
            if (is_transparent(raw[j])) continue;
            const ArabicForm *pf = find_form(raw[j]);
            if (pf && pf->ini != 0) prev_joins_next = 1;
            break;
        }

        /* Lam-Alif ligature check */
        if (cur == 0x0644) {
            int next_idx = -1;
            for (int j = i + 1; j < n; j++) {
                if (!is_transparent(raw[j])) { next_idx = j; break; }
            }
            if (next_idx >= 0) {
                uint32_t nxt = raw[next_idx];
                uint32_t lig = 0;
                if (nxt == 0x0622) lig = prev_joins_next ? 0xFEF6 : 0xFEF5;
                else if (nxt == 0x0623) lig = prev_joins_next ? 0xFEF8 : 0xFEF7;
                else if (nxt == 0x0625) lig = prev_joins_next ? 0xFEFA : 0xFEF9;
                else if (nxt == 0x0627) lig = prev_joins_next ? 0xFEFC : 0xFEFB;
                if (lig) {
                    shaped[sn++] = lig;
                    i = next_idx;
                    continue;
                }
            }
        }

        /* Look forward for next non-transparent character */
        int next_joins_prev = 0;
        for (int j = i + 1; j < n; j++) {
            if (is_transparent(raw[j])) continue;
            const ArabicForm *nf = find_form(raw[j]);
            if (nf && nf->fin != 0) next_joins_prev = 1;
            break;
        }

        int join_prev = prev_joins_next && (f->fin != 0);
        int join_next = next_joins_prev && (f->ini != 0);
        if (join_prev && join_next && f->med) shaped[sn++] = f->med;
        else if (join_prev && f->fin) shaped[sn++] = f->fin;
        else if (join_next && f->ini) shaped[sn++] = f->ini;
        else shaped[sn++] = f->iso;
    }

    /* Visual RTL reordering: reverse the array, then un-reverse embedded LTR runs */
    uint32_t vis[MAX_CPS];
    for (int i = 0; i < sn; i++) {
        vis[i] = mirror_bracket(shaped[sn - 1 - i]);
    }
    for (int i = 0; i < sn; ) {
        if (is_ltr_strong(vis[i])) {
            int start = i;
            int end = i;
            while (end + 1 < sn) {
                uint32_t nc = vis[end + 1];
                if (is_ltr_strong(nc)) {
                    end++;
                } else if (is_ltr_weak_sep(nc) && end + 2 < sn && is_ltr_strong(vis[end + 2])) {
                    end += 2;
                } else {
                    break;
                }
            }
            /* Reverse [start..end] back to LTR */
            for (int l = start, r = end; l < r; l++, r--) {
                uint32_t tmp = vis[l];
                vis[l] = vis[r];
                vis[r] = tmp;
            }
            i = end + 1;
        } else {
            i++;
        }
    }

    size_t out = 0;
    for (int i = 0; i < sn; i++) {
        if (out + 5 >= dst_cap) break;
        out += (size_t)utf8_put_cp(dst + out, vis[i]);
    }
    dst[out] = '\0';
    return dst;
}
