/* sigmaos-slider.h: Slider (spec/components.md; Qt ValueSlider / PanelSlider). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_SLIDER (sigmaos_slider_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSlider, sigmaos_slider, SIGMAOS, SLIDER, GtkWidget)
GtkWidget *sigmaos_slider_new (double value);
double sigmaos_slider_get_value (SigmaOSSlider *self);
void sigmaos_slider_set_value (SigmaOSSlider *self, double value);
void sigmaos_slider_set_range (SigmaOSSlider *self, double minimum, double maximum);
double sigmaos_slider_get_minimum (SigmaOSSlider *self);
double sigmaos_slider_get_maximum (SigmaOSSlider *self);
void sigmaos_slider_set_step (SigmaOSSlider *self, double step);
void sigmaos_slider_set_integer (SigmaOSSlider *self, gboolean integer);
int sigmaos_slider_get_tick_count (SigmaOSSlider *self);
void sigmaos_slider_set_tick_count (SigmaOSSlider *self, int ticks);
gboolean sigmaos_slider_get_dragging (SigmaOSSlider *self);
/* The surface it sits on: `popups` (default), `background`, `tooltip`, `menu`. */
void sigmaos_slider_set_surface (SigmaOSSlider *self, const char *surface);

G_END_DECLS
