/* sigmaos-data.h: Table, Tree, SplitView, Sidebar and Calendar (spec/components/data.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_TABLE (sigmaos_table_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTable, sigmaos_table, SIGMAOS, TABLE, GtkWidget)

GtkWidget *sigmaos_table_new (void);
void sigmaos_table_append_column (SigmaOSTable *self, const char *title, int width, gboolean align_right);
void sigmaos_table_remove_all_columns (SigmaOSTable *self);
int sigmaos_table_get_n_columns (SigmaOSTable *self);
void sigmaos_table_append_row (SigmaOSTable *self, const char *const *cells);
void sigmaos_table_remove_all_rows (SigmaOSTable *self);
int sigmaos_table_get_n_rows (SigmaOSTable *self);
const char *sigmaos_table_get_cell (SigmaOSTable *self, int row, int column);
int sigmaos_table_get_column_width (SigmaOSTable *self, int column);
int sigmaos_table_get_sort_column (SigmaOSTable *self);
void sigmaos_table_set_sort_column (SigmaOSTable *self, int column);
gboolean sigmaos_table_get_sort_ascending (SigmaOSTable *self);
void sigmaos_table_set_sort_ascending (SigmaOSTable *self, gboolean ascending);
int sigmaos_table_get_selected_row (SigmaOSTable *self);
void sigmaos_table_set_selected_row (SigmaOSTable *self, int row);
int sigmaos_table_get_cursor_row (SigmaOSTable *self);
void sigmaos_table_set_cursor_row (SigmaOSTable *self, int row);
gboolean sigmaos_table_get_has_cursor (SigmaOSTable *self);
void sigmaos_table_set_has_cursor (SigmaOSTable *self, gboolean has_cursor);
gboolean sigmaos_table_get_separators (SigmaOSTable *self);
void sigmaos_table_set_separators (SigmaOSTable *self, gboolean separators);

#define SIGMAOS_TYPE_TREE (sigmaos_tree_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTree, sigmaos_tree, SIGMAOS, TREE, GtkWidget)

GtkWidget *sigmaos_tree_new (void);
void sigmaos_tree_append (SigmaOSTree *self, const char *parent_id, const char *id, const char *label, const char *glyph);
void sigmaos_tree_remove_all (SigmaOSTree *self);
char **sigmaos_tree_get_expanded (SigmaOSTree *self);
void sigmaos_tree_set_expanded (SigmaOSTree *self, const char *const *ids);
gboolean sigmaos_tree_is_expanded (SigmaOSTree *self, const char *id);
void sigmaos_tree_set_node_expanded (SigmaOSTree *self, const char *id, gboolean expanded);
const char *sigmaos_tree_get_selected_id (SigmaOSTree *self);
void sigmaos_tree_set_selected_id (SigmaOSTree *self, const char *id);
const char *sigmaos_tree_get_cursor_id (SigmaOSTree *self);
void sigmaos_tree_set_cursor_id (SigmaOSTree *self, const char *id);
gboolean sigmaos_tree_get_has_cursor (SigmaOSTree *self);
void sigmaos_tree_set_has_cursor (SigmaOSTree *self, gboolean has_cursor);
int sigmaos_tree_get_n_visible_rows (SigmaOSTree *self);
const char *sigmaos_tree_get_visible_id (SigmaOSTree *self, int index);

#define SIGMAOS_TYPE_SPLIT_VIEW (sigmaos_split_view_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSplitView, sigmaos_split_view, SIGMAOS, SPLIT_VIEW, GtkWidget)

GtkWidget *sigmaos_split_view_new (void);
void sigmaos_split_view_append (SigmaOSSplitView *self, GtkWidget *child);
void sigmaos_split_view_append_sized (SigmaOSSplitView *self, GtkWidget *child, int size, int minimum, int maximum);
void sigmaos_split_view_remove (SigmaOSSplitView *self, GtkWidget *child);
int sigmaos_split_view_get_pane_size (SigmaOSSplitView *self, GtkWidget *child);
void sigmaos_split_view_set_pane_size (SigmaOSSplitView *self, GtkWidget *child, int size);
gboolean sigmaos_split_view_get_has_cursor (SigmaOSSplitView *self);
void sigmaos_split_view_set_has_cursor (SigmaOSSplitView *self, gboolean has_cursor);
int sigmaos_split_view_get_handle_thickness (SigmaOSSplitView *self);
GtkWidget *sigmaos_split_view_get_handle (SigmaOSSplitView *self, int index);

#define SIGMAOS_TYPE_SIDEBAR (sigmaos_sidebar_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSidebar, sigmaos_sidebar, SIGMAOS, SIDEBAR, GtkWidget)

GtkWidget *sigmaos_sidebar_new (void);
void sigmaos_sidebar_append_section (SigmaOSSidebar *self, const char *title);
void sigmaos_sidebar_append_item (SigmaOSSidebar *self, const char *id, const char *label, const char *glyph);
void sigmaos_sidebar_remove_all (SigmaOSSidebar *self);
const char *sigmaos_sidebar_get_selected_id (SigmaOSSidebar *self);
void sigmaos_sidebar_set_selected_id (SigmaOSSidebar *self, const char *id);
const char *sigmaos_sidebar_get_cursor_id (SigmaOSSidebar *self);
void sigmaos_sidebar_set_cursor_id (SigmaOSSidebar *self, const char *id);
gboolean sigmaos_sidebar_get_has_cursor (SigmaOSSidebar *self);
void sigmaos_sidebar_set_has_cursor (SigmaOSSidebar *self, gboolean has_cursor);
gboolean sigmaos_sidebar_get_collapsed (SigmaOSSidebar *self);
void sigmaos_sidebar_set_collapsed (SigmaOSSidebar *self, gboolean collapsed);
int sigmaos_sidebar_get_rail_width (SigmaOSSidebar *self);

#define SIGMAOS_TYPE_CALENDAR (sigmaos_calendar_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSCalendar, sigmaos_calendar, SIGMAOS, CALENDAR, GtkWidget)

GtkWidget *sigmaos_calendar_new (int year, int month);
int sigmaos_calendar_get_year (SigmaOSCalendar *self);
void sigmaos_calendar_set_year (SigmaOSCalendar *self, int year);
int sigmaos_calendar_get_month (SigmaOSCalendar *self);
void sigmaos_calendar_set_month (SigmaOSCalendar *self, int month);
void sigmaos_calendar_step_month (SigmaOSCalendar *self, int delta);
const char *sigmaos_calendar_get_today (SigmaOSCalendar *self);
void sigmaos_calendar_set_today (SigmaOSCalendar *self, const char *date);
const char *sigmaos_calendar_get_selected (SigmaOSCalendar *self);
void sigmaos_calendar_set_selected (SigmaOSCalendar *self, const char *date);
const char *sigmaos_calendar_get_cursor_date (SigmaOSCalendar *self);
void sigmaos_calendar_set_cursor_date (SigmaOSCalendar *self, const char *date);
gboolean sigmaos_calendar_get_has_cursor (SigmaOSCalendar *self);
void sigmaos_calendar_set_has_cursor (SigmaOSCalendar *self, gboolean has_cursor);
void sigmaos_calendar_set_month_names (SigmaOSCalendar *self, const char *const *names);
void sigmaos_calendar_set_weekday_names (SigmaOSCalendar *self, const char *const *names);
char *sigmaos_calendar_get_day_at (SigmaOSCalendar *self, int index);

G_END_DECLS
