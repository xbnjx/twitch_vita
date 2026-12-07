/* Twitch Vita — interface language catalog and persistent choice */
#include "ui/strings.h"
#include "store.h"

#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <string.h>

#include "app.h"
#include "log.h"

static VtLangChoice g_choice = VT_LANG_EN;

static const VtLangChoice g_ordered_langs[16] = {
    VT_LANG_ID,      /* Bahasa Indonesia */
    VT_LANG_DE,      /* Deutsch */
    VT_LANG_EN,      /* English (default) */
    VT_LANG_ES,      /* Español */
    VT_LANG_FR,      /* Français */
    VT_LANG_IT,      /* Italiano */
    VT_LANG_PT,      /* Português */
    VT_LANG_RU,      /* Русский */
    VT_LANG_AR,      /* العربية */
    VT_LANG_UR,      /* اردو */
    VT_LANG_BN,      /* বাংলা */
    VT_LANG_HI,      /* हिन्दी */
    VT_LANG_JA,      /* 日本語 */
    VT_LANG_KO,      /* 한국어 */
    VT_LANG_ZH_HANS, /* 简体中文 */
    VT_LANG_ZH_HANT, /* 繁體中文 */
};

static VtLangChoice effective(void) {
    if (g_choice > VT_LANG_AUTO && g_choice < VT_LANG_CHOICE_COUNT)
        return g_choice;
    return VT_LANG_EN;
}

int kick_is_en(void) {
    return effective() == VT_LANG_EN;
}

int kick_is_pt(void) {
    return effective() == VT_LANG_PT;
}

const char *kick_tr(const char *es, const char *en, const char *pt) {
    if (effective() == VT_LANG_ES) return es ? es : en;
    if (effective() == VT_LANG_PT) return pt ? pt : en;
    return en ? en : es;
}

const char *vt_str(VtStringId id) {
    const char *s = vt_str_in(effective(), id);
    if (!s) s = vt_str_in(VT_LANG_EN, id);
    if (!s) s = vt_str_in(VT_LANG_ES, id);
    return s ? s : "";
}

/* Native display labels so each language is easily identifiable. */
const char *vt_lang_label(VtLangChoice choice) {
    switch (choice) {
    case VT_LANG_ID:      return "Bahasa Indonesia";
    case VT_LANG_DE:      return "Deutsch";
    case VT_LANG_EN:      return "English";
    case VT_LANG_ES:      return "Español";
    case VT_LANG_FR:      return "Français";
    case VT_LANG_IT:      return "Italiano";
    case VT_LANG_PT:      return "Português";
    case VT_LANG_RU:      return "Русский";
    case VT_LANG_AR:      return "العربية";
    case VT_LANG_UR:      return "اردو";
    case VT_LANG_BN:      return "বাংলা";
    case VT_LANG_HI:      return "हिन्दी";
    case VT_LANG_JA:      return "日本語";
    case VT_LANG_KO:      return "한국어";
    case VT_LANG_ZH_HANS: return "简体中文";
    case VT_LANG_ZH_HANT: return "繁體中文";
    default:              return "English";
    }
}

const VtLangChoice *vt_lang_ordered_list(int *out_count) {
    if (out_count) *out_count = (int)(sizeof g_ordered_langs / sizeof g_ordered_langs[0]);
    return g_ordered_langs;
}

const char *vt_lang_effective_label(void) {
    return vt_lang_label(effective());
}

VtLangChoice vt_lang_choice(void) { return effective(); }

void vt_lang_load(void) {
    kick_store_load();
    const char *al = kick_store_get_app_lang();
    g_choice = VT_LANG_EN;
    if (al && *al) {
        for (int i = VT_LANG_AUTO + 1; i < VT_LANG_CHOICE_COUNT; i++) {
            if (strcmp(al, vt_lang_code((VtLangChoice)i)) == 0) {
                g_choice = (VtLangChoice)i;
                break;
            }
        }
    }
    vt_log("lang: choice=%s effective=%s", vt_lang_code(g_choice),
           vt_lang_code(effective()));
}

void vt_lang_set_choice(VtLangChoice choice) {
    if (choice > VT_LANG_AUTO && choice < VT_LANG_CHOICE_COUNT)
        g_choice = choice;
    else
        g_choice = VT_LANG_EN;

    kick_store_set_app_lang(vt_lang_code(g_choice));

    vt_io_lock();
    sceIoMkdir(KICK_DATA_DIR, 0777);
    SceUID fd = sceIoOpen(KICK_LANG_PATH,
                          SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd >= 0) {
        const char *code = vt_lang_code(g_choice);
        sceIoWrite(fd, code, (SceSize)strlen(code));
        sceIoClose(fd);
    }
    vt_io_unlock();
    vt_log("lang set: choice=%s effective=%s", vt_lang_code(g_choice),
           vt_lang_code(effective()));
}
