/* sigmaos-editing.h: Timeline, Scrubber, TrimHandle, CropFrame, DragHandle, DropIndicator and
 * ColorPicker (spec/components/editing.md). */
#pragma once

#if !defined(SIGMAOS_GTK_INSIDE) && !defined(SIGMAOS_GTK_COMPILATION)
#error "Only <sigmaos-gtk.h> can be included directly."
#endif

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define SIGMAOS_TYPE_TIMELINE (sigmaos_timeline_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTimeline, sigmaos_timeline, SIGMAOS, TIMELINE, GtkWidget)
GtkWidget *sigmaos_timeline_new (double duration);
double sigmaos_timeline_get_duration (SigmaOSTimeline *self);
void sigmaos_timeline_set_duration (SigmaOSTimeline *self, double duration);
double sigmaos_timeline_get_position (SigmaOSTimeline *self);
void sigmaos_timeline_set_position (SigmaOSTimeline *self, double position);
int sigmaos_timeline_add_track (SigmaOSTimeline *self);
int sigmaos_timeline_append_clip (SigmaOSTimeline *self, int track, double start, double end, const char *label);
void sigmaos_timeline_set_clip_range (SigmaOSTimeline *self, int track, int clip, double start, double end);
gboolean sigmaos_timeline_get_clip (SigmaOSTimeline *self, int track, int clip, double *start, double *end,
                                    const char **label);
int sigmaos_timeline_get_n_tracks (SigmaOSTimeline *self);
int sigmaos_timeline_get_n_clips (SigmaOSTimeline *self, int track);
void sigmaos_timeline_remove_all (SigmaOSTimeline *self);
int sigmaos_timeline_get_selected_track (SigmaOSTimeline *self);
int sigmaos_timeline_get_selected_clip (SigmaOSTimeline *self);
void sigmaos_timeline_set_selected (SigmaOSTimeline *self, int track, int clip);
double sigmaos_timeline_get_zoom (SigmaOSTimeline *self);
double sigmaos_timeline_get_view_start (SigmaOSTimeline *self);
void sigmaos_timeline_set_view (SigmaOSTimeline *self, double zoom, double view_start);
double sigmaos_timeline_get_max_zoom (SigmaOSTimeline *self);
void sigmaos_timeline_set_max_zoom (SigmaOSTimeline *self, double max_zoom);
double sigmaos_timeline_get_tick_step (SigmaOSTimeline *self);
gboolean sigmaos_timeline_get_cursor (SigmaOSTimeline *self);
void sigmaos_timeline_set_cursor (SigmaOSTimeline *self, gboolean cursor);

#define SIGMAOS_TYPE_SCRUBBER (sigmaos_scrubber_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSScrubber, sigmaos_scrubber, SIGMAOS, SCRUBBER, GtkWidget)
GtkWidget *sigmaos_scrubber_new (double position, double duration);
double sigmaos_scrubber_get_position (SigmaOSScrubber *self);
void sigmaos_scrubber_set_position (SigmaOSScrubber *self, double position);
double sigmaos_scrubber_get_duration (SigmaOSScrubber *self);
void sigmaos_scrubber_set_duration (SigmaOSScrubber *self, double duration);
gboolean sigmaos_scrubber_get_cursor (SigmaOSScrubber *self);
void sigmaos_scrubber_set_cursor (SigmaOSScrubber *self, gboolean cursor);
gboolean sigmaos_scrubber_get_dragging (SigmaOSScrubber *self);
void sigmaos_scrubber_set_surface (SigmaOSScrubber *self, const char *surface);

#define SIGMAOS_TYPE_TRIM_HANDLE (sigmaos_trim_handle_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSTrimHandle, sigmaos_trim_handle, SIGMAOS, TRIM_HANDLE, GtkWidget)
GtkWidget *sigmaos_trim_handle_new (const char *edge);
GtkWidget *sigmaos_trim_handle_new_crop (const char *edge);
const char *sigmaos_trim_handle_get_edge (SigmaOSTrimHandle *self);
void sigmaos_trim_handle_set_edge (SigmaOSTrimHandle *self, const char *edge);
gboolean sigmaos_trim_handle_get_crop (SigmaOSTrimHandle *self);
void sigmaos_trim_handle_set_crop (SigmaOSTrimHandle *self, gboolean crop);
gboolean sigmaos_trim_handle_get_cursor (SigmaOSTrimHandle *self);
void sigmaos_trim_handle_set_cursor (SigmaOSTrimHandle *self, gboolean cursor);
gboolean sigmaos_trim_handle_get_dragging (SigmaOSTrimHandle *self);
void sigmaos_trim_handle_set_color (SigmaOSTrimHandle *self, const GdkRGBA *color);
void sigmaos_trim_handle_set_grip_color (SigmaOSTrimHandle *self, const GdkRGBA *color);

#define SIGMAOS_TYPE_CROP_FRAME (sigmaos_crop_frame_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSCropFrame, sigmaos_crop_frame, SIGMAOS, CROP_FRAME, GtkWidget)
GtkWidget *sigmaos_crop_frame_new (void);
const char *sigmaos_crop_frame_get_cursor_edge (SigmaOSCropFrame *self);
void sigmaos_crop_frame_set_cursor_edge (SigmaOSCropFrame *self, const char *edge);
SigmaOSTrimHandle *sigmaos_crop_frame_get_handle (SigmaOSCropFrame *self, const char *edge);

#define SIGMAOS_TYPE_DRAG_HANDLE (sigmaos_drag_handle_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSDragHandle, sigmaos_drag_handle, SIGMAOS, DRAG_HANDLE, GtkWidget)
GtkWidget *sigmaos_drag_handle_new (void);
gboolean sigmaos_drag_handle_get_cursor (SigmaOSDragHandle *self);
void sigmaos_drag_handle_set_cursor (SigmaOSDragHandle *self, gboolean cursor);
gboolean sigmaos_drag_handle_get_dragging (SigmaOSDragHandle *self);

#define SIGMAOS_TYPE_DROP_INDICATOR (sigmaos_drop_indicator_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSDropIndicator, sigmaos_drop_indicator, SIGMAOS, DROP_INDICATOR, GtkWidget)
GtkWidget *sigmaos_drop_indicator_new (void);
int sigmaos_drop_indicator_get_thickness (void);

#define SIGMAOS_TYPE_COLOR_PICKER (sigmaos_color_picker_get_type ())
G_DECLARE_FINAL_TYPE (SigmaOSColorPicker, sigmaos_color_picker, SIGMAOS, COLOR_PICKER, GtkWidget)
GtkWidget *sigmaos_color_picker_new (void);
double sigmaos_color_picker_get_hue (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_hue (SigmaOSColorPicker *self, double hue);
double sigmaos_color_picker_get_saturation (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_saturation (SigmaOSColorPicker *self, double saturation);
double sigmaos_color_picker_get_value (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_value (SigmaOSColorPicker *self, double value);
double sigmaos_color_picker_get_alpha (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_alpha (SigmaOSColorPicker *self, double alpha);
gboolean sigmaos_color_picker_get_show_alpha (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_show_alpha (SigmaOSColorPicker *self, gboolean show_alpha);
gboolean sigmaos_color_picker_get_cursor (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_cursor (SigmaOSColorPicker *self, gboolean cursor);
void sigmaos_color_picker_set_surface (SigmaOSColorPicker *self, const char *surface);
const char *const *sigmaos_color_picker_get_palette_names (SigmaOSColorPicker *self);
void sigmaos_color_picker_set_palette_names (SigmaOSColorPicker *self, const char *const *names);
void sigmaos_color_picker_get_color (SigmaOSColorPicker *self, GdkRGBA *color);
const char *sigmaos_color_picker_get_hex (SigmaOSColorPicker *self);
gboolean sigmaos_color_picker_set_color (SigmaOSColorPicker *self, const char *hex);
void sigmaos_color_picker_set_rgba (SigmaOSColorPicker *self, const GdkRGBA *color);
int sigmaos_color_picker_get_n_swatches (SigmaOSColorPicker *self);

G_END_DECLS
