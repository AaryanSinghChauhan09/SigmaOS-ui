/* sigmaos-navigation-menu.h: Menu, MenuItem, MenuSection, MenuSeparator and ContextMenu
 * (spec/components/navigation.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_MENU_ITEM (sigmaos_menu_item_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSMenuItem, sigmaos_menu_item, SIGMAOS, MENU_ITEM, GtkWidget)

#define SIGMAOS_TYPE_MENU (sigmaos_menu_get_type ())
G_DECLARE_DERIVABLE_TYPE (SigmaOSMenu, sigmaos_menu, SIGMAOS, MENU, GtkWidget)

struct _SigmaOSMenuClass {
  GtkWidgetClass parent_class;
  gpointer padding[4];
};

GtkWidget *sigmaos_menu_new (void);
void sigmaos_menu_append (SigmaOSMenu *self, GtkWidget *row);
void sigmaos_menu_remove (SigmaOSMenu *self, GtkWidget *row);
SigmaOSMenuItem *sigmaos_menu_append_item (SigmaOSMenu *self, const char *text);
void sigmaos_menu_append_separator (SigmaOSMenu *self);
void sigmaos_menu_append_section (SigmaOSMenu *self, const char *text);
guint sigmaos_menu_get_n_rows (SigmaOSMenu *self);
SigmaOSMenuItem *sigmaos_menu_get_row (SigmaOSMenu *self, guint index);
SigmaOSMenuItem *sigmaos_menu_get_current_item (SigmaOSMenu *self);
int sigmaos_menu_get_current_index (SigmaOSMenu *self);
void sigmaos_menu_set_current_index (SigmaOSMenu *self, int index);
gboolean sigmaos_menu_get_opened (SigmaOSMenu *self);
gboolean sigmaos_menu_get_held (SigmaOSMenu *self);
void sigmaos_menu_set_held (SigmaOSMenu *self, gboolean held);
GtkWidget *sigmaos_menu_get_trigger (SigmaOSMenu *self);
void sigmaos_menu_set_trigger (SigmaOSMenu *self, GtkWidget *trigger);
int sigmaos_menu_get_gap (SigmaOSMenu *self);
void sigmaos_menu_set_gap (SigmaOSMenu *self, int gap);
int sigmaos_menu_get_minimum_width (SigmaOSMenu *self);
void sigmaos_menu_set_minimum_width (SigmaOSMenu *self, int width);
gboolean sigmaos_menu_get_has_icons (SigmaOSMenu *self);
gboolean sigmaos_menu_get_has_marks (SigmaOSMenu *self);
SigmaOSMenu *sigmaos_menu_get_parent_menu (SigmaOSMenu *self);
void sigmaos_menu_open (SigmaOSMenu *self);
void sigmaos_menu_popup (SigmaOSMenu *self, GtkWidget *parent, double x, double y);
void sigmaos_menu_close (SigmaOSMenu *self);
gboolean sigmaos_menu_handle_key (SigmaOSMenu *self, guint keyval, GdkModifierType state);

GtkWidget *sigmaos_menu_item_new (const char *text);
const char *sigmaos_menu_item_get_text (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_text (SigmaOSMenuItem *self, const char *text);
const char *sigmaos_menu_item_get_icon (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_icon (SigmaOSMenuItem *self, const char *glyph);
const char *sigmaos_menu_item_get_shortcut (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_shortcut (SigmaOSMenuItem *self, const char *shortcut);
gboolean sigmaos_menu_item_get_checkable (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_checkable (SigmaOSMenuItem *self, gboolean checkable);
gboolean sigmaos_menu_item_get_checked (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_checked (SigmaOSMenuItem *self, gboolean checked);
gboolean sigmaos_menu_item_get_exclusive (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_exclusive (SigmaOSMenuItem *self, gboolean exclusive);
gboolean sigmaos_menu_item_get_destructive (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_destructive (SigmaOSMenuItem *self, gboolean destructive);
gboolean sigmaos_menu_item_get_cursor (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_cursor (SigmaOSMenuItem *self, gboolean cursor);
gboolean sigmaos_menu_item_get_has_submenu (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_has_submenu (SigmaOSMenuItem *self, gboolean has_submenu);
SigmaOSMenu *sigmaos_menu_item_get_submenu (SigmaOSMenuItem *self);
void sigmaos_menu_item_set_submenu (SigmaOSMenuItem *self, SigmaOSMenu *submenu);
SigmaOSMenu *sigmaos_menu_item_get_menu (SigmaOSMenuItem *self);
gboolean sigmaos_menu_item_get_highlighted (SigmaOSMenuItem *self);
gboolean sigmaos_menu_item_get_hot (SigmaOSMenuItem *self);
void sigmaos_menu_item_activate (SigmaOSMenuItem *self);

#define SIGMAOS_TYPE_MENU_SEPARATOR (sigmaos_menu_separator_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSMenuSeparator, sigmaos_menu_separator, SIGMAOS, MENU_SEPARATOR, GtkWidget)
GtkWidget *sigmaos_menu_separator_new (void);

#define SIGMAOS_TYPE_MENU_SECTION (sigmaos_menu_section_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSMenuSection, sigmaos_menu_section, SIGMAOS, MENU_SECTION, GtkWidget)
GtkWidget *sigmaos_menu_section_new (const char *text);
const char *sigmaos_menu_section_get_text (SigmaOSMenuSection *self);
void sigmaos_menu_section_set_text (SigmaOSMenuSection *self, const char *text);

#define SIGMAOS_TYPE_CONTEXT_MENU (sigmaos_context_menu_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSContextMenu, sigmaos_context_menu, SIGMAOS, CONTEXT_MENU, SigmaOSMenu)
GtkWidget *sigmaos_context_menu_new (void);
GtkWidget *sigmaos_context_menu_get_target (SigmaOSContextMenu *self);
void sigmaos_context_menu_set_target (SigmaOSContextMenu *self, GtkWidget *target);

G_END_DECLS
