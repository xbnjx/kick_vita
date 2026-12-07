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
    VT_LANG_PT, /* Brazilian Portuguese */
    VT_LANG_IT,
    VT_LANG_FR,
    VT_LANG_AR,
    VT_LANG_BN,
    VT_LANG_HI,
    VT_LANG_ID,
    VT_LANG_JA,
    VT_LANG_KO,
    VT_LANG_RU,
    VT_LANG_UR,
    VT_LANG_ZH_CN,
    VT_LANG_ZH_TW,
    VT_LANG_CHOICE_COUNT
} VtLangChoice;

/* Reads the stored choice. Call once at startup:
 * defaults to English (VT_LANG_EN). */
void vt_lang_load(void);
VtLangChoice vt_lang_choice(void);
void vt_lang_set_choice(VtLangChoice choice);
const char *vt_lang_label(VtLangChoice choice);
int vt_lang_count(void);
VtLangChoice vt_lang_at(int idx);
VtLangChoice vt_lang_cycle(int dir);
int kick_is_en(void);
int kick_is_pt(void);
const char *kick_tr(const char *es, const char *en, const char *pt);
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

    /* --- Kick Vita UI -------------------------------------------------- */
    S_K_NO_INET,
    S_K_CONNECT_WIFI,
    S_K_NET_ERR,
    S_K_CHECK_NET_STATUS,
    S_K_ENTER_TEXT,
    S_K_VIEWERS_WORD,
    S_K_LIVE_BADGE,
    S_K_NO_STREAMS,
    S_K_TAP_TO_SEARCH,
    S_K_TAB_LIVE,
    S_K_TAB_FOLLOWING,
    S_K_TAB_SETTINGS,
    S_K_SLANG_ES,
    S_K_SLANG_EN,
    S_K_SLANG_PT,
    S_K_SLANG_ALL,
    S_K_SEARCH_PROMPT,
    S_K_SEARCHING_KICK,
    S_K_LOADING_FOLLOWED,
    S_K_LOADING_LIVE,
    S_K_LOGGED_OUT,
    S_K_UPDATING_LIVE,
    S_K_UPDATING_FOLLOWED,
    S_K_SEARCH_PLACEHOLDER,
    S_K_MY_CHANNEL,
    S_K_SEARCH_KICK,
    S_K_NO_RESULTS_FMT,
    S_K_SEARCH_EMPTY_HINT,
    S_K_BACK_PREV_TAB,
    S_K_SIGNIN_ACCOUNT_TITLE,
    S_K_SIGNIN_QR_DESC,
    S_K_SIGNIN_QR_BTN,
    S_K_YOUR_FOLLOWED,
    S_K_NO_FOLLOWED_YET,
    S_K_RELOAD_FOLLOWED,
    S_K_PREF_QUALITY,
    S_K_INTERFACE_LANG,
    S_K_REC_STREAM_LANG,
    S_K_CONNECTED_ACC_FMT,
    S_K_LOGOUT_UNLINK,
    S_K_KICK_ACCOUNT,
    S_K_SIGNIN_QR_SHORT,
    S_K_CREDITS_AUTHOR,
    S_K_CREDITS_WEB,
    S_K_CONFIRM_LOGOUT,
    S_K_YES,
    S_K_NO,
    S_K_CHANNEL_LIVE_TAB,
    S_K_CHANNEL_VOD_TAB,
    S_K_LOADING_CHAN_FMT,
    S_K_LOAD_CHAN_FAIL,
    S_K_UNFOLLOWED,
    S_K_SIGNIN_TO_FOLLOW,
    S_K_FOLLOWING_TOAST,
    S_K_VOD_LIMIT_TITLE,
    S_K_VOD_LIMIT_SUB,
    S_K_BACK,
    S_K_LIVE_CAPS,
    S_K_VERIFIED_CHAN,
    S_K_FOLLOWING_CAPS,
    S_K_FOLLOW_CAPS,
    S_K_BROADCASTING_LIVE,
    S_K_CATEGORY_FMT,
    S_K_VIEWERS_FMT,
    S_K_WATCH_LIVE,
    S_K_CHANNEL_OFFLINE,
    S_K_STREAMER_NOT_LIVE,
    S_K_TAP_VODS_HINT,
    S_K_NO_VODS_AVAIL,
    S_K_PREV_PAGE,
    S_K_NEXT_PAGE,
    S_K_PAGE_OF_FMT,
    S_K_UNFOLLOW_Q_FMT,
    S_K_UNFOLLOW_DESC,
    S_K_UNFOLLOW_BTN,
    S_K_CANCEL_BTN,
    S_K_ACTIVE_SESSION,
    S_K_USER_LBL,
    S_K_EMAIL_LBL,
    S_K_ACC_SYNCED,
    S_K_HINT_LOGOUT_BACK,
    S_K_LINK_KICK_ACC,
    S_K_OR_ENTER_MOBILE,
    S_K_CODE_LBL,
    S_K_LINK_ONE_TAP,
    S_K_COMPAT_GOOGLE,
    S_K_SCAN_QR_TITLE,
    S_K_SCAN_QR_DESC,
    S_K_AUTH_LINK_TITLE,
    S_K_AUTH_LINK_DESC,
    S_K_ALL_SET,
    S_K_AUTO_CONNECT_DESC,
    S_K_LINKED_WELCOME_FMT,
    S_K_WAITING_CONFIRM,
    S_K_GEN_NEW_CODE,
    S_K_LOADING,
    S_K_RELOADING_STREAM,
    S_K_ERR_RELOAD_STREAM,
    S_K_STREAM_RELOADED,
    S_K_SWITCHING_HD,
    S_K_SWITCHING_P_FMT,
    S_K_ERR_CHANGE_RES,
    S_K_SELECT_QUALITY,
    S_K_EXIT,
    S_K_FOLLOWING_BTN,
    S_K_FOLLOW_BTN,
    S_K_LIVE_STREAM_DEF,
    S_K_CHAN_OFFLINE_DEF,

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
