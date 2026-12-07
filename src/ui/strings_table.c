/* Twitch Vita — the catalogue's index. One table per language, each in its own
 * file and each indexed by VtStringId through designated initialisers; this
 * file only maps a language to its table. */
#include "ui/strings.h"

#include <stddef.h>

extern const char *const vt_strings_de[VT_STR_COUNT];
extern const char *const vt_strings_en[VT_STR_COUNT];
extern const char *const vt_strings_es[VT_STR_COUNT];
extern const char *const vt_strings_pt[VT_STR_COUNT];
extern const char *const vt_strings_it[VT_STR_COUNT];
extern const char *const vt_strings_fr[VT_STR_COUNT];
extern const char *const vt_strings_zh_hans[VT_STR_COUNT];
extern const char *const vt_strings_zh_hant[VT_STR_COUNT];
extern const char *const vt_strings_hi[VT_STR_COUNT];
extern const char *const vt_strings_ja[VT_STR_COUNT];
extern const char *const vt_strings_ko[VT_STR_COUNT];
extern const char *const vt_strings_ar[VT_STR_COUNT];
extern const char *const vt_strings_bn[VT_STR_COUNT];
extern const char *const vt_strings_ru[VT_STR_COUNT];
extern const char *const vt_strings_id[VT_STR_COUNT];
extern const char *const vt_strings_ur[VT_STR_COUNT];

static const char *const *const g_tables[VT_LANG_CHOICE_COUNT] = {
    [VT_LANG_DE]      = vt_strings_de,
    [VT_LANG_EN]      = vt_strings_en,
    [VT_LANG_ES]      = vt_strings_es,
    [VT_LANG_PT]      = vt_strings_pt,
    [VT_LANG_IT]      = vt_strings_it,
    [VT_LANG_FR]      = vt_strings_fr,
    [VT_LANG_ZH_HANS] = vt_strings_zh_hans,
    [VT_LANG_ZH_HANT] = vt_strings_zh_hant,
    [VT_LANG_HI]      = vt_strings_hi,
    [VT_LANG_JA]      = vt_strings_ja,
    [VT_LANG_KO]      = vt_strings_ko,
    [VT_LANG_AR]      = vt_strings_ar,
    [VT_LANG_BN]      = vt_strings_bn,
    [VT_LANG_RU]      = vt_strings_ru,
    [VT_LANG_ID]      = vt_strings_id,
    [VT_LANG_UR]      = vt_strings_ur,
};

static const char *const g_codes[VT_LANG_CHOICE_COUNT] = {
    [VT_LANG_AUTO]    = "auto",
    [VT_LANG_DE]      = "de",
    [VT_LANG_EN]      = "en",
    [VT_LANG_ES]      = "es",
    [VT_LANG_PT]      = "pt",
    [VT_LANG_IT]      = "it",
    [VT_LANG_FR]      = "fr",
    [VT_LANG_ZH_HANS] = "zh-Hans",
    [VT_LANG_ZH_HANT] = "zh-Hant",
    [VT_LANG_HI]      = "hi",
    [VT_LANG_JA]      = "ja",
    [VT_LANG_KO]      = "ko",
    [VT_LANG_AR]      = "ar",
    [VT_LANG_BN]      = "bn",
    [VT_LANG_RU]      = "ru",
    [VT_LANG_ID]      = "id",
    [VT_LANG_UR]      = "ur",
};

const char *vt_str_in(VtLangChoice lang, VtStringId id) {
    if (lang <= VT_LANG_AUTO || lang >= VT_LANG_CHOICE_COUNT) return NULL;
    if (id < 0 || id >= VT_STR_COUNT) return NULL;
    return g_tables[lang][id];
}

const char *vt_lang_code(VtLangChoice lang) {
    if (lang < 0 || lang >= VT_LANG_CHOICE_COUNT) return "?";
    return g_codes[lang];
}
