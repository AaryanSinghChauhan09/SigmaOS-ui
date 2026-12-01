/* sigmaos-surface.h: Card, SectionHeader, Separator, MenuRow and Tooltip (spec/components.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_SECTION_HEADER (sigmaos_section_header_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSectionHeader, sigmaos_section_header, SIGMAOS, SECTION_HEADER, GtkWidget)
GtkWidget *sigmaos_section_header_new (const char *text);
const char *sigmaos_section_header_get_text (SigmaOSSectionHeader *self);
void sigmaos_section_header_set_text (SigmaOSSectionHeader *self, const char *text);

#define SIGMAOS_TYPE_SEPARATOR (sigmaos_separator_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSeparator, sigmaos_separator, SIGMAOS, SEPARATOR, GtkWidget)
GtkWidget *sigmaos_separator_new (void);
void sigmaos_separator_set_vertical (SigmaOSSeparator *self, gboolean vertical);

#define SIGMAOS_TYPE_CARD (sigmaos_card_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSCard, sigmaos_card, SIGMAOS, CARD, GtkWidget)
GtkWidget *sigmaos_card_new (const char *title);
const char *sigmaos_card_get_title (SigmaOSCard *self);
void sigmaos_card_set_title (SigmaOSCard *self, const char *title);
void sigmaos_card_append (SigmaOSCard *self, GtkWidget *child);
void sigmaos_card_remove (SigmaOSCard *self, GtkWidget *child);
void sigmaos_card_set_spacing (SigmaOSCard *self, int spacing);
void sigmaos_card_set_padding (SigmaOSCard *self, int padding);

#define SIGMAOS_TYPE_MENU_ROW (sigmaos_menu_row_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSMenuRow, sigmaos_menu_row, SIGMAOS, MENU_ROW, GtkWidget)
GtkWidget *sigmaos_menu_row_new (const char *text);
const char *sigmaos_menu_row_get_text (SigmaOSMenuRow *self);
void sigmaos_menu_row_set_text (SigmaOSMenuRow *self, const char *text);
gboolean sigmaos_menu_row_get_checked (SigmaOSMenuRow *self);
void sigmaos_menu_row_set_checked (SigmaOSMenuRow *self, gboolean checked);
gboolean sigmaos_menu_row_get_highlighted (SigmaOSMenuRow *self);
void sigmaos_menu_row_set_highlighted (SigmaOSMenuRow *self, gboolean highlighted);

#define SIGMAOS_TYPE_TOOLTIP (sigmaos_tooltip_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTooltip, sigmaos_tooltip, SIGMAOS, TOOLTIP, GtkWidget)
GtkWidget *sigmaos_tooltip_new (const char *text);
const char *sigmaos_tooltip_get_text (SigmaOSTooltip *self);
void sigmaos_tooltip_set_text (SigmaOSTooltip *self, const char *text);
const char *sigmaos_tooltip_get_shortcut (SigmaOSTooltip *self);
void sigmaos_tooltip_set_shortcut (SigmaOSTooltip *self, const char *shortcut);

#define SIGMAOS_TYPE_SURFACE (sigmaos_surface_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSurface, sigmaos_surface, SIGMAOS, SURFACE, GtkWidget)
GtkWidget *sigmaos_surface_new (const char *fill, const char *border);
void sigmaos_surface_set_fill (SigmaOSSurface *self, const char *fill);
void sigmaos_surface_set_border (SigmaOSSurface *self, const char *border);
void sigmaos_surface_set_border_width (SigmaOSSurface *self, int width);
void sigmaos_surface_set_small (SigmaOSSurface *self, gboolean small);
void sigmaos_surface_set_padding (SigmaOSSurface *self, int x, int y);
void sigmaos_surface_set_child (SigmaOSSurface *self, GtkWidget *child);
GtkWidget *sigmaos_surface_get_child (SigmaOSSurface *self);

G_END_DECLS
