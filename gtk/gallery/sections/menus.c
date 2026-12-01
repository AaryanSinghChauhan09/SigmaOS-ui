/* menus: a Menu held open (sections, glyphs, hints, a check, a disabled row, separators, a
 * submenu row, the cursor on "Open…"), a ContextMenu held open (radio rows, a destructive row)
 * and a Tooltip with its shortcut, `huge` apart; a row of Keycaps and a KeyCombo `lg` apart; a
 * ShortcutSheet (spec/components/navigation.md). (qt/gallery/sections/menus.qml) */
#include "gallery.h"

static SigmaOSMenuItem *
item (GtkWidget *menu, const char *text, gunichar glyph, const char *shortcut)
{
  SigmaOSMenuItem *i = sigmaos_menu_append_item (SIGMAOS_MENU (menu), text);
  if (glyph)
    sigmaos_menu_item_set_icon (i, gallery_glyph (glyph));
  if (shortcut)
    sigmaos_menu_item_set_shortcut (i, shortcut);
  return i;
}

static GtkWidget *
file_menu (void)
{
  GtkWidget *m = sigmaos_menu_new ();
  SigmaOSMenu *menu = SIGMAOS_MENU (m);
  sigmaos_menu_set_held (menu, TRUE);
  sigmaos_menu_append_section (menu, "File");
  item (m, "New", 0xF15B, "Ctrl+N");
  sigmaos_menu_item_set_cursor (item (m, "Open…", 0xF07B, "Ctrl+O"), TRUE);
  item (m, "Save", 0xF0C7, "Ctrl+S");
  gtk_widget_set_sensitive (GTK_WIDGET (item (m, "Duplicate", 0xF0C5, NULL)), FALSE);
  sigmaos_menu_append_separator (menu);
  sigmaos_menu_append_section (menu, "View");
  SigmaOSMenuItem *sidebar = item (m, "Sidebar", 0, NULL);
  sigmaos_menu_item_set_checkable (sidebar, TRUE);
  sigmaos_menu_item_set_checked (sidebar, TRUE);
  sigmaos_menu_item_set_checkable (item (m, "Word wrap", 0, NULL), TRUE);
  sigmaos_menu_append_separator (menu);
  sigmaos_menu_item_set_has_submenu (item (m, "Export", 0xF064, NULL), TRUE);
  return m;
}

static GtkWidget *
context_menu (void)
{
  GtkWidget *m = sigmaos_context_menu_new ();
  SigmaOSMenu *menu = SIGMAOS_MENU (m);
  sigmaos_menu_set_held (menu, TRUE);
  item (m, "Cut", 0, "Ctrl+X");
  item (m, "Copy", 0, "Ctrl+C");
  item (m, "Paste", 0, "Ctrl+V");
  sigmaos_menu_append_separator (menu);
  SigmaOSMenuItem *by_name = item (m, "By name", 0, NULL);
  sigmaos_menu_item_set_checkable (by_name, TRUE);
  sigmaos_menu_item_set_exclusive (by_name, TRUE);
  sigmaos_menu_item_set_checked (by_name, TRUE);
  SigmaOSMenuItem *by_date = item (m, "By date", 0, NULL);
  sigmaos_menu_item_set_checkable (by_date, TRUE);
  sigmaos_menu_item_set_exclusive (by_date, TRUE);
  sigmaos_menu_append_separator (menu);
  sigmaos_menu_item_set_destructive (item (m, "Delete", 0, "Del"), TRUE);
  return m;
}

GtkWidget *
gallery_section_menus (void)
{
  GtkWidget *section = gallery_section ("Menus");

  GtkWidget *row = gallery_row ("huge");
  gallery_add (row, gallery_top (file_menu ()));
  gallery_add (row, gallery_top (context_menu ()));
  GtkWidget *tip = sigmaos_tooltip_new ("Save");
  sigmaos_tooltip_set_shortcut (SIGMAOS_TOOLTIP (tip), "Ctrl+S");
  gallery_add (row, gallery_top (tip));
  gallery_add (section, row);

  GtkWidget *keys = gallery_row ("lg");
  static const char *const names[] = { "Super", "Ctrl", "Alt", "Shift", "Tab", "Esc", "Enter", "Backspace", "Up", "Space", "K" };
  for (gsize i = 0; i < G_N_ELEMENTS (names); i++)
    gallery_add (keys, sigmaos_keycap_new (names[i]));
  gallery_add (keys, sigmaos_key_combo_new ("Ctrl+Shift+P"));
  gallery_add (section, keys);

  GtkWidget *sheet = sigmaos_shortcut_sheet_new ();
  SigmaOSShortcutSheet *ss = SIGMAOS_SHORTCUT_SHEET (sheet);
  sigmaos_shortcut_sheet_add_group (ss, "File");
  sigmaos_shortcut_sheet_add_shortcut (ss, "Ctrl+N", "New file");
  sigmaos_shortcut_sheet_add_shortcut (ss, "Ctrl+O", "Open");
  sigmaos_shortcut_sheet_add_shortcut (ss, "Ctrl+S", "Save");
  sigmaos_shortcut_sheet_add_group (ss, "View");
  sigmaos_shortcut_sheet_add_shortcut (ss, "Ctrl+B", "Sidebar");
  sigmaos_shortcut_sheet_add_shortcut (ss, "Ctrl+Shift+P", "Commands");
  sigmaos_shortcut_sheet_add_shortcut (ss, "F11", "Full screen");
  gallery_add (section, sheet);
  return section;
}
