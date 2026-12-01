/* sigmaos-forms.h: Checkbox, Radio, RadioGroup, PasswordField, TextArea, MultiSelect, ColorWell,
 * SwatchStrip and Dialog (spec/components/forms.md). SettingRow is in sigmaos-pane.h. */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

/* ---- Checkbox, Radio, RadioGroup ---- */

#define SIGMAOS_TYPE_CHECKBOX (sigmaos_checkbox_get_type ())
G_DECLARE_DERIVABLE_TYPE (SigmaOSCheckbox, sigmaos_checkbox, SIGMAOS, CHECKBOX, GtkWidget)

struct _SigmaOSCheckboxClass {
  GtkWidgetClass parent_class;
  /*< private >*/
  gpointer padding[4];
};

GtkWidget *sigmaos_checkbox_new (const char *label);
const char *sigmaos_checkbox_get_label (SigmaOSCheckbox *self);
void sigmaos_checkbox_set_label (SigmaOSCheckbox *self, const char *label);
const char *sigmaos_checkbox_get_description (SigmaOSCheckbox *self);
void sigmaos_checkbox_set_description (SigmaOSCheckbox *self, const char *description);
gboolean sigmaos_checkbox_get_checked (SigmaOSCheckbox *self);
void sigmaos_checkbox_set_checked (SigmaOSCheckbox *self, gboolean checked);
gboolean sigmaos_checkbox_get_exclusive (SigmaOSCheckbox *self);
void sigmaos_checkbox_set_exclusive (SigmaOSCheckbox *self, gboolean exclusive);
gboolean sigmaos_checkbox_get_cursor (SigmaOSCheckbox *self);
void sigmaos_checkbox_set_cursor (SigmaOSCheckbox *self, gboolean cursor);

#define SIGMAOS_TYPE_RADIO (sigmaos_radio_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSRadio, sigmaos_radio, SIGMAOS, RADIO, SigmaOSCheckbox)
GtkWidget *sigmaos_radio_new (const char *label);

#define SIGMAOS_TYPE_RADIO_GROUP (sigmaos_radio_group_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSRadioGroup, sigmaos_radio_group, SIGMAOS, RADIO_GROUP, GtkWidget)
GtkWidget *sigmaos_radio_group_new (void);
void sigmaos_radio_group_append (SigmaOSRadioGroup *self, const char *value, const char *label, const char *description);
void sigmaos_radio_group_remove_all (SigmaOSRadioGroup *self);
const char *sigmaos_radio_group_get_value (SigmaOSRadioGroup *self);
void sigmaos_radio_group_set_value (SigmaOSRadioGroup *self, const char *value);
int sigmaos_radio_group_get_cursor_index (SigmaOSRadioGroup *self);
void sigmaos_radio_group_set_cursor_index (SigmaOSRadioGroup *self, int index);

/* ---- PasswordField, TextArea ---- */

#define SIGMAOS_TYPE_PASSWORD_FIELD (sigmaos_password_field_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSPasswordField, sigmaos_password_field, SIGMAOS, PASSWORD_FIELD, GtkWidget)
GtkWidget *sigmaos_password_field_new (void);
const char *sigmaos_password_field_get_placeholder_text (SigmaOSPasswordField *self);
void sigmaos_password_field_set_placeholder_text (SigmaOSPasswordField *self, const char *text);
gboolean sigmaos_password_field_get_revealable (SigmaOSPasswordField *self);
void sigmaos_password_field_set_revealable (SigmaOSPasswordField *self, gboolean revealable);
gboolean sigmaos_password_field_get_revealed (SigmaOSPasswordField *self);
void sigmaos_password_field_set_revealed (SigmaOSPasswordField *self, gboolean revealed);
const char *sigmaos_password_field_get_error (SigmaOSPasswordField *self);
void sigmaos_password_field_set_error (SigmaOSPasswordField *self, const char *error);
gboolean sigmaos_password_field_get_cursor (SigmaOSPasswordField *self);
void sigmaos_password_field_set_cursor (SigmaOSPasswordField *self, gboolean cursor);
void sigmaos_password_field_shake (SigmaOSPasswordField *self);
GtkText *sigmaos_password_field_get_text_widget (SigmaOSPasswordField *self);

#define SIGMAOS_TYPE_TEXT_AREA (sigmaos_text_area_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTextArea, sigmaos_text_area, SIGMAOS, TEXT_AREA, GtkWidget)
GtkWidget *sigmaos_text_area_new (void);
char *sigmaos_text_area_get_text (SigmaOSTextArea *self);
void sigmaos_text_area_set_text (SigmaOSTextArea *self, const char *text);
const char *sigmaos_text_area_get_placeholder_text (SigmaOSTextArea *self);
void sigmaos_text_area_set_placeholder_text (SigmaOSTextArea *self, const char *text);
int sigmaos_text_area_get_min_rows (SigmaOSTextArea *self);
void sigmaos_text_area_set_min_rows (SigmaOSTextArea *self, int rows);
int sigmaos_text_area_get_max_rows (SigmaOSTextArea *self);
void sigmaos_text_area_set_max_rows (SigmaOSTextArea *self, int rows);
gboolean sigmaos_text_area_get_cursor (SigmaOSTextArea *self);
void sigmaos_text_area_set_cursor (SigmaOSTextArea *self, gboolean cursor);
GtkTextBuffer *sigmaos_text_area_get_buffer (SigmaOSTextArea *self);
GtkTextView *sigmaos_text_area_get_text_view (SigmaOSTextArea *self);

/* ---- MultiSelect ---- */

#define SIGMAOS_TYPE_MULTI_SELECT (sigmaos_multi_select_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSMultiSelect, sigmaos_multi_select, SIGMAOS, MULTI_SELECT, GtkWidget)
GtkWidget *sigmaos_multi_select_new (const char *label);
const char *sigmaos_multi_select_get_label (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_label (SigmaOSMultiSelect *self, const char *label);
void sigmaos_multi_select_append (SigmaOSMultiSelect *self, const char *value, const char *label, const char *description);
void sigmaos_multi_select_remove_all (SigmaOSMultiSelect *self);
char **sigmaos_multi_select_get_values (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_values (SigmaOSMultiSelect *self, const char *const *values);
gboolean sigmaos_multi_select_is_selected (SigmaOSMultiSelect *self, const char *value);
void sigmaos_multi_select_toggle_value (SigmaOSMultiSelect *self, const char *value);
const char *sigmaos_multi_select_get_placeholder_text (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_placeholder_text (SigmaOSMultiSelect *self, const char *text);
const char *sigmaos_multi_select_get_empty_text (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_empty_text (SigmaOSMultiSelect *self, const char *text);
const char *sigmaos_multi_select_get_no_selection_text (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_no_selection_text (SigmaOSMultiSelect *self, const char *text);
const char *sigmaos_multi_select_get_trigger_label (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_trigger_label (SigmaOSMultiSelect *self, const char *text);
gboolean sigmaos_multi_select_get_show_label (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_show_label (SigmaOSMultiSelect *self, gboolean show);
gboolean sigmaos_multi_select_get_cursor (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_cursor (SigmaOSMultiSelect *self, gboolean cursor);
gboolean sigmaos_multi_select_get_refreshable (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_refreshable (SigmaOSMultiSelect *self, gboolean refreshable);
gboolean sigmaos_multi_select_get_loading_options (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_loading_options (SigmaOSMultiSelect *self, gboolean loading);
const char *sigmaos_multi_select_get_options_error (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_options_error (SigmaOSMultiSelect *self, const char *error);
gboolean sigmaos_multi_select_get_inline_popup (SigmaOSMultiSelect *self);
void sigmaos_multi_select_set_inline_popup (SigmaOSMultiSelect *self, gboolean inline_popup);
gboolean sigmaos_multi_select_get_popup_open (SigmaOSMultiSelect *self);
void sigmaos_multi_select_open (SigmaOSMultiSelect *self);
void sigmaos_multi_select_close (SigmaOSMultiSelect *self);
void sigmaos_multi_select_toggle (SigmaOSMultiSelect *self);
int sigmaos_multi_select_get_current_index (SigmaOSMultiSelect *self);
GtkWidget *sigmaos_multi_select_get_search_field (SigmaOSMultiSelect *self);

/* ---- ColorWell, SwatchStrip ---- */

#define SIGMAOS_TYPE_COLOR_WELL (sigmaos_color_well_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSColorWell, sigmaos_color_well, SIGMAOS, COLOR_WELL, GtkWidget)
GtkWidget *sigmaos_color_well_new (const GdkRGBA *swatch);
GtkWidget *sigmaos_color_well_new_for_role (const char *role);
void sigmaos_color_well_get_swatch (SigmaOSColorWell *self, GdkRGBA *swatch);
void sigmaos_color_well_set_swatch (SigmaOSColorWell *self, const GdkRGBA *swatch);
const char *sigmaos_color_well_get_swatch_role (SigmaOSColorWell *self);
void sigmaos_color_well_set_swatch_role (SigmaOSColorWell *self, const char *role);
gboolean sigmaos_color_well_get_cursor (SigmaOSColorWell *self);
void sigmaos_color_well_set_cursor (SigmaOSColorWell *self, gboolean cursor);

#define SIGMAOS_TYPE_SWATCH_STRIP (sigmaos_swatch_strip_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSwatchStrip, sigmaos_swatch_strip, SIGMAOS, SWATCH_STRIP, GtkWidget)
GtkWidget *sigmaos_swatch_strip_new (void);
void sigmaos_swatch_strip_append (SigmaOSSwatchStrip *self, const GdkRGBA *color);
void sigmaos_swatch_strip_append_role (SigmaOSSwatchStrip *self, const char *role);
void sigmaos_swatch_strip_remove_all (SigmaOSSwatchStrip *self);
guint sigmaos_swatch_strip_get_n_colors (SigmaOSSwatchStrip *self);
void sigmaos_swatch_strip_get_color (SigmaOSSwatchStrip *self, guint index, GdkRGBA *color);
int sigmaos_swatch_strip_get_current_index (SigmaOSSwatchStrip *self);
void sigmaos_swatch_strip_set_current_index (SigmaOSSwatchStrip *self, int index);
int sigmaos_swatch_strip_get_cursor_index (SigmaOSSwatchStrip *self);
void sigmaos_swatch_strip_set_cursor_index (SigmaOSSwatchStrip *self, int index);

/* ---- Dialog ---- */

#define SIGMAOS_TYPE_DIALOG (sigmaos_dialog_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSDialog, sigmaos_dialog, SIGMAOS, DIALOG, GtkWidget)
GtkWidget *sigmaos_dialog_new (const char *title, const char *message);
gboolean sigmaos_dialog_get_opened (SigmaOSDialog *self);
void sigmaos_dialog_set_opened (SigmaOSDialog *self, gboolean opened);
const char *sigmaos_dialog_get_title (SigmaOSDialog *self);
void sigmaos_dialog_set_title (SigmaOSDialog *self, const char *title);
const char *sigmaos_dialog_get_message (SigmaOSDialog *self);
void sigmaos_dialog_set_message (SigmaOSDialog *self, const char *message);
const char *sigmaos_dialog_get_secondary_text (SigmaOSDialog *self);
void sigmaos_dialog_set_secondary_text (SigmaOSDialog *self, const char *text);
const char *sigmaos_dialog_get_primary_text (SigmaOSDialog *self);
void sigmaos_dialog_set_primary_text (SigmaOSDialog *self, const char *text);
gboolean sigmaos_dialog_get_destructive (SigmaOSDialog *self);
void sigmaos_dialog_set_destructive (SigmaOSDialog *self, gboolean destructive);
int sigmaos_dialog_get_selected_index (SigmaOSDialog *self);
void sigmaos_dialog_set_selected_index (SigmaOSDialog *self, int index);
void sigmaos_dialog_append (SigmaOSDialog *self, GtkWidget *child);
void sigmaos_dialog_remove (SigmaOSDialog *self, GtkWidget *child);
gboolean sigmaos_dialog_handle_key (SigmaOSDialog *self, guint keyval, GdkModifierType state);

G_END_DECLS
