/* Feedback: Meter, ProgressBar, Spinner, EmptyState, Banner and Toast (spec/components/feedback.md):
 * geometry and state for the drawn ones, clicks and keys for the actions and dismiss. */
#include <sigmaos-gtk.h>

#include "drive.h"

static int actions, dismissals;

static void
on_action (GtkWidget *w, gpointer data)
{
  actions++;
}

static void
on_dismissed (GtkWidget *w, gpointer data)
{
  dismissals++;
}

static int
natural_height (GtkWidget *w, int for_width)
{
  int nat;
  gtk_widget_measure (w, GTK_ORIENTATION_VERTICAL, for_width, NULL, &nat, NULL, NULL);
  return nat;
}

/* ---- Meter / ProgressBar / Spinner ------------------------------------------------------ */

TEST (test_meter_geometry, "/feedback/meter")
{
  SigmaOSTheme *theme = sigmaos_theme_get_default ();
  int thick = sigmaos_theme_get_spacing (theme, "meterThickness");
  GtkWidget *m = sigmaos_meter_new (1.5);
  g_object_ref_sink (m);
  g_assert_cmpstr (sigmaos_meter_get_tone (SIGMAOS_METER (m)), ==, "neutral");
  /* Bare: the track's thickness tall, space(200) wide. */
  g_assert_cmpint (natural_height (m, -1), ==, thick);
  int nat;
  gtk_widget_measure (m, GTK_ORIENTATION_HORIZONTAL, -1, NULL, &nat, NULL, NULL);
  g_assert_cmpint (nat, ==, sigmaos_theme_space (theme, 200));
  /* Markers: as tall as a tick, round(thickness × 2.5). */
  sigmaos_meter_add_marker (SIGMAOS_METER (m), 0.5);
  sigmaos_meter_add_marker (SIGMAOS_METER (m), 0.8);
  g_assert_cmpuint (sigmaos_meter_get_n_markers (SIGMAOS_METER (m)), ==, 2);
  g_assert_cmpfloat (sigmaos_meter_get_marker (SIGMAOS_METER (m), 1), ==, 0.8);
  int tick = (int) (thick * 2.5 + 0.5);
  g_assert_cmpint (natural_height (m, -1), ==, MAX (thick, tick));
  sigmaos_meter_clear_markers (SIGMAOS_METER (m));
  /* A header adds a body line and md. */
  sigmaos_meter_set_label (SIGMAOS_METER (m), "Battery");
  g_assert_cmpint (natural_height (m, -1), >, thick + sigmaos_theme_get_spacing (theme, "md"));
  g_object_unref (m);
}

static int notified;

static void
on_notify (GObject *o, GParamSpec *p, gpointer data)
{
  notified++;
}

TEST (test_meter_value_and_tone, "/feedback/meter-value")
{
  GtkWidget *m = sigmaos_meter_new (0.2);
  GtkWidget *window = drive_window (m, 300, 60);
  notified = 0;
  g_signal_connect (m, "notify::value", G_CALLBACK (on_notify), NULL);
  sigmaos_meter_set_value (SIGMAOS_METER (m), 0.65);
  sigmaos_meter_set_value (SIGMAOS_METER (m), 0.65);
  g_assert_cmpint (notified, ==, 1);
  g_assert_cmpfloat (sigmaos_meter_get_value (SIGMAOS_METER (m)), ==, 0.65);
  sigmaos_meter_set_tone (SIGMAOS_METER (m), NULL);
  g_assert_cmpstr (sigmaos_meter_get_tone (SIGMAOS_METER (m)), ==, "neutral");
  sigmaos_meter_set_alarming (SIGMAOS_METER (m), TRUE);
  g_assert_true (sigmaos_meter_get_alarming (SIGMAOS_METER (m)));
  /* Not interactive. */
  g_assert_false (gtk_widget_get_focusable (m));
  g_assert_false (drive_key (window, m, GDK_KEY_Right, 0));
  g_assert_cmpfloat (sigmaos_meter_get_value (SIGMAOS_METER (m)), ==, 0.65);
  drive_close (window);
}

TEST (test_progress_bar_is_an_info_meter, "/feedback/progress-bar")
{
  GtkWidget *p = sigmaos_progress_bar_new (0.4);
  g_object_ref_sink (p);
  g_assert_true (SIGMAOS_IS_METER (p));
  g_assert_cmpstr (sigmaos_meter_get_tone (SIGMAOS_METER (p)), ==, "info");
  g_assert_false (sigmaos_meter_get_indeterminate (SIGMAOS_METER (p)));
  g_object_unref (p);

  GtkWidget *busy = sigmaos_progress_bar_new_indeterminate ();
  GtkWidget *window = drive_window (busy, 340, 40);
  g_assert_true (sigmaos_meter_get_indeterminate (SIGMAOS_METER (busy)));
  drive_wait (50); /* the sweep runs (or holds still under reduced motion) without trouble */
  sigmaos_meter_set_indeterminate (SIGMAOS_METER (busy), FALSE);
  drive_wait (20);
  drive_close (window);
}

TEST (test_spinner_box_is_square, "/feedback/spinner")
{
  GtkWidget *s = sigmaos_spinner_new ();
  gtk_widget_set_halign (s, GTK_ALIGN_START);
  gtk_widget_set_valign (s, GTK_ALIGN_START);
  GtkWidget *window = drive_window (s, 100, 100);
  g_assert_cmpstr (sigmaos_spinner_get_glyph (SIGMAOS_SPINNER (s)), ==, "\U000F0996");
  g_assert_cmpstr (sigmaos_spinner_get_size (SIGMAOS_SPINNER (s)), ==, "icon");
  int w = gtk_widget_get_width (s), h = gtk_widget_get_height (s);
  g_assert_cmpint (w, ==, h);
  g_assert_cmpint (h, >=, sigmaos_theme_get_font_size (sigmaos_theme_get_default (), "icon"));
  sigmaos_spinner_set_size (SIGMAOS_SPINNER (s), "iconLarge");
  drive_wait (20);
  g_assert_cmpint (gtk_widget_get_width (s), ==, gtk_widget_get_height (s));
  g_assert_cmpint (gtk_widget_get_height (s), >, h);
  sigmaos_spinner_set_pulse (SIGMAOS_SPINNER (s), TRUE);
  sigmaos_spinner_set_running (SIGMAOS_SPINNER (s), FALSE);
  g_assert_false (sigmaos_spinner_get_running (SIGMAOS_SPINNER (s)));
  drive_wait (20);
  drive_close (window);
}

/* ---- EmptyState ------------------------------------------------------------------------- */

TEST (test_empty_state_action, "/feedback/empty-state")
{
  GtkWidget *e = sigmaos_empty_state_new ("No networks found");
  sigmaos_empty_state_set_glyph (SIGMAOS_EMPTY_STATE (e), "\U000F05AA");
  sigmaos_empty_state_set_hint (SIGMAOS_EMPTY_STATE (e), "Turn on Wi-Fi to scan");
  GtkWidget *window = drive_window (e, 350, 150);
  GtkWidget *action = drive_find (e, SIGMAOS_TYPE_BUTTON, 0);
  g_assert_nonnull (action);
  /* No action text, no button. */
  g_assert_false (gtk_widget_get_visible (action));
  sigmaos_empty_state_set_action_text (SIGMAOS_EMPTY_STATE (e), "Scan");
  drive_wait (20);
  g_assert_true (gtk_widget_get_visible (action));
  g_assert_true (gtk_widget_get_focusable (action));
  g_assert_true (sigmaos_button_get_bordered (SIGMAOS_BUTTON (action)));

  actions = 0;
  g_signal_connect (e, "action-clicked", G_CALLBACK (on_action), NULL);
  drive_click (action, -1, -1);
  g_assert_cmpint (actions, ==, 1);
  gtk_widget_grab_focus (action);
  g_assert_true (drive_key (window, NULL, GDK_KEY_Return, 0));
  g_assert_true (drive_key (window, NULL, GDK_KEY_space, 0));
  g_assert_cmpint (actions, ==, 3);

  /* cursor forces the action's hover look. */
  sigmaos_empty_state_set_cursor (SIGMAOS_EMPTY_STATE (e), TRUE);
  g_assert_true (sigmaos_button_get_cursor (SIGMAOS_BUTTON (action)));
  /* Overlay is taller (bigger glyph and title, lg gaps). */
  int panel = natural_height (e, 350);
  sigmaos_empty_state_set_size (SIGMAOS_EMPTY_STATE (e), "overlay");
  g_assert_cmpint (natural_height (e, 350), >, panel);
  drive_close (window);
}

/* ---- Banner ----------------------------------------------------------------------------- */

TEST (test_banner_action_and_dismiss, "/feedback/banner")
{
  GtkWidget *b = sigmaos_banner_new ("SigmaOS 3.2 is available");
  sigmaos_banner_set_action_text (SIGMAOS_BANNER (b), "Update");
  sigmaos_banner_set_dismissible (SIGMAOS_BANNER (b), TRUE);
  gtk_widget_set_valign (b, GTK_ALIGN_START);
  GtkWidget *window = drive_window (b, 600, 80);
  g_assert_cmpstr (sigmaos_banner_get_tone (SIGMAOS_BANNER (b)), ==, "info");
  GtkWidget *action = drive_find (b, SIGMAOS_TYPE_BUTTON, 0);
  GtkWidget *dismiss = drive_find (b, SIGMAOS_TYPE_ICON_BUTTON, 0);
  g_assert_nonnull (action);
  g_assert_nonnull (dismiss);
  g_assert_true (gtk_widget_get_visible (action) && gtk_widget_get_visible (dismiss));
  g_assert_true (gtk_widget_get_focusable (action) && gtk_widget_get_focusable (dismiss));
  g_assert_cmpstr (sigmaos_icon_button_get_icon (SIGMAOS_ICON_BUTTON (dismiss)), ==, "\U000F0156");

  actions = dismissals = 0;
  g_signal_connect (b, "action-clicked", G_CALLBACK (on_action), NULL);
  g_signal_connect (b, "dismissed", G_CALLBACK (on_dismissed), NULL);

  drive_click (action, -1, -1);
  g_assert_cmpint (actions, ==, 1);
  g_assert_cmpint (dismissals, ==, 0);
  gtk_widget_grab_focus (action);
  g_assert_true (drive_key (window, NULL, GDK_KEY_Return, 0));
  g_assert_cmpint (actions, ==, 2);

  drive_click (dismiss, -1, -1);
  g_assert_cmpint (dismissals, ==, 1);
  gtk_widget_grab_focus (dismiss);
  g_assert_true (drive_key (window, NULL, GDK_KEY_space, 0));
  g_assert_true (drive_key (window, NULL, GDK_KEY_KP_Enter, 0));
  g_assert_cmpint (dismissals, ==, 3);
  g_assert_cmpint (actions, ==, 2);
  /* Dismissing doesn't hide it: the app does. */
  g_assert_true (gtk_widget_get_visible (b));

  /* Other keys aren't the banner's. */
  g_assert_false (drive_key (window, NULL, GDK_KEY_a, 0));

  /* Without action or dismiss, both are gone. */
  sigmaos_banner_set_action_text (SIGMAOS_BANNER (b), NULL);
  sigmaos_banner_set_dismissible (SIGMAOS_BANNER (b), FALSE);
  g_assert_false (gtk_widget_get_visible (action));
  g_assert_false (gtk_widget_get_visible (dismiss));
  sigmaos_banner_set_cursor (SIGMAOS_BANNER (b), TRUE);
  g_assert_true (sigmaos_button_get_cursor (SIGMAOS_BUTTON (action)));
  drive_close (window);
}

TEST (test_banner_height_and_wrap, "/feedback/banner-height")
{
  SigmaOSTheme *theme = sigmaos_theme_get_default ();
  GtkWidget *b = sigmaos_banner_new ("Backup finished");
  g_object_ref_sink (b);
  /* At least controlHeight inside sm padding and the border. */
  int one = natural_height (b, 600);
  g_assert_cmpint (one, >=, sigmaos_theme_get_spacing (theme, "controlHeight") + 2 * sigmaos_theme_get_spacing (theme, "sm"));
  /* A long text wraps when narrow, and the banner grows. */
  sigmaos_banner_set_text (SIGMAOS_BANNER (b), "Could not reach the update server; check the network and try again later");
  g_assert_cmpint (natural_height (b, 200), >, one);
  /* Every tone and a custom glyph. */
  const char *tones[] = { "success", "warning", "error", "neutral", NULL };
  for (int i = 0; tones[i]; i++) {
    sigmaos_banner_set_tone (SIGMAOS_BANNER (b), tones[i]);
    g_assert_cmpstr (sigmaos_banner_get_tone (SIGMAOS_BANNER (b)), ==, tones[i]);
  }
  sigmaos_banner_set_glyph (SIGMAOS_BANNER (b), "\U000F0026");
  g_assert_cmpstr (sigmaos_banner_get_glyph (SIGMAOS_BANNER (b)), ==, "\U000F0026");
  g_object_unref (b);
}

/* ---- Toast ------------------------------------------------------------------------------ */

TEST (test_toast_action, "/feedback/toast")
{
  GtkWidget *t = sigmaos_toast_new ("Export finished");
  sigmaos_toast_set_glyph (SIGMAOS_TOAST (t), "\U000F012C");
  sigmaos_toast_set_text (SIGMAOS_TOAST (t), "sigmaos-demo.mp4 · 42 MB");
  gtk_widget_set_halign (t, GTK_ALIGN_START);
  gtk_widget_set_valign (t, GTK_ALIGN_START);
  GtkWidget *window = drive_window (t, 500, 140);
  /* space(360) wide by default. */
  g_assert_cmpint (gtk_widget_get_width (t), ==, sigmaos_theme_space (sigmaos_theme_get_default (), 360));
  g_assert_cmpfloat (sigmaos_toast_get_countdown (SIGMAOS_TOAST (t)), <, 0);

  GtkWidget *action = drive_find (t, SIGMAOS_TYPE_BUTTON, 0);
  g_assert_nonnull (action);
  g_assert_false (gtk_widget_get_visible (action));
  sigmaos_toast_set_action_text (SIGMAOS_TOAST (t), "Open");
  drive_wait (20);
  g_assert_true (gtk_widget_get_visible (action));

  actions = 0;
  g_signal_connect (t, "action-clicked", G_CALLBACK (on_action), NULL);
  drive_click (action, -1, -1);
  g_assert_cmpint (actions, ==, 1);
  gtk_widget_grab_focus (action);
  g_assert_true (drive_key (window, NULL, GDK_KEY_space, 0));
  g_assert_true (drive_key (window, NULL, GDK_KEY_Return, 0));
  g_assert_cmpint (actions, ==, 3);

  /* The app owns the timer: countdown is just drawn. */
  sigmaos_toast_set_countdown (SIGMAOS_TOAST (t), 0.6);
  sigmaos_toast_set_cursor (SIGMAOS_TOAST (t), TRUE);
  drive_wait (20);
  g_assert_cmpfloat (sigmaos_toast_get_countdown (SIGMAOS_TOAST (t)), ==, 0.6);
  g_assert_true (sigmaos_toast_get_cursor (SIGMAOS_TOAST (t)));
  drive_close (window);
}
