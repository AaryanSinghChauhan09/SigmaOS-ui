/* sigmaos-navigation.h: Keycap, KeyCombo, ShortcutSheet, Toolbar, ToolbarSeparator, Tabs and
 * IconRail (spec/components/navigation.md). Menus are in sigmaos-navigation-menu.h. */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_KEYCAP (sigmaos_keycap_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSKeycap, sigmaos_keycap, SIGMAOS, KEYCAP, GtkWidget)
GtkWidget *sigmaos_keycap_new (const char *key);
const char *sigmaos_keycap_get_key (SigmaOSKeycap *self);
void sigmaos_keycap_set_key (SigmaOSKeycap *self, const char *key);
const char *sigmaos_keycap_get_label (SigmaOSKeycap *self);
const char *sigmaos_keycap_get_foreground (SigmaOSKeycap *self);
void sigmaos_keycap_set_foreground (SigmaOSKeycap *self, const char *role);
char *sigmaos_keycap_normalize (const char *key);

#define SIGMAOS_TYPE_KEY_COMBO (sigmaos_key_combo_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSKeyCombo, sigmaos_key_combo, SIGMAOS, KEY_COMBO, GtkWidget)
GtkWidget *sigmaos_key_combo_new (const char *keys);
const char *sigmaos_key_combo_get_keys (SigmaOSKeyCombo *self);
void sigmaos_key_combo_set_keys (SigmaOSKeyCombo *self, const char *keys);
char **sigmaos_key_combo_split (const char *combo);

#define SIGMAOS_TYPE_SHORTCUT_SHEET (sigmaos_shortcut_sheet_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSShortcutSheet, sigmaos_shortcut_sheet, SIGMAOS, SHORTCUT_SHEET, GtkWidget)
GtkWidget *sigmaos_shortcut_sheet_new (void);
void sigmaos_shortcut_sheet_add_group (SigmaOSShortcutSheet *self, const char *title);
void sigmaos_shortcut_sheet_add_shortcut (SigmaOSShortcutSheet *self, const char *combo, const char *description);
void sigmaos_shortcut_sheet_remove_all (SigmaOSShortcutSheet *self);
int sigmaos_shortcut_sheet_get_columns (SigmaOSShortcutSheet *self);
void sigmaos_shortcut_sheet_set_columns (SigmaOSShortcutSheet *self, int columns);

#define SIGMAOS_TYPE_TOOLBAR_SEPARATOR (sigmaos_toolbar_separator_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSToolbarSeparator, sigmaos_toolbar_separator, SIGMAOS, TOOLBAR_SEPARATOR, GtkWidget)
GtkWidget *sigmaos_toolbar_separator_new (void);

#define SIGMAOS_TYPE_TOOLBAR (sigmaos_toolbar_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSToolbar, sigmaos_toolbar, SIGMAOS, TOOLBAR, GtkWidget)
GtkWidget *sigmaos_toolbar_new (void);
void sigmaos_toolbar_append_leading (SigmaOSToolbar *self, GtkWidget *child);
void sigmaos_toolbar_append_center (SigmaOSToolbar *self, GtkWidget *child);
void sigmaos_toolbar_append_trailing (SigmaOSToolbar *self, GtkWidget *child);
void sigmaos_toolbar_append_separator (SigmaOSToolbar *self);
void sigmaos_toolbar_remove (SigmaOSToolbar *self, GtkWidget *child);
gboolean sigmaos_toolbar_get_overflow (SigmaOSToolbar *self);
void sigmaos_toolbar_set_overflow (SigmaOSToolbar *self, gboolean overflow);
gboolean sigmaos_toolbar_get_overflow_cursor (SigmaOSToolbar *self);
void sigmaos_toolbar_set_overflow_cursor (SigmaOSToolbar *self, gboolean cursor);
gboolean sigmaos_toolbar_get_divided (SigmaOSToolbar *self);
void sigmaos_toolbar_set_divided (SigmaOSToolbar *self, gboolean divided);
GtkWidget *sigmaos_toolbar_get_overflow_button (SigmaOSToolbar *self);

#define SIGMAOS_TYPE_TABS (sigmaos_tabs_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTabs, sigmaos_tabs, SIGMAOS, TABS, GtkWidget)
GtkWidget *sigmaos_tabs_new (const char *const *labels);
void sigmaos_tabs_append (SigmaOSTabs *self, const char *label);
void sigmaos_tabs_remove_all (SigmaOSTabs *self);
guint sigmaos_tabs_get_n_tabs (SigmaOSTabs *self);
const char *sigmaos_tabs_get_label (SigmaOSTabs *self, guint index);
int sigmaos_tabs_get_current_index (SigmaOSTabs *self);
void sigmaos_tabs_set_current_index (SigmaOSTabs *self, int index);
int sigmaos_tabs_get_cursor_index (SigmaOSTabs *self);
void sigmaos_tabs_set_cursor_index (SigmaOSTabs *self, int index);
void sigmaos_tabs_select (SigmaOSTabs *self, int index);

#define SIGMAOS_TYPE_ICON_RAIL (sigmaos_icon_rail_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSIconRail, sigmaos_icon_rail, SIGMAOS, ICON_RAIL, GtkWidget)
GtkWidget *sigmaos_icon_rail_new (void);
void sigmaos_icon_rail_append (SigmaOSIconRail *self, const char *glyph, const char *label);
void sigmaos_icon_rail_remove_all (SigmaOSIconRail *self);
guint sigmaos_icon_rail_get_n_items (SigmaOSIconRail *self);
const char *sigmaos_icon_rail_get_label (SigmaOSIconRail *self, guint index);
int sigmaos_icon_rail_get_current_index (SigmaOSIconRail *self);
void sigmaos_icon_rail_set_current_index (SigmaOSIconRail *self, int index);
int sigmaos_icon_rail_get_cursor_index (SigmaOSIconRail *self);
void sigmaos_icon_rail_set_cursor_index (SigmaOSIconRail *self, int index);
int sigmaos_icon_rail_get_item_size (SigmaOSIconRail *self);
void sigmaos_icon_rail_select (SigmaOSIconRail *self, int index);

G_END_DECLS
