/* sigmaos-search.h: SearchList and SearchItem (spec/components/composed.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

#include "sigmaos-lists-cursor.h"

G_BEGIN_DECLS

#define SIGMAOS_TYPE_SEARCH_ITEM (sigmaos_search_item_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSearchItem, sigmaos_search_item, SIGMAOS, SEARCH_ITEM, GObject)

SigmaOSSearchItem *sigmaos_search_item_new (const char *title);
const char *sigmaos_search_item_get_title (SigmaOSSearchItem *self);
void sigmaos_search_item_set_title (SigmaOSSearchItem *self, const char *title);
const char *sigmaos_search_item_get_subtitle (SigmaOSSearchItem *self);
void sigmaos_search_item_set_subtitle (SigmaOSSearchItem *self, const char *subtitle);
const char *sigmaos_search_item_get_glyph (SigmaOSSearchItem *self);
void sigmaos_search_item_set_glyph (SigmaOSSearchItem *self, const char *glyph);
const char *sigmaos_search_item_get_value (SigmaOSSearchItem *self);
void sigmaos_search_item_set_value (SigmaOSSearchItem *self, const char *value);
const char *sigmaos_search_item_get_detail (SigmaOSSearchItem *self);
void sigmaos_search_item_set_detail (SigmaOSSearchItem *self, const char *detail);

#define SIGMAOS_TYPE_SEARCH_LIST (sigmaos_search_list_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSSearchList, sigmaos_search_list, SIGMAOS, SEARCH_LIST, GtkWidget)

GtkWidget *sigmaos_search_list_new (void);
gboolean sigmaos_search_list_matches (const char *text, const char *query);

const char *sigmaos_search_list_get_query (SigmaOSSearchList *self);
void sigmaos_search_list_set_query (SigmaOSSearchList *self, const char *query);
const char *sigmaos_search_list_get_placeholder_text (SigmaOSSearchList *self);
void sigmaos_search_list_set_placeholder_text (SigmaOSSearchList *self, const char *text);

void sigmaos_search_list_append (SigmaOSSearchList *self, const char *title, const char *subtitle, const char *glyph,
                                 const char *value, const char *detail);
void sigmaos_search_list_append_item (SigmaOSSearchList *self, SigmaOSSearchItem *item);
void sigmaos_search_list_remove_all (SigmaOSSearchList *self);
guint sigmaos_search_list_get_n_items (SigmaOSSearchList *self);
SigmaOSSearchItem *sigmaos_search_list_get_item (SigmaOSSearchList *self, guint index);

gboolean sigmaos_search_list_get_show_detail (SigmaOSSearchList *self);
void sigmaos_search_list_set_show_detail (SigmaOSSearchList *self, gboolean show_detail);
GtkWidget *sigmaos_search_list_get_detail (SigmaOSSearchList *self);
void sigmaos_search_list_set_detail (SigmaOSSearchList *self, GtkWidget *detail);
int sigmaos_search_list_get_detail_width (SigmaOSSearchList *self);
void sigmaos_search_list_set_detail_width (SigmaOSSearchList *self, int width);

const char *sigmaos_search_list_get_empty_glyph (SigmaOSSearchList *self);
void sigmaos_search_list_set_empty_glyph (SigmaOSSearchList *self, const char *glyph);
const char *sigmaos_search_list_get_empty_text (SigmaOSSearchList *self);
void sigmaos_search_list_set_empty_text (SigmaOSSearchList *self, const char *text);
const char *sigmaos_search_list_get_no_matches_text (SigmaOSSearchList *self);
void sigmaos_search_list_set_no_matches_text (SigmaOSSearchList *self, const char *text);

SigmaOSCursorModel *sigmaos_search_list_get_cursor (SigmaOSSearchList *self);
int sigmaos_search_list_get_cursor_index (SigmaOSSearchList *self);
SigmaOSSearchItem *sigmaos_search_list_get_current_item (SigmaOSSearchList *self);

G_END_DECLS
