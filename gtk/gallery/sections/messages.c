/* messages: two EmptyStates centered in 350 × 150 boxes (panel, with an action; overlay), four
 * dismissible Banners at full width (info with an action, success, warning, error) and a Toast
 * held open with an action and a countdown (spec/components/feedback.md).
 * (qt/gallery/sections/messages.qml) */
#include "gallery.h"

static GtkWidget *
empty_box (const char *size, gunichar glyph, const char *title, const char *hint, const char *action)
{
  GtkWidget *e = sigmaos_empty_state_new (title);
  sigmaos_empty_state_set_size (SIGMAOS_EMPTY_STATE (e), size);
  sigmaos_empty_state_set_glyph (SIGMAOS_EMPTY_STATE (e), gallery_glyph (glyph));
  sigmaos_empty_state_set_hint (SIGMAOS_EMPTY_STATE (e), hint);
  if (action)
    sigmaos_empty_state_set_action_text (SIGMAOS_EMPTY_STATE (e), action);
  gtk_widget_set_valign (e, GTK_ALIGN_CENTER);
  GtkWidget *box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (box), e);
  gtk_widget_set_vexpand (e, TRUE);
  return gallery_size (box, 350, 150);
}

static GtkWidget *
banner (const char *tone, const char *text, const char *action)
{
  GtkWidget *b = sigmaos_banner_new (text);
  sigmaos_banner_set_tone (SIGMAOS_BANNER (b), tone);
  if (action)
    sigmaos_banner_set_action_text (SIGMAOS_BANNER (b), action);
  sigmaos_banner_set_dismissible (SIGMAOS_BANNER (b), TRUE);
  return gallery_fill (b);
}

GtkWidget *
gallery_section_messages (void)
{
  GtkWidget *section = gallery_section ("Messages");

  GtkWidget *row = gallery_row ("huge");
  gallery_add (row, empty_box ("panel", 0xF05AA, "No networks found", "Turn on Wi-Fi to scan", "Scan"));
  gallery_add (row, empty_box ("overlay", 0xF014C, "Clipboard is empty", "Copy something to see it here", NULL));
  gallery_add (section, row);

  gallery_add (section, banner ("info", "SigmaOS 3.2 is available", "Update"));
  gallery_add (section, banner ("success", "Backup finished", NULL));
  gallery_add (section, banner ("warning", "Battery is low (12%)", NULL));
  gallery_add (section, banner ("error", "Could not reach the update server", NULL));

  /* A toast as it draws, held open (the app owns when it shows and the timer). */
  GtkWidget *toast = sigmaos_toast_new ("Export finished");
  sigmaos_toast_set_glyph (SIGMAOS_TOAST (toast), gallery_glyph (0xF012C));
  sigmaos_toast_set_text (SIGMAOS_TOAST (toast), "sigmaos-demo.mp4 · 42 MB");
  sigmaos_toast_set_action_text (SIGMAOS_TOAST (toast), "Open");
  sigmaos_toast_set_countdown (SIGMAOS_TOAST (toast), 0.6);
  gallery_add (section, toast);
  return section;
}
