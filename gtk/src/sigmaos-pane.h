/* sigmaos-pane.h: Heading, Pane (spec/components/surfaces.md) and SettingRow
 * (spec/components/forms.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_HEADING (sigmaos_heading_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSHeading, sigmaos_heading, SIGMAOS, HEADING, GtkWidget)
GtkWidget *sigmaos_heading_new (const char *text);
const char *sigmaos_heading_get_text (SigmaOSHeading *self);
void sigmaos_heading_set_text (SigmaOSHeading *self, const char *text);
const char *sigmaos_heading_get_subtitle (SigmaOSHeading *self);
void sigmaos_heading_set_subtitle (SigmaOSHeading *self, const char *subtitle);
const char *sigmaos_heading_get_level (SigmaOSHeading *self);
void sigmaos_heading_set_level (SigmaOSHeading *self, const char *level);
gboolean sigmaos_heading_get_centered (SigmaOSHeading *self);
void sigmaos_heading_set_centered (SigmaOSHeading *self, gboolean centered);
void sigmaos_heading_add_trailing (SigmaOSHeading *self, GtkWidget *child);

#define SIGMAOS_TYPE_PANE (sigmaos_pane_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSPane, sigmaos_pane, SIGMAOS, PANE, GtkWidget)
GtkWidget *sigmaos_pane_new (const char *title);
void sigmaos_pane_set_title (SigmaOSPane *self, const char *title);
void sigmaos_pane_set_subtitle (SigmaOSPane *self, const char *subtitle);
void sigmaos_pane_add_action (SigmaOSPane *self, GtkWidget *action);
void sigmaos_pane_append (SigmaOSPane *self, GtkWidget *child);
gboolean sigmaos_pane_get_bordered (SigmaOSPane *self);
void sigmaos_pane_set_bordered (SigmaOSPane *self, gboolean bordered);
const char *sigmaos_pane_get_divider (SigmaOSPane *self);
void sigmaos_pane_set_divider (SigmaOSPane *self, const char *side);

#define SIGMAOS_TYPE_SETTING_ROW (sigmaos_setting_row_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSettingRow, sigmaos_setting_row, SIGMAOS, SETTING_ROW, GtkWidget)
GtkWidget *sigmaos_setting_row_new (const char *label, const char *description, GtkWidget *control);
const char *sigmaos_setting_row_get_label (SigmaOSSettingRow *self);
void sigmaos_setting_row_set_label (SigmaOSSettingRow *self, const char *label);
const char *sigmaos_setting_row_get_description (SigmaOSSettingRow *self);
void sigmaos_setting_row_set_description (SigmaOSSettingRow *self, const char *description);
gboolean sigmaos_setting_row_get_cursor (SigmaOSSettingRow *self);
void sigmaos_setting_row_set_cursor (SigmaOSSettingRow *self, gboolean cursor);
void sigmaos_setting_row_add_control (SigmaOSSettingRow *self, GtkWidget *control);

G_END_DECLS
