/* sigmaos-lists-tiles.h: Badge, StatusDot, Avatar and TileGrid (spec/components/lists.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

#include "sigmaos-lists-cursor.h"

G_BEGIN_DECLS

#define SIGMAOS_TYPE_BADGE (sigmaos_badge_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSBadge, sigmaos_badge, SIGMAOS, BADGE, GtkWidget)

GtkWidget *sigmaos_badge_new (const char *text);
const char *sigmaos_badge_get_text (SigmaOSBadge *self);
void sigmaos_badge_set_text (SigmaOSBadge *self, const char *text);
const char *sigmaos_badge_get_tone (SigmaOSBadge *self);
void sigmaos_badge_set_tone (SigmaOSBadge *self, const char *tone);
gboolean sigmaos_badge_get_filled (SigmaOSBadge *self);
void sigmaos_badge_set_filled (SigmaOSBadge *self, gboolean filled);

#define SIGMAOS_TYPE_STATUS_DOT (sigmaos_status_dot_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSStatusDot, sigmaos_status_dot, SIGMAOS, STATUS_DOT, GtkWidget)

GtkWidget *sigmaos_status_dot_new (const char *tone);
const char *sigmaos_status_dot_get_tone (SigmaOSStatusDot *self);
void sigmaos_status_dot_set_tone (SigmaOSStatusDot *self, const char *tone);
int sigmaos_status_dot_get_size (SigmaOSStatusDot *self);
void sigmaos_status_dot_set_size (SigmaOSStatusDot *self, int size);
int sigmaos_status_dot_get_ring (SigmaOSStatusDot *self);
void sigmaos_status_dot_set_ring (SigmaOSStatusDot *self, int ring);
const char *sigmaos_status_dot_get_ground (SigmaOSStatusDot *self);
void sigmaos_status_dot_set_ground (SigmaOSStatusDot *self, const char *ground);
void sigmaos_status_dot_set_ground_color (SigmaOSStatusDot *self, const GdkRGBA *color);

#define SIGMAOS_TYPE_AVATAR (sigmaos_avatar_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSAvatar, sigmaos_avatar, SIGMAOS, AVATAR, GtkWidget)

GtkWidget *sigmaos_avatar_new (const char *name);
const char *sigmaos_avatar_get_name (SigmaOSAvatar *self);
void sigmaos_avatar_set_name (SigmaOSAvatar *self, const char *name);
const char *sigmaos_avatar_get_source (SigmaOSAvatar *self);
void sigmaos_avatar_set_source (SigmaOSAvatar *self, const char *source);
const char *sigmaos_avatar_get_icon_name (SigmaOSAvatar *self);
void sigmaos_avatar_set_icon_name (SigmaOSAvatar *self, const char *icon_name);
const char *sigmaos_avatar_get_glyph (SigmaOSAvatar *self);
void sigmaos_avatar_set_glyph (SigmaOSAvatar *self, const char *glyph);
const char *sigmaos_avatar_get_size (SigmaOSAvatar *self);
void sigmaos_avatar_set_size (SigmaOSAvatar *self, const char *size);
int sigmaos_avatar_get_pixel_size (SigmaOSAvatar *self);
void sigmaos_avatar_set_pixel_size (SigmaOSAvatar *self, int pixel_size);
gboolean sigmaos_avatar_get_round (SigmaOSAvatar *self);
void sigmaos_avatar_set_round (SigmaOSAvatar *self, gboolean round);
const char *sigmaos_avatar_get_status (SigmaOSAvatar *self);
void sigmaos_avatar_set_status (SigmaOSAvatar *self, const char *status);
const char *sigmaos_avatar_get_ground (SigmaOSAvatar *self);
void sigmaos_avatar_set_ground (SigmaOSAvatar *self, const char *ground);
gboolean sigmaos_avatar_get_pictured (SigmaOSAvatar *self);
gboolean sigmaos_avatar_get_iconed (SigmaOSAvatar *self);
char *sigmaos_avatar_initial (const char *name);

#define SIGMAOS_TYPE_TILE_GRID (sigmaos_tile_grid_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTileGrid, sigmaos_tile_grid, SIGMAOS, TILE_GRID, GtkWidget)

GtkWidget *sigmaos_tile_grid_new (void);
void sigmaos_tile_grid_append (SigmaOSTileGrid *self, const char *label, const char *glyph);
void sigmaos_tile_grid_append_avatar (SigmaOSTileGrid *self, const char *label, const char *name, const char *source,
                                      const char *glyph);
void sigmaos_tile_grid_remove_all (SigmaOSTileGrid *self);
guint sigmaos_tile_grid_get_n_tiles (SigmaOSTileGrid *self);
int sigmaos_tile_grid_get_columns (SigmaOSTileGrid *self);
void sigmaos_tile_grid_set_columns (SigmaOSTileGrid *self, int columns);
int sigmaos_tile_grid_get_cell_width (SigmaOSTileGrid *self);
void sigmaos_tile_grid_set_cell_width (SigmaOSTileGrid *self, int cell_width);
int sigmaos_tile_grid_get_cursor_index (SigmaOSTileGrid *self);
void sigmaos_tile_grid_set_cursor_index (SigmaOSTileGrid *self, int index);
int sigmaos_tile_grid_get_current_index (SigmaOSTileGrid *self);
void sigmaos_tile_grid_set_current_index (SigmaOSTileGrid *self, int index);
SigmaOSCursorModel *sigmaos_tile_grid_get_cursor_model (SigmaOSTileGrid *self);

G_END_DECLS
