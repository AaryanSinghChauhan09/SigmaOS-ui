/* sigmaos-lists.h: ListRow, ScrollArea, KeyValue and Hero (spec/components/lists.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_LIST_ROW (sigmaos_list_row_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSListRow, sigmaos_list_row, SIGMAOS, LIST_ROW, GtkWidget)

GtkWidget *sigmaos_list_row_new (const char *title);
const char *sigmaos_list_row_get_title (SigmaOSListRow *self);
void sigmaos_list_row_set_title (SigmaOSListRow *self, const char *title);
const char *sigmaos_list_row_get_subtitle (SigmaOSListRow *self);
void sigmaos_list_row_set_subtitle (SigmaOSListRow *self, const char *subtitle);
const char *sigmaos_list_row_get_status (SigmaOSListRow *self);
void sigmaos_list_row_set_status (SigmaOSListRow *self, const char *text, const char *tone);
const char *sigmaos_list_row_get_status_tone (SigmaOSListRow *self);
void sigmaos_list_row_set_status_tone (SigmaOSListRow *self, const char *tone);
const char *sigmaos_list_row_get_glyph (SigmaOSListRow *self);
void sigmaos_list_row_set_glyph (SigmaOSListRow *self, const char *glyph);
int sigmaos_list_row_get_glyph_size (SigmaOSListRow *self);
void sigmaos_list_row_set_glyph_size (SigmaOSListRow *self, int px);
void sigmaos_list_row_set_glyph_color (SigmaOSListRow *self, const GdkRGBA *color);
void sigmaos_list_row_set_leading (SigmaOSListRow *self, GtkWidget *leading);
GtkWidget *sigmaos_list_row_get_leading (SigmaOSListRow *self);
const char *sigmaos_list_row_get_value (SigmaOSListRow *self);
void sigmaos_list_row_set_value (SigmaOSListRow *self, const char *value);
void sigmaos_list_row_set_trailing (SigmaOSListRow *self, GtkWidget *trailing);
GtkWidget *sigmaos_list_row_get_trailing (SigmaOSListRow *self);
const char *sigmaos_list_row_get_trailing_glyph (SigmaOSListRow *self);
void sigmaos_list_row_set_trailing_glyph (SigmaOSListRow *self, const char *glyph);
const char *sigmaos_list_row_get_trailing_tone (SigmaOSListRow *self);
void sigmaos_list_row_set_trailing_tone (SigmaOSListRow *self, const char *tone);
const char *sigmaos_list_row_get_action_glyph (SigmaOSListRow *self);
void sigmaos_list_row_set_action_glyph (SigmaOSListRow *self, const char *glyph);
gboolean sigmaos_list_row_get_action_urgent (SigmaOSListRow *self);
void sigmaos_list_row_set_action_urgent (SigmaOSListRow *self, gboolean urgent);
gboolean sigmaos_list_row_get_action_cursor (SigmaOSListRow *self);
void sigmaos_list_row_set_action_cursor (SigmaOSListRow *self, gboolean action_cursor);
const char *sigmaos_list_row_get_action_tip (SigmaOSListRow *self);
void sigmaos_list_row_set_action_tip (SigmaOSListRow *self, const char *tip);
gboolean sigmaos_list_row_get_action_shown (SigmaOSListRow *self);
void sigmaos_list_row_set_expansion (SigmaOSListRow *self, GtkWidget *expansion);
GtkWidget *sigmaos_list_row_get_expansion (SigmaOSListRow *self);
gboolean sigmaos_list_row_get_has_cursor (SigmaOSListRow *self);
void sigmaos_list_row_set_has_cursor (SigmaOSListRow *self, gboolean has_cursor);
gboolean sigmaos_list_row_get_current (SigmaOSListRow *self);
void sigmaos_list_row_set_current (SigmaOSListRow *self, gboolean current);
gboolean sigmaos_list_row_get_disabled (SigmaOSListRow *self);
void sigmaos_list_row_set_disabled (SigmaOSListRow *self, gboolean disabled);

#define SIGMAOS_TYPE_SCROLL_AREA (sigmaos_scroll_area_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSScrollArea, sigmaos_scroll_area, SIGMAOS, SCROLL_AREA, GtkWidget)

GtkWidget *sigmaos_scroll_area_new (void);
void sigmaos_scroll_area_append (SigmaOSScrollArea *self, GtkWidget *child);
void sigmaos_scroll_area_remove (SigmaOSScrollArea *self, GtkWidget *child);
GtkWidget *sigmaos_scroll_area_get_content (SigmaOSScrollArea *self);
int sigmaos_scroll_area_get_max_height (SigmaOSScrollArea *self);
void sigmaos_scroll_area_set_max_height (SigmaOSScrollArea *self, int max_height);
int sigmaos_scroll_area_get_spacing (SigmaOSScrollArea *self);
void sigmaos_scroll_area_set_spacing (SigmaOSScrollArea *self, int spacing);
void sigmaos_scroll_area_set_spacing_token (SigmaOSScrollArea *self, const char *token);
GtkAdjustment *sigmaos_scroll_area_get_vadjustment (SigmaOSScrollArea *self);
gboolean sigmaos_scroll_area_get_overflowing (SigmaOSScrollArea *self);
void sigmaos_scroll_area_ensure_visible (SigmaOSScrollArea *self, GtkWidget *child);
void sigmaos_scroll_area_ensure_visible_range (SigmaOSScrollArea *self, double y, double height);

#define SIGMAOS_TYPE_KEY_VALUE (sigmaos_key_value_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSKeyValue, sigmaos_key_value, SIGMAOS, KEY_VALUE, GtkWidget)

GtkWidget *sigmaos_key_value_new (void);
void sigmaos_key_value_append (SigmaOSKeyValue *self, const char *label, const char *value);
void sigmaos_key_value_append_toned (SigmaOSKeyValue *self, const char *label, const char *value, const char *tone);
void sigmaos_key_value_remove_all (SigmaOSKeyValue *self);
guint sigmaos_key_value_get_n_pairs (SigmaOSKeyValue *self);
int sigmaos_key_value_get_columns (SigmaOSKeyValue *self);
void sigmaos_key_value_set_columns (SigmaOSKeyValue *self, int columns);

#define SIGMAOS_TYPE_HERO (sigmaos_hero_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSHero, sigmaos_hero, SIGMAOS, HERO, GtkWidget)

GtkWidget *sigmaos_hero_new (const char *glyph, const char *title);
const char *sigmaos_hero_get_glyph (SigmaOSHero *self);
void sigmaos_hero_set_glyph (SigmaOSHero *self, const char *glyph);
const char *sigmaos_hero_get_title (SigmaOSHero *self);
void sigmaos_hero_set_title (SigmaOSHero *self, const char *title);
const char *sigmaos_hero_get_status (SigmaOSHero *self);
void sigmaos_hero_set_status (SigmaOSHero *self, const char *status);
gboolean sigmaos_hero_get_error (SigmaOSHero *self);
void sigmaos_hero_set_error (SigmaOSHero *self, gboolean error);
double sigmaos_hero_get_glyph_opacity (SigmaOSHero *self);
void sigmaos_hero_set_glyph_opacity (SigmaOSHero *self, double opacity);
void sigmaos_hero_set_trailing (SigmaOSHero *self, GtkWidget *trailing);
GtkWidget *sigmaos_hero_get_trailing (SigmaOSHero *self);

G_END_DECLS
