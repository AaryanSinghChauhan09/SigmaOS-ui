/* sigmaos-confirm-dialog.h: ConfirmDialog (spec/components.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_CONFIRM_DIALOG (sigmaos_confirm_dialog_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSConfirmDialog, sigmaos_confirm_dialog, SIGMAOS, CONFIRM_DIALOG, GtkWidget)
GtkWidget *sigmaos_confirm_dialog_new (const char *message);
const char *sigmaos_confirm_dialog_get_message (SigmaOSConfirmDialog *self);
void sigmaos_confirm_dialog_set_message (SigmaOSConfirmDialog *self, const char *message);
void sigmaos_confirm_dialog_set_cancel_text (SigmaOSConfirmDialog *self, const char *text);
void sigmaos_confirm_dialog_set_confirm_text (SigmaOSConfirmDialog *self, const char *text);
int sigmaos_confirm_dialog_get_selected_index (SigmaOSConfirmDialog *self);
void sigmaos_confirm_dialog_set_selected_index (SigmaOSConfirmDialog *self, int index);

G_END_DECLS
