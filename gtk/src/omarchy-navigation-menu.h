/* omarchy-navigation-menu.h: Menu, MenuItem, MenuSection, MenuSeparator and ContextMenu
 * (spec/components/navigation.md). */
#pragma once

#if !defined(OMARCHY_GTK_INSIDE) && !defined(OMARCHY_GTK_COMPILATION)
#error "Only <omarchy-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define OMARCHY_TYPE_MENU_ITEM (sigmaos_menu_item_get_type ())
G_DECLARE_FINAL_TYPE (OmarchyMenuItem, sigmaos_menu_item, OMARCHY, MENU_ITEM, GtkWidget)

#define OMARCHY_TYPE_MENU (sigmaos_menu_get_type ())
G_DECLARE_DERIVABLE_TYPE (OmarchyMenu, sigmaos_menu, OMARCHY, MENU, GtkWidget)

struct _OmarchyMenuClass {
  GtkWidgetClass parent_class;
  gpointer padding[4];
};

GtkWidget *sigmaos_menu_new (void);
void sigmaos_menu_append (OmarchyMenu *self, GtkWidget *row);
void sigmaos_menu_remove (OmarchyMenu *self, GtkWidget *row);
OmarchyMenuItem *sigmaos_menu_append_item (OmarchyMenu *self, const char *text);
void sigmaos_menu_append_separator (OmarchyMenu *self);
void sigmaos_menu_append_section (OmarchyMenu *self, const char *text);
guint sigmaos_menu_get_n_rows (OmarchyMenu *self);
OmarchyMenuItem *sigmaos_menu_get_row (OmarchyMenu *self, guint index);
OmarchyMenuItem *sigmaos_menu_get_current_item (OmarchyMenu *self);
int sigmaos_menu_get_current_index (OmarchyMenu *self);
void sigmaos_menu_set_current_index (OmarchyMenu *self, int index);
gboolean sigmaos_menu_get_opened (OmarchyMenu *self);
gboolean sigmaos_menu_get_held (OmarchyMenu *self);
void sigmaos_menu_set_held (OmarchyMenu *self, gboolean held);
GtkWidget *sigmaos_menu_get_trigger (OmarchyMenu *self);
void sigmaos_menu_set_trigger (OmarchyMenu *self, GtkWidget *trigger);
int sigmaos_menu_get_gap (OmarchyMenu *self);
void sigmaos_menu_set_gap (OmarchyMenu *self, int gap);
int sigmaos_menu_get_minimum_width (OmarchyMenu *self);
void sigmaos_menu_set_minimum_width (OmarchyMenu *self, int width);
gboolean sigmaos_menu_get_has_icons (OmarchyMenu *self);
gboolean sigmaos_menu_get_has_marks (OmarchyMenu *self);
OmarchyMenu *sigmaos_menu_get_parent_menu (OmarchyMenu *self);
void sigmaos_menu_open (OmarchyMenu *self);
void sigmaos_menu_popup (OmarchyMenu *self, GtkWidget *parent, double x, double y);
void sigmaos_menu_close (OmarchyMenu *self);
gboolean sigmaos_menu_handle_key (OmarchyMenu *self, guint keyval, GdkModifierType state);

GtkWidget *sigmaos_menu_item_new (const char *text);
const char *sigmaos_menu_item_get_text (OmarchyMenuItem *self);
void sigmaos_menu_item_set_text (OmarchyMenuItem *self, const char *text);
const char *sigmaos_menu_item_get_icon (OmarchyMenuItem *self);
void sigmaos_menu_item_set_icon (OmarchyMenuItem *self, const char *glyph);
const char *sigmaos_menu_item_get_shortcut (OmarchyMenuItem *self);
void sigmaos_menu_item_set_shortcut (OmarchyMenuItem *self, const char *shortcut);
gboolean sigmaos_menu_item_get_checkable (OmarchyMenuItem *self);
void sigmaos_menu_item_set_checkable (OmarchyMenuItem *self, gboolean checkable);
gboolean sigmaos_menu_item_get_checked (OmarchyMenuItem *self);
void sigmaos_menu_item_set_checked (OmarchyMenuItem *self, gboolean checked);
gboolean sigmaos_menu_item_get_exclusive (OmarchyMenuItem *self);
void sigmaos_menu_item_set_exclusive (OmarchyMenuItem *self, gboolean exclusive);
gboolean sigmaos_menu_item_get_destructive (OmarchyMenuItem *self);
void sigmaos_menu_item_set_destructive (OmarchyMenuItem *self, gboolean destructive);
gboolean sigmaos_menu_item_get_cursor (OmarchyMenuItem *self);
void sigmaos_menu_item_set_cursor (OmarchyMenuItem *self, gboolean cursor);
gboolean sigmaos_menu_item_get_has_submenu (OmarchyMenuItem *self);
void sigmaos_menu_item_set_has_submenu (OmarchyMenuItem *self, gboolean has_submenu);
OmarchyMenu *sigmaos_menu_item_get_submenu (OmarchyMenuItem *self);
void sigmaos_menu_item_set_submenu (OmarchyMenuItem *self, OmarchyMenu *submenu);
OmarchyMenu *sigmaos_menu_item_get_menu (OmarchyMenuItem *self);
gboolean sigmaos_menu_item_get_highlighted (OmarchyMenuItem *self);
gboolean sigmaos_menu_item_get_hot (OmarchyMenuItem *self);
void sigmaos_menu_item_activate (OmarchyMenuItem *self);

#define OMARCHY_TYPE_MENU_SEPARATOR (sigmaos_menu_separator_get_type ())
G_DECLARE_FINAL_TYPE (OmarchyMenuSeparator, sigmaos_menu_separator, OMARCHY, MENU_SEPARATOR, GtkWidget)
GtkWidget *sigmaos_menu_separator_new (void);

#define OMARCHY_TYPE_MENU_SECTION (sigmaos_menu_section_get_type ())
G_DECLARE_FINAL_TYPE (OmarchyMenuSection, sigmaos_menu_section, OMARCHY, MENU_SECTION, GtkWidget)
GtkWidget *sigmaos_menu_section_new (const char *text);
const char *sigmaos_menu_section_get_text (OmarchyMenuSection *self);
void sigmaos_menu_section_set_text (OmarchyMenuSection *self, const char *text);

#define OMARCHY_TYPE_CONTEXT_MENU (omarchy_context_menu_get_type ())
G_DECLARE_FINAL_TYPE (OmarchyContextMenu, omarchy_context_menu, OMARCHY, CONTEXT_MENU, OmarchyMenu)
GtkWidget *omarchy_context_menu_new (void);
GtkWidget *omarchy_context_menu_get_target (OmarchyContextMenu *self);
void omarchy_context_menu_set_target (OmarchyContextMenu *self, GtkWidget *target);

G_END_DECLS
