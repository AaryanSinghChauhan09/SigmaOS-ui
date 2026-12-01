/* sigmaos-field.h: TextField, NumberField and Dropdown (spec/components.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_TEXT_FIELD (sigmaos_text_field_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTextField, sigmaos_text_field, SIGMAOS, TEXT_FIELD, GtkWidget)
GtkWidget *sigmaos_text_field_new (void);
const char *sigmaos_text_field_get_placeholder_text (SigmaOSTextField *self);
void sigmaos_text_field_set_placeholder_text (SigmaOSTextField *self, const char *text);
gboolean sigmaos_text_field_get_cursor (SigmaOSTextField *self);
void sigmaos_text_field_set_cursor (SigmaOSTextField *self, gboolean cursor);
gboolean sigmaos_text_field_get_password (SigmaOSTextField *self);
void sigmaos_text_field_set_password (SigmaOSTextField *self, gboolean password);
GtkText *sigmaos_text_field_get_text_widget (SigmaOSTextField *self);

#define SIGMAOS_TYPE_NUMBER_FIELD (sigmaos_number_field_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSNumberField, sigmaos_number_field, SIGMAOS, NUMBER_FIELD, GtkWidget)
GtkWidget *sigmaos_number_field_new (const char *label, int from, int to);
const char *sigmaos_number_field_get_label (SigmaOSNumberField *self);
void sigmaos_number_field_set_label (SigmaOSNumberField *self, const char *label);
int sigmaos_number_field_get_value (SigmaOSNumberField *self);
void sigmaos_number_field_set_value (SigmaOSNumberField *self, int value);
void sigmaos_number_field_set_range (SigmaOSNumberField *self, int from, int to);
void sigmaos_number_field_set_step (SigmaOSNumberField *self, int step);
gboolean sigmaos_number_field_get_cursor (SigmaOSNumberField *self);
void sigmaos_number_field_set_cursor (SigmaOSNumberField *self, gboolean cursor);

#define SIGMAOS_TYPE_DROPDOWN (sigmaos_dropdown_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSDropdown, sigmaos_dropdown, SIGMAOS, DROPDOWN, GtkWidget)
GtkWidget *sigmaos_dropdown_new (const char *label);
const char *sigmaos_dropdown_get_label (SigmaOSDropdown *self);
void sigmaos_dropdown_set_label (SigmaOSDropdown *self, const char *label);
void sigmaos_dropdown_append (SigmaOSDropdown *self, const char *value, const char *label);
void sigmaos_dropdown_remove_all (SigmaOSDropdown *self);
const char *sigmaos_dropdown_get_value (SigmaOSDropdown *self);
void sigmaos_dropdown_set_value (SigmaOSDropdown *self, const char *value);
gboolean sigmaos_dropdown_get_cursor (SigmaOSDropdown *self);
void sigmaos_dropdown_set_cursor (SigmaOSDropdown *self, gboolean cursor);
gboolean sigmaos_dropdown_get_popup_open (SigmaOSDropdown *self);
void sigmaos_dropdown_open (SigmaOSDropdown *self);
void sigmaos_dropdown_close (SigmaOSDropdown *self);
int sigmaos_dropdown_get_current_index (SigmaOSDropdown *self);

G_END_DECLS
