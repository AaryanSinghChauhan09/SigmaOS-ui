/* sigmaos-button.h: Button, IconButton and ButtonGroup (spec/components.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_BUTTON (sigmaos_button_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSButton, sigmaos_button, SIGMAOS, BUTTON, GtkWidget)

GtkWidget *sigmaos_button_new (const char *label);
const char *sigmaos_button_get_label (SigmaOSButton *self);
void sigmaos_button_set_label (SigmaOSButton *self, const char *label);
const char *sigmaos_button_get_icon (SigmaOSButton *self);
void sigmaos_button_set_icon (SigmaOSButton *self, const char *glyph);
gboolean sigmaos_button_get_bordered (SigmaOSButton *self);
void sigmaos_button_set_bordered (SigmaOSButton *self, gboolean bordered);
gboolean sigmaos_button_get_selected (SigmaOSButton *self);
void sigmaos_button_set_selected (SigmaOSButton *self, gboolean selected);
gboolean sigmaos_button_get_active (SigmaOSButton *self);
void sigmaos_button_set_active (SigmaOSButton *self, gboolean active);
gboolean sigmaos_button_get_cursor (SigmaOSButton *self);
void sigmaos_button_set_cursor (SigmaOSButton *self, gboolean cursor);
gboolean sigmaos_button_get_destructive (SigmaOSButton *self);
void sigmaos_button_set_destructive (SigmaOSButton *self, gboolean destructive);
void sigmaos_button_set_foreground (SigmaOSButton *self, const GdkRGBA *color);
gboolean sigmaos_button_get_left_align (SigmaOSButton *self);
void sigmaos_button_set_left_align (SigmaOSButton *self, gboolean left_align);

#define SIGMAOS_TYPE_ICON_BUTTON (sigmaos_icon_button_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSIconButton, sigmaos_icon_button, SIGMAOS, ICON_BUTTON, GtkWidget)

GtkWidget *sigmaos_icon_button_new (const char *glyph);
const char *sigmaos_icon_button_get_icon (SigmaOSIconButton *self);
void sigmaos_icon_button_set_icon (SigmaOSIconButton *self, const char *glyph);
gboolean sigmaos_icon_button_get_bordered (SigmaOSIconButton *self);
void sigmaos_icon_button_set_bordered (SigmaOSIconButton *self, gboolean bordered);
gboolean sigmaos_icon_button_get_cursor (SigmaOSIconButton *self);
void sigmaos_icon_button_set_cursor (SigmaOSIconButton *self, gboolean cursor);
gboolean sigmaos_icon_button_get_destructive (SigmaOSIconButton *self);
void sigmaos_icon_button_set_destructive (SigmaOSIconButton *self, gboolean destructive);

#define SIGMAOS_TYPE_BUTTON_GROUP (sigmaos_button_group_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSButtonGroup, sigmaos_button_group, SIGMAOS, BUTTON_GROUP, GtkWidget)

GtkWidget *sigmaos_button_group_new (void);
void sigmaos_button_group_append (SigmaOSButtonGroup *self, const char *value, const char *label);
void sigmaos_button_group_append_icon (SigmaOSButtonGroup *self, const char *value, const char *label, const char *glyph);
void sigmaos_button_group_remove_all (SigmaOSButtonGroup *self);
const char *sigmaos_button_group_get_value (SigmaOSButtonGroup *self);
void sigmaos_button_group_set_value (SigmaOSButtonGroup *self, const char *value);
int sigmaos_button_group_get_cursor_index (SigmaOSButtonGroup *self);
void sigmaos_button_group_set_cursor_index (SigmaOSButtonGroup *self, int index);
int sigmaos_button_group_get_focused_index (SigmaOSButtonGroup *self);

G_END_DECLS
