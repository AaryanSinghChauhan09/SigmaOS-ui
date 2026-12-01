/* sigmaos-feedback.h: Meter, ProgressBar, Spinner, EmptyState, Banner and Toast
 * (spec/components/feedback.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

/* Meter is derivable so ProgressBar can be what Qt's is: a Meter with an info fill. */
#define SIGMAOS_TYPE_METER (sigmaos_meter_get_type ())
G_DECLARE_DERIVABLE_TYPE (SigmaOSMeter, sigmaos_meter, SIGMAOS, METER, GtkWidget)

struct _SigmaOSMeterClass {
  GtkWidgetClass parent_class;
  /*< private >*/
  gpointer padding[4];
};

GtkWidget *sigmaos_meter_new (double value);
double sigmaos_meter_get_value (SigmaOSMeter *self);
void sigmaos_meter_set_value (SigmaOSMeter *self, double value);
const char *sigmaos_meter_get_tone (SigmaOSMeter *self);
void sigmaos_meter_set_tone (SigmaOSMeter *self, const char *tone);
gboolean sigmaos_meter_get_alarming (SigmaOSMeter *self);
void sigmaos_meter_set_alarming (SigmaOSMeter *self, gboolean alarming);
void sigmaos_meter_add_marker (SigmaOSMeter *self, double fraction);
void sigmaos_meter_clear_markers (SigmaOSMeter *self);
guint sigmaos_meter_get_n_markers (SigmaOSMeter *self);
double sigmaos_meter_get_marker (SigmaOSMeter *self, guint index);
const char *sigmaos_meter_get_label (SigmaOSMeter *self);
void sigmaos_meter_set_label (SigmaOSMeter *self, const char *label);
const char *sigmaos_meter_get_value_text (SigmaOSMeter *self);
void sigmaos_meter_set_value_text (SigmaOSMeter *self, const char *value_text);
gboolean sigmaos_meter_get_indeterminate (SigmaOSMeter *self);
void sigmaos_meter_set_indeterminate (SigmaOSMeter *self, gboolean indeterminate);
double sigmaos_meter_get_thickness (SigmaOSMeter *self);
void sigmaos_meter_set_thickness (SigmaOSMeter *self, double thickness);

#define SIGMAOS_TYPE_PROGRESS_BAR (sigmaos_progress_bar_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSProgressBar, sigmaos_progress_bar, SIGMAOS, PROGRESS_BAR, SigmaOSMeter)

GtkWidget *sigmaos_progress_bar_new (double value);
GtkWidget *sigmaos_progress_bar_new_indeterminate (void);

#define SIGMAOS_TYPE_SPINNER (sigmaos_spinner_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSpinner, sigmaos_spinner, SIGMAOS, SPINNER, GtkWidget)

GtkWidget *sigmaos_spinner_new (void);
const char *sigmaos_spinner_get_glyph (SigmaOSSpinner *self);
void sigmaos_spinner_set_glyph (SigmaOSSpinner *self, const char *glyph);
const char *sigmaos_spinner_get_size (SigmaOSSpinner *self);
void sigmaos_spinner_set_size (SigmaOSSpinner *self, const char *token);
void sigmaos_spinner_set_pixel_size (SigmaOSSpinner *self, int px);
gboolean sigmaos_spinner_get_pulse (SigmaOSSpinner *self);
void sigmaos_spinner_set_pulse (SigmaOSSpinner *self, gboolean pulse);
gboolean sigmaos_spinner_get_running (SigmaOSSpinner *self);
void sigmaos_spinner_set_running (SigmaOSSpinner *self, gboolean running);
void sigmaos_spinner_set_color (SigmaOSSpinner *self, const GdkRGBA *color);

#define SIGMAOS_TYPE_EMPTY_STATE (sigmaos_empty_state_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSEmptyState, sigmaos_empty_state, SIGMAOS, EMPTY_STATE, GtkWidget)

GtkWidget *sigmaos_empty_state_new (const char *title);
const char *sigmaos_empty_state_get_title (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_title (SigmaOSEmptyState *self, const char *title);
const char *sigmaos_empty_state_get_glyph (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_glyph (SigmaOSEmptyState *self, const char *glyph);
const char *sigmaos_empty_state_get_hint (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_hint (SigmaOSEmptyState *self, const char *hint);
const char *sigmaos_empty_state_get_action_text (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_action_text (SigmaOSEmptyState *self, const char *text);
const char *sigmaos_empty_state_get_size (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_size (SigmaOSEmptyState *self, const char *size);
gboolean sigmaos_empty_state_get_cursor (SigmaOSEmptyState *self);
void sigmaos_empty_state_set_cursor (SigmaOSEmptyState *self, gboolean cursor);

#define SIGMAOS_TYPE_BANNER (sigmaos_banner_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSBanner, sigmaos_banner, SIGMAOS, BANNER, GtkWidget)

GtkWidget *sigmaos_banner_new (const char *text);
const char *sigmaos_banner_get_text (SigmaOSBanner *self);
void sigmaos_banner_set_text (SigmaOSBanner *self, const char *text);
const char *sigmaos_banner_get_tone (SigmaOSBanner *self);
void sigmaos_banner_set_tone (SigmaOSBanner *self, const char *tone);
const char *sigmaos_banner_get_glyph (SigmaOSBanner *self);
void sigmaos_banner_set_glyph (SigmaOSBanner *self, const char *glyph);
const char *sigmaos_banner_get_action_text (SigmaOSBanner *self);
void sigmaos_banner_set_action_text (SigmaOSBanner *self, const char *text);
gboolean sigmaos_banner_get_dismissible (SigmaOSBanner *self);
void sigmaos_banner_set_dismissible (SigmaOSBanner *self, gboolean dismissible);
gboolean sigmaos_banner_get_cursor (SigmaOSBanner *self);
void sigmaos_banner_set_cursor (SigmaOSBanner *self, gboolean cursor);

#define SIGMAOS_TYPE_TOAST (sigmaos_toast_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSToast, sigmaos_toast, SIGMAOS, TOAST, GtkWidget)

GtkWidget *sigmaos_toast_new (const char *title);
const char *sigmaos_toast_get_title (SigmaOSToast *self);
void sigmaos_toast_set_title (SigmaOSToast *self, const char *title);
const char *sigmaos_toast_get_text (SigmaOSToast *self);
void sigmaos_toast_set_text (SigmaOSToast *self, const char *text);
const char *sigmaos_toast_get_glyph (SigmaOSToast *self);
void sigmaos_toast_set_glyph (SigmaOSToast *self, const char *glyph);
const char *sigmaos_toast_get_action_text (SigmaOSToast *self);
void sigmaos_toast_set_action_text (SigmaOSToast *self, const char *text);
double sigmaos_toast_get_countdown (SigmaOSToast *self);
void sigmaos_toast_set_countdown (SigmaOSToast *self, double countdown);
gboolean sigmaos_toast_get_cursor (SigmaOSToast *self);
void sigmaos_toast_set_cursor (SigmaOSToast *self, gboolean cursor);

G_END_DECLS
