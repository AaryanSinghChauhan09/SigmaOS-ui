/* surfaces: Card "Network" 300 wide (Toggle "Wi-Fi" / "Basecamp" on, Separator, MenuRows
 * Basecamp checked, Basecamp Guest highlighted, Coffee Shop); beside it a Tooltip "Restart
 * Wi-Fi" and a ConfirmDialog "Remove the Coffee Shop network?" in a 340 × 170 box. Then Panes
 * and Headings (spec/components/surfaces.md). (qt/gallery/sections/surfaces.qml) */
#include "gallery.h"

static GtkWidget *
menu_row (const char *text, gboolean checked, gboolean highlighted)
{
  GtkWidget *r = sigmaos_menu_row_new (text);
  sigmaos_menu_row_set_checked (SIGMAOS_MENU_ROW (r), checked);
  sigmaos_menu_row_set_highlighted (SIGMAOS_MENU_ROW (r), highlighted);
  return r;
}

static GtkWidget *
heading (const char *text, const char *subtitle, const char *level, gboolean centered)
{
  GtkWidget *h = sigmaos_heading_new (text);
  if (subtitle)
    sigmaos_heading_set_subtitle (SIGMAOS_HEADING (h), subtitle);
  sigmaos_heading_set_level (SIGMAOS_HEADING (h), level);
  sigmaos_heading_set_centered (SIGMAOS_HEADING (h), centered);
  return gallery_fill (h);
}

static GtkWidget *
panes_and_headings (void)
{
  GtkWidget *rows = gallery_column ("xxl");

  GtkWidget *row = gallery_row ("huge");
  GtkWidget *layers = sigmaos_pane_new ("Layers");
  sigmaos_pane_set_subtitle (SIGMAOS_PANE (layers), "3 items");
  sigmaos_pane_set_divider (SIGMAOS_PANE (layers), "left");
  sigmaos_pane_add_action (SIGMAOS_PANE (layers), sigmaos_icon_button_new (gallery_glyph (0xF067)));
  GtkWidget *list = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (list), menu_row ("Background", FALSE, FALSE));
  gtk_box_append (GTK_BOX (list), menu_row ("Title", TRUE, FALSE));
  gtk_box_append (GTK_BOX (list), menu_row ("Logo", FALSE, FALSE));
  sigmaos_pane_append (SIGMAOS_PANE (layers), list);
  gallery_add (row, gallery_top (gallery_width (layers, 240)));

  GtkWidget *night = sigmaos_pane_new ("Night light");
  sigmaos_pane_set_subtitle (SIGMAOS_PANE (night), "Sunset to sunrise");
  sigmaos_pane_set_bordered (SIGMAOS_PANE (night), TRUE);
  GtkWidget *on = sigmaos_toggle_switch_new ();
  sigmaos_toggle_switch_set_checked (SIGMAOS_TOGGLE_SWITCH (on), TRUE);
  sigmaos_pane_add_action (SIGMAOS_PANE (night), on);
  sigmaos_pane_append (SIGMAOS_PANE (night),
                       sigmaos_setting_row_new ("Strength", NULL, gallery_width (sigmaos_slider_new (0.6), 100)));
  gallery_add (row, gallery_top (gallery_width (night, 240)));
  gallery_add (rows, row);

  row = gallery_row ("huge");
  GtkWidget *left = gallery_column ("huge");
  gallery_add (left, heading ("Settings", "SigmaOS", "display", FALSE));
  gallery_add (left, heading ("Appearance", "Theme, font and rounding", "heading", FALSE));
  gallery_add (row, gallery_top (gallery_width (left, 240)));
  GtkWidget *right = gallery_column ("huge");
  GtkWidget *frame = heading ("Frame", NULL, "title", FALSE);
  sigmaos_heading_add_trailing (SIGMAOS_HEADING (frame), sigmaos_icon_button_new (gallery_glyph (0xF141)));
  gallery_add (right, frame);
  gallery_add (right, heading ("notes.md", "~/Documents", "title", TRUE));
  gallery_add (row, gallery_top (gallery_width (right, 240)));
  gallery_add (rows, row);
  return rows;
}

GtkWidget *
gallery_section_surfaces (void)
{
  GtkWidget *section = gallery_section ("Surfaces");
  GtkWidget *row = gallery_row ("huge");

  GtkWidget *card = sigmaos_card_new ("Network");
  GtkWidget *wifi = sigmaos_toggle_new ("Wi-Fi", "Basecamp");
  sigmaos_toggle_set_checked (SIGMAOS_TOGGLE (wifi), TRUE);
  sigmaos_card_append (SIGMAOS_CARD (card), wifi);
  sigmaos_card_append (SIGMAOS_CARD (card), sigmaos_separator_new ());
  GtkWidget *rows = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (rows), menu_row ("Basecamp", TRUE, FALSE));
  gtk_box_append (GTK_BOX (rows), menu_row ("Basecamp Guest", FALSE, TRUE));
  gtk_box_append (GTK_BOX (rows), menu_row ("Coffee Shop", FALSE, FALSE));
  sigmaos_card_append (SIGMAOS_CARD (card), rows);
  gallery_add (row, gallery_top (gallery_width (card, 300)));

  GtkWidget *col = gallery_column ("huge");
  gallery_add (col, sigmaos_tooltip_new ("Restart Wi-Fi"));
  gallery_add (col, gallery_size (sigmaos_confirm_dialog_new ("Remove the Coffee Shop network?"), 340, 170));
  gallery_add (row, gallery_top (col));
  gallery_add (section, row);

  gallery_add (section, panes_and_headings ());
  return section;
}
