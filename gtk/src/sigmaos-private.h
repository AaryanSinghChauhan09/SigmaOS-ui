/* sigmaos-private.h: what the library's files share and apps don't see. */
#pragma once

#ifndef SIGMAOS_GTK_COMPILATION
#define SIGMAOS_GTK_COMPILATION
#endif
#include "sigmaos-gtk.h"
#include "sigmaos-tokens.h"

G_BEGIN_DECLS

/* The target tokens, and the tokens on screen (mid-fade colors; everything else the target). */
const SigmaOSTokens *sigmaos_tokens (void);
const SigmaOSTokens *sigmaos_paint (void);
/* I18n.t(key, english) */
const char *sigmaos_t (const char *key, const char *fallback);

/* SIGMAOS_GTK_SNAP=out.png: render the first window and exit (sigmaos-snap.c). */
void sigmaos_snap_watch (void);

/* CSS (sigmaos-css.c) */
void sigmaos_css_install (GdkDisplay *display);
void sigmaos_css_update_structure (const SigmaOSTokens *t);
void sigmaos_css_update_colors (const SigmaOSTokens *t);

/* Text (sigmaos-draw.c) */
PangoFontDescription *sigmaos_font (int px, gboolean bold);
PangoLayout *sigmaos_layout (GtkWidget *w, const char *text, int px, gboolean bold);
/* The layout's box as Qt's Text boxes it: logical width, the font's line height. */
void sigmaos_layout_size (PangoLayout *l, int *width, int *height);
/* A glyph's box as Qt boxes it: the advance, widened by ink that overhangs it. Returns the
 * x offset to draw at inside that box. */
int sigmaos_glyph_box (PangoLayout *l, int *width, int *height);
void sigmaos_draw_layout (GtkSnapshot *s, PangoLayout *l, float x, float y, const GdkRGBA *color);
int sigmaos_line_height (int px);

/* Drawing (sigmaos-draw.c) */
void sigmaos_draw_fill (GtkSnapshot *s, const graphene_rect_t *r, float radius, const GdkRGBA *c);
void sigmaos_draw_border (GtkSnapshot *s, const graphene_rect_t *r, float radius, const SigmaOSBorder *b);
/* Fill inside the border, then the border: Qt's Rectangle with a border spec (BorderSurface). */
void sigmaos_draw_surface (GtkSnapshot *s, const graphene_rect_t *r, float radius, const GdkRGBA *fill,
                           const SigmaOSBorder *b);
SigmaOSBorder sigmaos_border_none (void);
SigmaOSBorder sigmaos_border_flat (const GdkRGBA *c, float width);
SigmaOSBorder sigmaos_border_with_width (const SigmaOSBorder *b, float width);
gboolean sigmaos_border_is_none (const SigmaOSBorder *b);
float sigmaos_border_max (const SigmaOSBorder *b);
/* The widest of each side over several specs (reserve so state changes never relayout). */
void sigmaos_border_reserve (float out[4], const SigmaOSBorder *const *specs, int n);
float sigmaos_radius (void);
float sigmaos_radius_small (void);
int sigmaos_space (double px);

/* The color a role names, on screen now (mid-fade too): foreground, dim, faint, accent, urgent,
 * success, warning, muted, background, selected, popup, tooltip, track. */
GdkRGBA sigmaos_role_color (const char *role);

/* Widgets (sigmaos-widget.c) */
/* Redraw on every repaint of the theme (fade frames), relayout on restyle. */
void sigmaos_widget_follow (GtkWidget *w);
/* Hovered (PRELIGHT) */
gboolean sigmaos_widget_hovered (GtkWidget *w);
/* Focus that should look like hover: keyboard focus (focus-visible). */
gboolean sigmaos_widget_focus_shown (GtkWidget *w);
gboolean sigmaos_widget_pressed (GtkWidget *w);
/* A click gesture that sets ACTIVE while held and calls `clicked(widget, button)` on release
 * inside. Button 0 (a synthesized test click) counts as the primary. */
typedef void (*SigmaOSClicked) (GtkWidget *w, guint button, double x, double y);
GtkGesture *sigmaos_widget_add_click (GtkWidget *w, SigmaOSClicked clicked);
/* A key controller calling `pressed`; TRUE stops the key. */
typedef gboolean (*SigmaOSKeyPressed) (GtkWidget *w, guint keyval, GdkModifierType state);
GtkEventController *sigmaos_widget_add_keys (GtkWidget *w, SigmaOSKeyPressed pressed);
gboolean sigmaos_key_is_activate (guint keyval);
/* The key a reading-direction press means: h/l as Left/Right with vim, mirrored in RTL. */
guint sigmaos_reading_key (GtkWidget *w, guint keyval, gboolean vim);
/* Children of a container widget (composite widgets with a GtkBox inside). */
void sigmaos_widget_dispose_children (GtkWidget *w);

/* Popups (sigmaos-field.c): a popover with no chrome of its own (the content draws the popups
 * surface), opened below a rect of `anchor` `gap` pixels down. */
GtkPopover *sigmaos_popup_new (GtkWidget *anchor, GtkWidget *content);
void sigmaos_popup_show_below (GtkPopover *pop, GtkWidget *anchor, const graphene_rect_t *trigger, int gap);

/* get_/set_ for a gboolean or string field backed by a property (relayout: queue a resize). */
#define SIGMAOS_BOOL_ACCESSORS(Type, type, field, PROPS, PROP, relayout)            \
  gboolean sigmaos_##type##_get_##field (Type *self) { return self->field; }        \
  void sigmaos_##type##_set_##field (Type *self, gboolean v)                        \
  {                                                                                 \
    if (self->field == !!v)                                                         \
      return;                                                                       \
    self->field = !!v;                                                              \
    if (relayout)                                                                   \
      gtk_widget_queue_resize (GTK_WIDGET (self));                                  \
    else                                                                            \
      gtk_widget_queue_draw (GTK_WIDGET (self));                                    \
    g_object_notify_by_pspec (G_OBJECT (self), PROPS[PROP]);                        \
  }

#define SIGMAOS_STRING_ACCESSORS(Type, type, field, PROPS, PROP, relayout)          \
  const char *sigmaos_##type##_get_##field (Type *self) { return self->field; }     \
  void sigmaos_##type##_set_##field (Type *self, const char *v)                     \
  {                                                                                 \
    if (!g_strcmp0 (self->field, v))                                                \
      return;                                                                       \
    g_free (self->field);                                                           \
    self->field = g_strdup (v ? v : "");                                            \
    if (relayout)                                                                   \
      gtk_widget_queue_resize (GTK_WIDGET (self));                                  \
    else                                                                            \
      gtk_widget_queue_draw (GTK_WIDGET (self));                                    \
    g_object_notify_by_pspec (G_OBJECT (self), PROPS[PROP]);                        \
  }

G_END_DECLS
