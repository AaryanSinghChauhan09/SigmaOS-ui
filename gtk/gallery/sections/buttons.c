/* buttons: Plain; Bordered; Bordered + cursor; Bordered + selected; Bordered with an icon;
 * IconButton bordered; IconButton bordered + cursor. Then ButtonGroup Left / Center / Right with
 * Center selected. (spec/gallery.md, qt/gallery/sections/buttons.qml) */
#include "gallery.h"

GtkWidget *
gallery_section_buttons (void)
{
  GtkWidget *section = gallery_section ("Buttons");
  GtkWidget *row = gallery_row ("controlGap");
  gallery_add (row, sigmaos_button_new ("Plain"));
  GtkWidget *b = sigmaos_button_new ("Bordered");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (b), TRUE);
  gallery_add (row, b);
  b = sigmaos_button_new ("Hover");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (b), TRUE);
  sigmaos_button_set_cursor (SIGMAOS_BUTTON (b), TRUE);
  gallery_add (row, b);
  b = sigmaos_button_new ("Selected");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (b), TRUE);
  sigmaos_button_set_selected (SIGMAOS_BUTTON (b), TRUE);
  gallery_add (row, b);
  b = sigmaos_button_new ("Icon");
  sigmaos_button_set_icon (SIGMAOS_BUTTON (b), gallery_glyph (0xF013));
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (b), TRUE);
  gallery_add (row, b);
  GtkWidget *i = sigmaos_icon_button_new (gallery_glyph (0xF011));
  sigmaos_icon_button_set_bordered (SIGMAOS_ICON_BUTTON (i), TRUE);
  gallery_add (row, i);
  i = sigmaos_icon_button_new (gallery_glyph (0xF021));
  sigmaos_icon_button_set_bordered (SIGMAOS_ICON_BUTTON (i), TRUE);
  sigmaos_icon_button_set_cursor (SIGMAOS_ICON_BUTTON (i), TRUE);
  gallery_add (row, i);
  gallery_add (section, row);

  GtkWidget *group = sigmaos_button_group_new ();
  sigmaos_button_group_append (SIGMAOS_BUTTON_GROUP (group), "left", "Left");
  sigmaos_button_group_append (SIGMAOS_BUTTON_GROUP (group), "center", "Center");
  sigmaos_button_group_append (SIGMAOS_BUTTON_GROUP (group), "right", "Right");
  sigmaos_button_group_set_value (SIGMAOS_BUTTON_GROUP (group), "center");
  gallery_add (section, group);
  return section;
}
