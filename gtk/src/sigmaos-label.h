/* sigmaos-label.h: text in the SigmaOS font at a token size and a palette role. */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_LABEL (sigmaos_label_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSLabel, sigmaos_label, SIGMAOS, LABEL, GtkWidget)

GtkWidget *sigmaos_label_new (const char *text);
const char *sigmaos_label_get_text (SigmaOSLabel *self);
void sigmaos_label_set_text (SigmaOSLabel *self, const char *text);
const char *sigmaos_label_get_size (SigmaOSLabel *self);
void sigmaos_label_set_size (SigmaOSLabel *self, const char *token);
void sigmaos_label_set_pixel_size (SigmaOSLabel *self, int px);
gboolean sigmaos_label_get_bold (SigmaOSLabel *self);
void sigmaos_label_set_bold (SigmaOSLabel *self, gboolean bold);
const char *sigmaos_label_get_role (SigmaOSLabel *self);
void sigmaos_label_set_role (SigmaOSLabel *self, const char *role);
void sigmaos_label_set_color (SigmaOSLabel *self, const GdkRGBA *color);
gboolean sigmaos_label_get_wrap (SigmaOSLabel *self);
void sigmaos_label_set_wrap (SigmaOSLabel *self, gboolean wrap);
void sigmaos_label_set_ellipsize (SigmaOSLabel *self, gboolean ellipsize);
void sigmaos_label_set_xalign (SigmaOSLabel *self, float xalign);
void sigmaos_label_set_top_padding (SigmaOSLabel *self, int px);

G_END_DECLS
