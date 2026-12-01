/* sigmaos-theme-object.h: SigmaOSTheme, the live SigmaOS theme as a GObject. */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_THEME (sigmaos_theme_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTheme, sigmaos_theme, SIGMAOS, THEME, GObject)

SigmaOSTheme *sigmaos_theme_get_default (void);

guint64 sigmaos_theme_get_revision (SigmaOSTheme *self);
const char *sigmaos_theme_get_tokens_json (SigmaOSTheme *self);
GVariant *sigmaos_theme_get_tokens (SigmaOSTheme *self);
gboolean sigmaos_theme_get_fading (SigmaOSTheme *self);
gboolean sigmaos_theme_get_dark (SigmaOSTheme *self);
gboolean sigmaos_theme_get_reduce_motion (SigmaOSTheme *self);
int sigmaos_theme_get_radius (SigmaOSTheme *self);
int sigmaos_theme_get_radius_small (SigmaOSTheme *self);
const char *sigmaos_theme_get_font_family (SigmaOSTheme *self);

GdkRGBA *sigmaos_theme_get_color (SigmaOSTheme *self, const char *path);
GdkRGBA *sigmaos_theme_get_paint_color (SigmaOSTheme *self, const char *path);
double sigmaos_theme_get_number (SigmaOSTheme *self, const char *path);
int sigmaos_theme_get_font_size (SigmaOSTheme *self, const char *token);
int sigmaos_theme_get_spacing (SigmaOSTheme *self, const char *token);
int sigmaos_theme_space (SigmaOSTheme *self, double px);
PangoFontDescription *sigmaos_theme_get_font (SigmaOSTheme *self, const char *token, gboolean bold);

const char *sigmaos_theme_get_theme_name (SigmaOSTheme *self);
const char *sigmaos_theme_get_icon_theme (SigmaOSTheme *self);
char *sigmaos_theme_lookup_icon (SigmaOSTheme *self, const char *name, int size);
GFile *sigmaos_theme_lookup_icon_file (SigmaOSTheme *self, const char *name, int size);
const char *sigmaos_theme_get_language (SigmaOSTheme *self);
const char *sigmaos_theme_translate (SigmaOSTheme *self, const char *key, const char *fallback);
char *sigmaos_theme_format (SigmaOSTheme *self, const char *key, const char *fallback, const char *arg);

G_END_DECLS
