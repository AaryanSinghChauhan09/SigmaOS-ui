/* pickers: MultiSelect "Bar modules" with four of five chosen ("4 selected"); `xxl` beside it,
 * in a 280-tall box, MultiSelect "Notify for" held open with Mail and Updates. Then ColorWells
 * (accent, success with the cursor, urgent), a SwatchStrip of eight palette colors with warning
 * chosen, and a 420 × 200 box: a Card "Displays" under an open destructive Dialog.
 * (qt/gallery/sections/pickers.qml) */
#include "gallery.h"

static GtkWidget *
multi (const char *label, const char *const *options, const char *const *values)
{
  GtkWidget *m = sigmaos_multi_select_new (label);
  for (const char *const *o = options; *o; o++)
    sigmaos_multi_select_append (SIGMAOS_MULTI_SELECT (m), *o, NULL, NULL);
  sigmaos_multi_select_set_values (SIGMAOS_MULTI_SELECT (m), values);
  return m;
}

static GtkWidget *
menu_row (const char *text, gboolean checked)
{
  GtkWidget *r = sigmaos_menu_row_new (text);
  sigmaos_menu_row_set_checked (SIGMAOS_MENU_ROW (r), checked);
  return r;
}

GtkWidget *
gallery_section_pickers (void)
{
  GtkWidget *section = gallery_section ("Pickers");

  GtkWidget *row = gallery_row ("xxl");
  static const char *const bar[] = { "Clock", "Battery", "Network", "Volume", "Bluetooth", NULL };
  static const char *const bar_on[] = { "Clock", "Battery", "Network", "Volume", NULL };
  gallery_add (row, gallery_top (multi ("Bar modules", bar, bar_on)));
  static const char *const notify[] = { "Calendar", "Mail", "Messages", "Updates", "Battery", NULL };
  static const char *const notify_on[] = { "Mail", "Updates", NULL };
  GtkWidget *open = multi ("Notify for", notify, notify_on);
  /* Held open: the popup draws inside the widget, under the trigger, in this box. */
  sigmaos_multi_select_set_inline_popup (SIGMAOS_MULTI_SELECT (open), TRUE);
  sigmaos_multi_select_open (SIGMAOS_MULTI_SELECT (open));
  gtk_widget_set_valign (open, GTK_ALIGN_START);
  GtkWidget *box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (box), open);
  gtk_widget_set_size_request (box, -1, 280);
  gallery_add (row, gallery_top (box));
  gallery_add (section, row);

  row = gallery_row ("controlGap");
  gallery_add (row, sigmaos_color_well_new_for_role ("accent"));
  GtkWidget *success = sigmaos_color_well_new_for_role ("success");
  sigmaos_color_well_set_cursor (SIGMAOS_COLOR_WELL (success), TRUE);
  gallery_add (row, success);
  gallery_add (row, sigmaos_color_well_new_for_role ("urgent"));
  gallery_add (section, row);

  GtkWidget *strip = sigmaos_swatch_strip_new ();
  static const char *const roles[] = { "accent", "urgent", "warning", "success", "foreground", "dim", "faint", "muted" };
  for (guint i = 0; i < G_N_ELEMENTS (roles); i++)
    sigmaos_swatch_strip_append_role (SIGMAOS_SWATCH_STRIP (strip), roles[i]);
  sigmaos_swatch_strip_set_current_index (SIGMAOS_SWATCH_STRIP (strip), 2);
  gallery_add (section, strip);

  /* Held open over the content it would cover, so the scrim shows. */
  GtkWidget *overlay = gtk_overlay_new ();
  GtkWidget *card = sigmaos_card_new ("Displays");
  GtkWidget *rows = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (rows), menu_row ("Built-in display", TRUE));
  gtk_box_append (GTK_BOX (rows), menu_row ("External monitor", FALSE));
  gtk_box_append (GTK_BOX (rows), menu_row ("Projector", FALSE));
  /* The rows run on under the dialog, past the 200-tall box, as Qt's do: let the card be
   * shorter than they are. */
  GtkWidget *clip = gtk_scrolled_window_new ();
  gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (clip), GTK_POLICY_NEVER, GTK_POLICY_EXTERNAL);
  gtk_scrolled_window_set_child (GTK_SCROLLED_WINDOW (clip), rows);
  gtk_widget_set_vexpand (clip, TRUE);
  sigmaos_card_append (SIGMAOS_CARD (card), clip);
  gtk_overlay_set_child (GTK_OVERLAY (overlay), card);
  GtkWidget *dialog = sigmaos_dialog_new ("Discard changes?", "Your edits to Tokyo Night will be lost.");
  sigmaos_dialog_set_secondary_text (SIGMAOS_DIALOG (dialog), "Keep editing");
  sigmaos_dialog_set_primary_text (SIGMAOS_DIALOG (dialog), "Discard");
  sigmaos_dialog_set_destructive (SIGMAOS_DIALOG (dialog), TRUE);
  sigmaos_dialog_set_opened (SIGMAOS_DIALOG (dialog), TRUE);
  gtk_overlay_add_overlay (GTK_OVERLAY (overlay), dialog);
  gtk_overlay_set_clip_overlay (GTK_OVERLAY (overlay), dialog, TRUE);
  gallery_add (section, gallery_size (overlay, 420, 200));
  return section;
}
