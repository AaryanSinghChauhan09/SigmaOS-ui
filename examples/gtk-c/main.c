/* A tiny SigmaOS panel in GTK 4 and C, following the live theme.
 *
 *   cc main.c -o network $(pkg-config --cflags --libs sigmaos-gtk-1) && ./network
 *
 * Switch themes while it runs. SIGMAOS_GTK_SNAP=out.png renders it once and exits. */
#include <sigmaos-gtk.h>

static void
on_wifi (SigmaOSToggle *toggle, gpointer data)
{
  sigmaos_toggle_set_description (toggle, sigmaos_toggle_get_checked (toggle) ? "On" : "Off");
}

static void
activate (GtkApplication *app, gpointer data)
{
  /* The one call: SigmaOS's look on GTK and libadwaita, following the desktop. */
  SigmaOSTheme *theme = sigmaos_gtk_init ();
  int pad = sigmaos_theme_get_spacing (theme, "panelPadding");

  GtkWidget *pane = sigmaos_pane_new (NULL);
  sigmaos_pane_set_bordered (SIGMAOS_PANE (pane), TRUE);
  GtkWidget *heading = sigmaos_heading_new ("Network");
  sigmaos_heading_set_subtitle (SIGMAOS_HEADING (heading), "Wi-Fi and saved networks");
  sigmaos_heading_set_level (SIGMAOS_HEADING (heading), "heading");
  sigmaos_pane_append (SIGMAOS_PANE (pane), heading);

  GtkWidget *wifi = sigmaos_toggle_new ("Wi-Fi", "On");
  sigmaos_toggle_set_checked (SIGMAOS_TOGGLE (wifi), TRUE);
  g_signal_connect (wifi, "toggled", G_CALLBACK (on_wifi), NULL);
  sigmaos_pane_append (SIGMAOS_PANE (pane), wifi);

  GtkWidget *row = sigmaos_list_row_new ("Basecamp");
  sigmaos_list_row_set_glyph (SIGMAOS_LIST_ROW (row), "\U000F0928");
  sigmaos_list_row_set_status (SIGMAOS_LIST_ROW (row), "Connected", "success");
  sigmaos_list_row_set_value (SIGMAOS_LIST_ROW (row), "5 GHz");
  sigmaos_list_row_set_current (SIGMAOS_LIST_ROW (row), TRUE);
  sigmaos_pane_append (SIGMAOS_PANE (pane), row);

  GtkWidget *forget = sigmaos_button_new ("Forget network");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (forget), TRUE);
  gtk_widget_set_halign (forget, GTK_ALIGN_START);
  sigmaos_pane_append (SIGMAOS_PANE (pane), forget);

  gtk_widget_set_margin_start (pane, pad);
  gtk_widget_set_margin_end (pane, pad);
  gtk_widget_set_margin_top (pane, pad);
  gtk_widget_set_valign (pane, GTK_ALIGN_START);

  GtkWidget *window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Network");
  gtk_window_set_default_size (GTK_WINDOW (window), 400, 340);
  gtk_window_set_child (GTK_WINDOW (window), pane);
  gtk_window_present (GTK_WINDOW (window));
}

int
main (int argc, char **argv)
{
  g_autoptr (GtkApplication) app = gtk_application_new ("org.sigmaos.examples.Network", G_APPLICATION_NON_UNIQUE);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  return g_application_run (G_APPLICATION (app), argc, argv);
}
