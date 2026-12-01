/* sigmaos-lists-cursor.h: CursorModel, the keyboard cursor across a panel's sections
 * (spec/components/lists.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_CURSOR_MODEL (sigmaos_cursor_model_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSCursorModel, sigmaos_cursor_model, SIGMAOS, CURSOR_MODEL, GObject)

SigmaOSCursorModel *sigmaos_cursor_model_new (void);
SigmaOSCursorModel *sigmaos_cursor_model_new_list (int count);

void sigmaos_cursor_model_add_section (SigmaOSCursorModel *self, const char *name, int count);
void sigmaos_cursor_model_clear_sections (SigmaOSCursorModel *self);
void sigmaos_cursor_model_set_count (SigmaOSCursorModel *self, const char *section, int count);
int sigmaos_cursor_model_get_count (SigmaOSCursorModel *self, const char *section);
guint sigmaos_cursor_model_get_n_sections (SigmaOSCursorModel *self);

const char *sigmaos_cursor_model_get_focus_section (SigmaOSCursorModel *self);
int sigmaos_cursor_model_get_selected_index (SigmaOSCursorModel *self);
gboolean sigmaos_cursor_model_get_cursor_active (SigmaOSCursorModel *self);
int sigmaos_cursor_model_get_columns (SigmaOSCursorModel *self);
void sigmaos_cursor_model_set_columns (SigmaOSCursorModel *self, int columns);
int sigmaos_cursor_model_get_page_size (SigmaOSCursorModel *self);
void sigmaos_cursor_model_set_page_size (SigmaOSCursorModel *self, int page_size);
GtkWidget *sigmaos_cursor_model_get_reference_item (SigmaOSCursorModel *self);
void sigmaos_cursor_model_set_reference_item (SigmaOSCursorModel *self, GtkWidget *item);

gboolean sigmaos_cursor_model_is_at (SigmaOSCursorModel *self, const char *section, int index);
void sigmaos_cursor_model_set (SigmaOSCursorModel *self, const char *section, int index);
void sigmaos_cursor_model_reset (SigmaOSCursorModel *self);
void sigmaos_cursor_model_move (SigmaOSCursorModel *self, int dx, int dy);
void sigmaos_cursor_model_move_section (SigmaOSCursorModel *self, int delta);
void sigmaos_cursor_model_page (SigmaOSCursorModel *self, int delta);
void sigmaos_cursor_model_home (SigmaOSCursorModel *self);
void sigmaos_cursor_model_end (SigmaOSCursorModel *self);

gboolean sigmaos_cursor_model_handle_key (SigmaOSCursorModel *self, guint keyval, GdkModifierType state);
char *sigmaos_cursor_model_printable (guint keyval, GdkModifierType state);
gboolean sigmaos_cursor_model_pointer_moved (SigmaOSCursorModel *self, GtkWidget *item, double x, double y,
                                             const char *section, int index);
void sigmaos_cursor_model_allow_initial_sample (SigmaOSCursorModel *self);

void sigmaos_cursor_model_attach (SigmaOSCursorModel *self, GtkWidget *widget);
void sigmaos_cursor_model_bind (SigmaOSCursorModel *self, GtkWidget *row, const char *section, int index);

G_END_DECLS
