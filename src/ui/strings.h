/* Kick Vita — user-facing text in German, English, Spanish, Portuguese, Italian
 * and French.
 *
 * Every string the app puts on screen goes through vt_str(). Log lines do
 * NOT: they are developer-facing and stay as they are. Neither do the unit
 * words in parse.c's age_minutes() — those read YouTube's own output and have
 * to follow the region's hl, not the interface language.
 *
 * The catalogue is one table per language (strings_de.c ... strings_fr.c),
 * each indexed by the enum below through designated initialisers, so a
 * translation cannot drift out of alignment with its key the way positional
 * arrays can. German is the original. tests/test_strings.c checks that every
 * language has every entry and that printf conversions, button glyphs and key
 * names match the German. */
#ifndef KICK_UI_STRINGS_H
#define KICK_UI_STRINGS_H

typedef enum {
    VT_LANG_AUTO = 0, /* follow the region's hl */
    VT_LANG_DE,
    VT_LANG_EN,
    /* Append only: lang.txt stores the choice as its index. */
    VT_LANG_ES,
    VT_LANG_PT,
    VT_LANG_IT,
    VT_LANG_FR,
    VT_LANG_ZH_HANS,
    VT_LANG_ZH_HANT,
    VT_LANG_HI,
    VT_LANG_JA,
    VT_LANG_KO,
    VT_LANG_AR,
    VT_LANG_BN,
    VT_LANG_RU,
    VT_LANG_ID,
    VT_LANG_UR,
    VT_LANG_CHOICE_COUNT
} VtLangChoice;

/* Reads the stored choice. Call once at startup: defaults to English. */
void vt_lang_load(void);
VtLangChoice vt_lang_choice(void);
void vt_lang_set_choice(VtLangChoice choice);
const char *vt_lang_label(VtLangChoice choice);
const VtLangChoice *vt_lang_ordered_list(int *out_count);
int kick_is_en(void);
int kick_is_pt(void);
const char *kick_tr(const char *es, const char *en, const char *pt);
#define twitch_tr kick_tr
#define twitch_is_en kick_is_en
#define twitch_is_pt kick_is_pt
/* What the app is actually speaking right now, as that language's own name
 * ("Deutsch", "English", "Español", ...). Shown beside the Automatic entry
 * so that choice is not a promise the user has to go and verify somewhere
 * else. */
const char *vt_lang_effective_label(void);

typedef enum {
    /* --- app-wide ---------------------------------------------------- */
    S_CANCEL_HINT,
    S_CANCELLING,
    S_NO_NETWORK,
    S_CONNECT_WIFI,
    S_NET_INIT_FAILED,

    /* --- tabs and the shell ------------------------------------------ */
    S_TAB_HOME,
    S_TAB_SEARCH,
    S_TAB_SUBS,
    S_TAB_MORE,
    S_SEARCH_PROMPT,
    S_SEARCHING,
    S_SEARCH_FAILED,
    S_CHECK_NETWORK,
    S_LOADING_MORE,
    S_LOADING_HOME,
    S_LOADING_NEW_VIDEOS,
    S_LOADING_CHANNELS,
    S_LOADING_CHANNEL_VIDEOS,
    S_CHANNEL_UNAVAILABLE,
    S_NOT_SIGNED_IN,
    S_SIGN_IN_MORE_TAB,
    S_NO_NEW_VIDEOS,
    S_UNKNOWN_ERROR,
    S_SUBSCRIBING,
    S_UNSUBSCRIBING,
    S_SUBSCRIBE_FAILED,
    S_UNSUBSCRIBE_FAILED,
    S_SUBSCRIBED,
    S_UNSUBSCRIBED,
    S_CHANNELS_ALPHA,
    S_CHANNELS_RECENT,
    S_NEW_VIDEOS,
    S_SUFFIX_CHANNELS,
    S_NO_CHANNELS_FOUND,
    S_NO_SUBSCRIBED_CHANNELS,
    S_SEARCH_EMPTY,
    S_NO_VIDEOS,
    S_RECENTLY_WATCHED,
    S_NOTHING_WATCHED_YET,
    S_RECENT_SEARCHES,
    S_NOTHING_SEARCHED_YET,
    S_HINT_HISTORY,
    S_HINT_SEARCH_RECENT,
    S_HINT_SEARCHES_VIEW,
    S_HINT_SEARCHES_EMPTY,

    /* --- home empty state -------------------------------------------- */
    S_NO_VIDEOS_LOADED,
    S_CHECK_WIFI_RESTART,
    S_HOME_LINE_SEARCH,
    S_HOME_LINE_SUBS,
    S_HOME_LINE_SIGNIN,

    /* --- hint bars ---------------------------------------------------- */
    S_HINT_CHANNEL_UNSUB,
    S_HINT_CHANNEL_SUB,
    S_HINT_SEARCH_CHANNELS,
    S_HINT_SEARCH_VIDEOS,
    S_HINT_SUBS_CHANNELS_RECENT,
    S_HINT_SUBS_CHANNELS_ALPHA,
    S_HINT_SUBS_VIDEOS,
    S_HINT_HOME,

    /* --- sign in / out ------------------------------------------------ */
    S_SIGNIN_TITLE,
    S_SIGNIN_STARTING,
    S_SIGNIN_IMPOSSIBLE,
    S_GOOGLE_UNREACHABLE,
    S_SIGNIN_WITH_GOOGLE,
    S_SIGNIN_INSTRUCTION,
    S_SIGNED_IN,
    S_SIGNED_IN_NOT_SAVED,
    S_SIGNIN_AGAIN_AFTER_RESTART,
    S_SIGNIN_CANCELLED,
    S_CODE_EXPIRED,
    S_TRY_AGAIN,
    S_YOU_ARE_SIGNED_IN,
    S_SUBS_APPEAR_IN_FEED,
    S_HINT_SIGNOUT,
    S_REALLY_SIGN_OUT,
    S_SIGNOUT_CONSEQUENCE,
    S_HINT_CONFIRM_SIGNOUT,
    S_SIGNING_OUT,
    S_SIGNED_OUT,
    S_REVOKE_FAILED,

    /* --- player ------------------------------------------------------- */
    S_LOADING_VIDEO,
    S_VIDEO_UNPLAYABLE,
    S_NETWORK_ERROR,
    S_HD_UNAVAILABLE,
    S_STARTING_LOWER_QUALITY,
    S_SEEKING,
    S_RESUMING,
    S_HD_PLAYBACK_BROKEN,
    S_CONTINUE_IN,
    S_HD_STREAM_FAILED,
    S_QUALITY_SWITCH_FAILED,
    S_PLAYBACK_ERROR,
    S_VIDEO_ENDED,
    S_SWITCHING_TO,
    S_SWITCHING_TO_HD,
    S_QUALITY_THIS_VIDEO_ONLY,
    S_HINT_PLAYER_PAUSED,
    S_HINT_PLAYER_PLAYING,
    /* For videos whose Triangle menu stays closed (Shorts, live): the legend
     * must not advertise a key that does nothing. */
    S_HINT_PLAYER_PAUSED_PLAIN,
    S_HINT_PLAYER_PLAYING_PLAIN,
    S_PREPARING_HD,
    S_NO_HD_STREAM,
    S_YOUTUBE_UNREACHABLE,
    S_BUFFERING,
    /* Untranslated in every language on purpose: YouTube's own badge reads
     * LIVE everywhere, and the player HUD should say the same word the list
     * did. */
    S_LIVE,

    /* --- the Mehr tab -------------------------------------------------- */
    S_ROW_ACCOUNT,
    S_ROW_QUALITY,
    S_ROW_REGION,
    S_ROW_LANGUAGE,
    S_ROW_SORT,
    S_ROW_LOG,
    S_ROW_CACHE,
    S_ROW_NETWORK,
    S_ROW_VERSION,
    S_SIGNED_IN_VALUE,
    S_NOT_SIGNED_IN_VALUE,
    S_QUALITY_STANDARD,
    S_CONNECTED,
    S_DISCONNECTED,
    S_LANG_AUTOMATIC,
    S_SORT_RECENT,
    S_SORT_ALPHA,
    S_CACHE_CONFIRM_TITLE,
    S_CACHE_CLEAR,
    S_CACHE_KEEP,
    S_HINT_SETTINGS_MODAL,
    S_HINT_SETTINGS_ACCOUNT_IN,
    S_HINT_SETTINGS_ACCOUNT_OUT,
    S_HINT_SETTINGS_CHANGE,
    S_HINT_SETTINGS_OPEN,
    S_HINT_SETTINGS_CLEAR,
    S_HINT_SETTINGS_PLAIN,

    /* --- log viewer ---------------------------------------------------- */
    S_INPUT_TOO_LONG,
    S_INPUT_CONFIRM,

    S_LOG_TAIL_SUFFIX,
    S_LOG_EMPTY,
    S_LOG_NO_PREVIOUS,
    S_HINT_LOG_CURRENT,
    S_HINT_LOG_PREVIOUS,
    /* Error texts that reach the screen through yt_last_error(). */
    S_ERR_TRANSPORT,
    S_ERR_HTTP,
    S_ERR_EMPTY_RESPONSE,
    S_ERR_AUTH_REFRESH,
    S_ERR_NO_STREAM_DATA,
    S_SIGNIN_DENIED,

    /* --- Twitch Vita UI strings -------------------------------------- */
    S_TV_NO_INET,
    S_TV_CONNECT_WIFI,
    S_TV_NET_INIT_ERR,
    S_TV_CHECK_NET_STATUS,
    S_TV_ENTER_TEXT,
    S_TV_TAP_CANCEL,
    S_TV_VIEWERS_WORD,
    S_TV_LIVE_BADGE,
    S_TV_CHANNEL_OFFLINE_SHORT,
    S_TV_TAP_CHANNEL_VODS,
    S_TV_NO_LIVE_STREAMS,
    S_TV_TAP_SEARCH_EXPLORE,
    S_TV_TAB_LIVE,
    S_TV_TAB_FOLLOWING,
    S_TV_TAB_SETTINGS,
    S_TV_SEARCH_PROMPT,
    S_TV_SEARCHING_TWITCH,
    S_TV_LOADING_FOLLOWED,
    S_TV_LOADING_LIVE,
    S_TV_UPDATING_FOLLOWED,
    S_TV_UPDATING_LIVE,
    S_TV_LOGGED_OUT,
    S_TV_SEARCH_PLACEHOLDER,
    S_TV_MY_CHANNEL,
    S_TV_SEARCH_TITLE,
    S_TV_NO_RESULTS_FOR,
    S_TV_SEARCH_HINT,
    S_TV_BACK_PREV_TAB,
    S_TV_SIGNIN_ACCOUNT_TITLE,
    S_TV_SIGNIN_ACCOUNT_DESC,
    S_TV_SIGNIN_QR_BTN,
    S_TV_YOUR_FOLLOWED,
    S_TV_NO_FOLLOWED_YET,
    S_TV_RELOAD_FOLLOWED,
    S_TV_QUALITY_PREF,
    S_TV_INTERFACE_LANG,
    S_TV_CONNECTED_ACCOUNT,
    S_TV_LOGOUT_UNLINK,
    S_TV_TWITCH_ACCOUNT,
    S_TV_CREDITS_AUTHOR,
    S_TV_CREDITS_WEB,
    S_TV_LOGOUT_CONFIRM_TITLE,
    S_TV_YES,
    S_TV_NO,
    S_TV_SUBTAB_LIVE,
    S_TV_SUBTAB_VODS,
    S_TV_SUBTAB_CLIPS,
    S_TV_LOADING_CHANNEL_FMT,
    S_TV_FAILED_LOAD_CHANNEL,
    S_TV_UNFOLLOWED,
    S_TV_SIGNIN_TO_FOLLOW,
    S_TV_FOLLOWING_USER,
    S_TV_LOADING_CLIPS,
    S_TV_BACK,
    S_TV_LIVE_CAPS,
    S_TV_VERIFIED_CHANNEL,
    S_TV_FOLLOWING_CAPS,
    S_TV_FOLLOW_CAPS,
    S_TV_BROADCASTING_LIVE,
    S_TV_CATEGORY_FMT,
    S_TV_VIEWERS_FMT,
    S_TV_WATCH_LIVE,
    S_TV_CHANNEL_OFFLINE,
    S_TV_NOT_LIVE_NOW,
    S_TV_TAP_VODS_PAST,
    S_TV_NO_VODS,
    S_TV_PREV_PAGE,
    S_TV_PAGE_VIDEOS_FMT,
    S_TV_NEXT_PAGE,
    S_TV_NO_CLIPS,
    S_TV_PAGE_CLIPS_FMT,
    S_TV_UNFOLLOW_USER_Q,
    S_TV_UNFOLLOW_WARN,
    S_TV_BTN_UNFOLLOW,
    S_TV_BTN_CANCEL,
    S_TV_ACTIVE_SESSION,
    S_TV_USER_LBL,
    S_TV_EMAIL_LBL,
    S_TV_ACCOUNT_SYNCED,
    S_TV_BTN_LOGOUT_UNLINK,
    S_TV_HINT_LOGOUT_BACK,
    S_TV_LINK_TWITCH_ACCOUNT,
    S_TV_OR_OPEN_MOBILE,
    S_TV_CODE_LBL,
    S_TV_LINK_ONE_TAP,
    S_TV_COMPATIBLE_DEVICES,
    S_TV_SCAN_QR_TITLE,
    S_TV_SCAN_QR_DESC,
    S_TV_AUTH_LINK_TITLE,
    S_TV_AUTH_LINK_DESC,
    S_TV_ALL_SET,
    S_TV_AUTO_CONNECT_DESC,
    S_TV_LINK_SUCCESS_WELCOME,
    S_TV_WAIT_CONFIRM_PHONE,
    S_TV_GEN_NEW_CODE,
    S_TV_VOD_LIMIT_ERR,
    S_TV_LOADING_DOTS,
    S_TV_RELOADING_STREAM,
    S_TV_ERR_RELOAD_STREAM,
    S_TV_STREAM_RELOADED,
    S_TV_SWITCHING_HD,
    S_TV_SWITCHING_RES_FMT,
    S_TV_ERR_CHANGE_RES,
    S_TV_SELECT_QUALITY,
    S_TV_EXIT,
    S_TV_FOLLOWING,
    S_TV_FOLLOW,

    VT_STR_COUNT
} VtStringId;

const char *vt_str(VtStringId id);

/* One language's text for an entry, with neither the AUTO resolution nor the
 * fallback: NULL when `lang` is AUTO or out of range, or when that language
 * has no text for the entry. This is what strings.c and the parity test read. */
const char *vt_str_in(VtLangChoice lang, VtStringId id);
/* "de", "en", "es", ... for log lines and the test's report; "auto" for AUTO. */
const char *vt_lang_code(VtLangChoice lang);

#endif
