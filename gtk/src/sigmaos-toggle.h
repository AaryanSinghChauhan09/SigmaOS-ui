/* sigmaos-toggle.h: ToggleSwitch and Toggle (spec/components.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_TOGGLE_SWITCH (sigmaos_toggle_switch_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSToggleSwitch, sigmaos_toggle_switch, SIGMAOS, TOGGLE_SWITCH, GtkWidget)
GtkWidget *sigmaos_toggle_switch_new (void);
gboolean sigmaos_toggle_switch_get_checked (SigmaOSToggleSwitch *self);
void sigmaos_toggle_switch_set_checked (SigmaOSToggleSwitch *self, gboolean checked);
gboolean sigmaos_toggle_switch_get_cursor (SigmaOSToggleSwitch *self);
void sigmaos_toggle_switch_set_cursor (SigmaOSToggleSwitch *self, gboolean cursor);
gboolean sigmaos_toggle_switch_get_interactive (SigmaOSToggleSwitch *self);
void sigmaos_toggle_switch_set_interactive (SigmaOSToggleSwitch *self, gboolean interactive);
gboolean sigmaos_toggle_switch_get_busy (SigmaOSToggleSwitch *self);
void sigmaos_toggle_switch_set_busy (SigmaOSToggleSwitch *self, gboolean busy);

#define SIGMAOS_TYPE_TOGGLE (sigmaos_toggle_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSToggle, sigmaos_toggle, SIGMAOS, TOGGLE, GtkWidget)
GtkWidget *sigmaos_toggle_new (const char *label, const char *description);
const char *sigmaos_toggle_get_label (SigmaOSToggle *self);
void sigmaos_toggle_set_label (SigmaOSToggle *self, const char *label);
const char *sigmaos_toggle_get_description (SigmaOSToggle *self);
void sigmaos_toggle_set_description (SigmaOSToggle *self, const char *description);
gboolean sigmaos_toggle_get_checked (SigmaOSToggle *self);
void sigmaos_toggle_set_checked (SigmaOSToggle *self, gboolean checked);
gboolean sigmaos_toggle_get_cursor (SigmaOSToggle *self);
void sigmaos_toggle_set_cursor (SigmaOSToggle *self, gboolean cursor);

G_END_DECLS
