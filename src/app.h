/* Kick Vita — shared app constants and Kick theme. */
#ifndef KICK_APP_H
#define KICK_APP_H

#define KICK_VERSION "1.00"
#define KICK_DATA_DIR "ux0:data/KickVita"
#define KICK_AUTH_PATH KICK_DATA_DIR "/auth.json"
#define KICK_SETTINGS_PATH KICK_DATA_DIR "/settings.json"
#define KICK_QUALITY_PREF_PATH KICK_DATA_DIR "/quality.txt"
#define KICK_LANG_PATH KICK_DATA_DIR "/lang.txt"
#define KICK_STATE_PATH KICK_DATA_DIR "/state.json"

#define VT_SCREEN_W 960
#define VT_SCREEN_H 544

/* Supported playback qualities (144p, 240p, 360p, HD/720p) */
#define KICK_QUALITY_HD      720
#define KICK_QUALITY_720P    720
#define KICK_QUALITY_360P    360
#define KICK_QUALITY_240P    240
#define KICK_QUALITY_144P    144
#define KICK_QUALITY_DEFAULT KICK_QUALITY_360P

/* Kick Official Dark & Neon Green Palette */
#define VT_COLOR_BG        RGBA8(7, 8, 9, 255)         /* #070809 deep black */
#define VT_COLOR_SURFACE   RGBA8(24, 27, 30, 255)      /* #181B1E cards */
#define VT_COLOR_RAISED    RGBA8(38, 41, 45, 255)      /* #26292D elevated */
#define VT_COLOR_FOCUS     RGBA8(50, 55, 60, 255)      /* #32373C active */
#define VT_COLOR_ACCENT    RGBA8(83, 252, 24, 255)     /* #53FC18 Kick Neon Green */
#define VT_COLOR_TEXT      RGBA8(250, 250, 250, 255)   /* #FAFAFA */
#define VT_COLOR_MUTED     RGBA8(160, 165, 170, 255)   /* secondary text */
#define VT_COLOR_FAINT     RGBA8(100, 105, 110, 255)   /* inactive text */
#define VT_COLOR_BORDER    RGBA8(40, 44, 48, 255)      /* subtle border */
#define VT_COLOR_DANGER    RGBA8(255, 60, 60, 255)     /* #FF3C3C Live indicator */
#define VT_COLOR_OK        RGBA8(83, 252, 24, 255)     /* Neon Green */

#endif
