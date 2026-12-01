/* sigmaos-theme.h: the live SigmaOS theme as SigmaOS UI tokens, for C and anything that can call C.
 *
 * libsigmaos-theme is the Rust resolver every SigmaOS UI binding shares (crates/sigmaos-theme),
 * built as a C library, so a toolkit binding reads exactly the tokens the Qt and Rune kits do and
 * follows the desktop the same way. The tokens are JSON in the canonical shape of
 * spec/tokens.md; parse them with your toolkit's JSON reader (json-glib, QJsonDocument, cJSON).
 * How they change while an app runs is spec/following.md; docs/using-c.md has worked examples.
 *
 *   pkg-config --cflags --libs sigmaos-theme
 *
 * Conventions:
 *   - Every `char *` returned is UTF-8, NUL-terminated, owned by the caller: free it with
 *     sigmaos_theme_free(). NULL means "none" (no such icon, no such string, nothing new).
 *   - Every function may be called from any thread.
 *   - The SIGMAOS_UI_* overrides of spec/tokens.md apply (SIGMAOS_UI_THEME_DIR pins a theme).
 */
#ifndef SIGMAOS_THEME_H
#define SIGMAOS_THEME_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Bumped, with the library's soname (libsigmaos-theme.so.N), when a signature changes. */
#define SIGMAOS_THEME_ABI 0

/* The ABI the loaded library was built with; compare with SIGMAOS_THEME_ABI. */
uint32_t sigmaos_theme_abi_version(void);

/* Free a string this library returned. NULL is ignored. */
void sigmaos_theme_free(char *s);

/* ---- The theme now ------------------------------------------------------------------------ */

/* The tokens, resolved now, as the canonical JSON of spec/tokens.md on one line:
 * {"schema":1,"mode":"dark","palette":{"background":"#1a1b26ff",...},"radius":0,...}.
 * Colors are "#rrggbbaa". */
char *sigmaos_theme_tokens_json(void);

/* Everything at once, on one line: {"schema":1,"revision":0,"theme":"tokyo-night",
 * "iconTheme":"Yaru-blue","language":"en","tokens":{...},"colors":{"red":"#f7768eff",...},"strings":{...}}. */
char *sigmaos_theme_state_json(void);

/* The theme's name ("tokyo-night"). */
char *sigmaos_theme_name(void);

/* The freedesktop icon theme the SigmaOS theme names ("Yaru-blue" when it names none). */
char *sigmaos_theme_icon_theme(void);

/* The file icon `name` ("firefox", "org.gnome.Nautilus") resolves to at `size` device pixels
 * in that icon theme, by the lookup SigmaOS's app launcher uses (app and device icons first,
 * then loose pixmaps, then any context; an SVG over a PNG). NULL when no theme has it. */
char *sigmaos_theme_icon_lookup(const char *name, int size);

/* The kit's own strings (Cancel, Search..., "No matches for “%1”") in the display language
 * (`sigmaos language`), with English for anything untranslated:
 * {"language":"de","strings":{"common.cancel":"Abbrechen",...}}. */
char *sigmaos_theme_strings_json(void);

/* One of those strings, or NULL when the catalog has no `key`. Placeholders stay as "%1". */
char *sigmaos_theme_string(const char *key);

/* ---- Following the desktop (spec/following.md) ------------------------------------------- */

/* A running watch. It follows theme switches, edits in the theme, ~/.config/sigmaos/shell.toml,
 * the display language, fontconfig and Hyprland reloads, coalesced over 150 ms, and delivers a
 * change only when the tokens (or the icon theme, language or theme name) actually differ. The
 * initial load is never a change. */
typedef struct SigmaOSThemeWatch SigmaOSThemeWatch;

/* For a main loop. Add sigmaos_theme_watch_fd() to it, and when the fd is readable call
 * sigmaos_theme_watch_take(). With GLib:
 *
 *   static gboolean on_theme(gint fd, GIOCondition c, gpointer w) {
 *     char *json = sigmaos_theme_watch_take(w);
 *     if (json) { retheme(json); sigmaos_theme_free(json); }
 *     return G_SOURCE_CONTINUE;
 *   }
 *   SigmaOSThemeWatch *w = sigmaos_theme_watch_new();
 *   g_unix_fd_add(sigmaos_theme_watch_fd(w), G_IO_IN, on_theme, w);
 *
 * With Qt: a QSocketNotifier(fd, QSocketNotifier::Read) whose activated() calls take.
 * NULL if the watch can't be started. */
SigmaOSThemeWatch *sigmaos_theme_watch_new(void);

/* The fd to poll for readability; -1 for a callback watch. Owned by the watch: don't close or
 * read it. */
int sigmaos_theme_watch_fd(const SigmaOSThemeWatch *watch);

/* The latest change's tokens JSON, or NULL when there's none since the last take. Clears the
 * fd's readability. Several changes between two takes give the latest only. */
char *sigmaos_theme_watch_take(SigmaOSThemeWatch *watch);

/* The tokens JSON the watch has now: what it loaded when it started, then the latest change.
 * Read the starting tokens here, after creating the watch, so no change can fall between. */
char *sigmaos_theme_watch_current_json(const SigmaOSThemeWatch *watch);

/* 0 for the initial load, plus one for every change delivered: a cache key. */
uint64_t sigmaos_theme_watch_revision(const SigmaOSThemeWatch *watch);

/* Called once per change, on a background thread (not your UI thread: hand it over, with
 * g_idle_add or QMetaObject::invokeMethod). `tokens_json` is valid during the call only. */
typedef void (*SigmaOSThemeChanged)(const char *tokens_json, uint64_t revision, void *user_data);

/* Called with user_data once the watch is freed. */
typedef void (*SigmaOSThemeDestroy)(void *user_data);

/* The callback form. `destroy` may be NULL. NULL if `callback` is. */
SigmaOSThemeWatch *sigmaos_theme_watch_callback(SigmaOSThemeChanged callback, void *user_data,
                                                SigmaOSThemeDestroy destroy);

/* Stop and free a watch of either kind. Waits for a callback that is running, so never call it
 * from inside the callback. NULL is ignored. */
void sigmaos_theme_watch_free(SigmaOSThemeWatch *watch);

#ifdef __cplusplus
}
#endif

#endif /* SIGMAOS_THEME_H */
