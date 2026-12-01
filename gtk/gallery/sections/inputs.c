/* inputs: three TextFields 220 wide (placeholder "Search…"; "SigmaOS"; "Hovered" with the
 * cursor), then NumberField "Gaps" 10 (0–40) and Dropdown "Theme" = Tokyo Night.
 * (qt/gallery/sections/inputs.qml) */
#include "gallery.h"

static GtkWidget *
field (const char *text, const char *placeholder, gboolean cursor)
{
  GtkWidget *f = sigmaos_text_field_new ();
  if (text)
    gtk_editable_set_text (GTK_EDITABLE (f), text);
  if (placeholder)
    sigmaos_text_field_set_placeholder_text (SIGMAOS_TEXT_FIELD (f), placeholder);
  sigmaos_text_field_set_cursor (SIGMAOS_TEXT_FIELD (f), cursor);
  return gallery_width (f, 220);
}

GtkWidget *
gallery_section_inputs (void)
{
  GtkWidget *section = gallery_section ("Inputs");
  GtkWidget *row = gallery_row ("controlGap");
  gallery_add (row, field (NULL, "Search…", FALSE));
  gallery_add (row, field ("SigmaOS", NULL, FALSE));
  gallery_add (row, field ("Hovered", NULL, TRUE));
  gallery_add (section, row);

  row = gallery_row ("xxl");
  GtkWidget *gaps = sigmaos_number_field_new ("Gaps", 0, 40);
  sigmaos_number_field_set_value (SIGMAOS_NUMBER_FIELD (gaps), 10);
  gallery_add (row, gaps);
  GtkWidget *theme = sigmaos_dropdown_new ("Theme");
  sigmaos_dropdown_append (SIGMAOS_DROPDOWN (theme), "tokyo-night", "Tokyo Night");
  sigmaos_dropdown_append (SIGMAOS_DROPDOWN (theme), "nord", "Nord");
  sigmaos_dropdown_set_value (SIGMAOS_DROPDOWN (theme), "tokyo-night");
  gallery_add (row, theme);
  gallery_add (section, row);
  return section;
}
