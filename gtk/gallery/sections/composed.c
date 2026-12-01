/* composed: real UIs built only from kit widgets, the gallery adding nothing but layout. A Wi-Fi
 * panel (Card) and an app inspector (Pane) in one row, two SearchLists in the next, rows
 * `huge × 2` apart and top-aligned (spec/components/composed.md, qt/gallery/sections/composed.qml). */
#include "gallery.h"

static void
respace_double (GtkWidget *row)
{
  gtk_box_set_spacing (GTK_BOX (row), sigmaos_theme_get_spacing (sigmaos_theme_get_default (), "huge") * 2);
}

static GtkWidget *
double_huge_row (void)
{
  GtkWidget *row = gallery_row ("huge");
  g_object_set_data (G_OBJECT (row), "gallery-spacing", NULL);
  respace_double (row);
  g_signal_connect_object (sigmaos_theme_get_default (), "restyle", G_CALLBACK (respace_double), row, G_CONNECT_SWAPPED);
  return row;
}

static GtkWidget *
network (const char *title, gunichar glyph, const char *subtitle)
{
  GtkWidget *r = sigmaos_list_row_new (title);
  sigmaos_list_row_set_glyph (SIGMAOS_LIST_ROW (r), gallery_glyph (glyph));
  if (subtitle)
    sigmaos_list_row_set_subtitle (SIGMAOS_LIST_ROW (r), subtitle);
  return r;
}

/* A Wi-Fi panel, as the shell's network panel. */
static GtkWidget *
wifi_panel (void)
{
  GtkWidget *card = sigmaos_card_new (NULL);
  SigmaOSCard *c = SIGMAOS_CARD (card);

  GtkWidget *hero = sigmaos_hero_new (gallery_glyph (0xF0928), "Wi-Fi");
  sigmaos_hero_set_status (SIGMAOS_HERO (hero), "Connected to Basecamp");
  GtkWidget *on = sigmaos_toggle_switch_new ();
  sigmaos_toggle_switch_set_checked (SIGMAOS_TOGGLE_SWITCH (on), TRUE);
  sigmaos_hero_set_trailing (SIGMAOS_HERO (hero), on);
  sigmaos_card_append (c, hero);

  sigmaos_card_append (c, sigmaos_section_header_new ("Networks"));

  GtkWidget *scroll = sigmaos_scroll_area_new ();
  SigmaOSScrollArea *sa = SIGMAOS_SCROLL_AREA (scroll);
  sigmaos_scroll_area_set_max_height (sa, 280);
  sigmaos_scroll_area_set_spacing_token (sa, "xxs");

  GtkWidget *basecamp = network ("Basecamp", 0xF0928, NULL);
  sigmaos_list_row_set_status (SIGMAOS_LIST_ROW (basecamp), "Connected", "success");
  sigmaos_list_row_set_current (SIGMAOS_LIST_ROW (basecamp), TRUE);
  sigmaos_scroll_area_append (sa, basecamp);

  GtkWidget *guest = network ("Basecamp Guest", 0xF0925, "Open");
  sigmaos_list_row_set_action_glyph (SIGMAOS_LIST_ROW (guest), gallery_glyph (0xF0159));
  sigmaos_list_row_set_action_urgent (SIGMAOS_LIST_ROW (guest), TRUE);
  sigmaos_list_row_set_has_cursor (SIGMAOS_LIST_ROW (guest), TRUE);
  sigmaos_scroll_area_append (sa, guest);

  GtkWidget *coffee = network ("Coffee Shop", 0xF0922, "WPA2");
  sigmaos_list_row_set_trailing_glyph (SIGMAOS_LIST_ROW (coffee), gallery_glyph (0xF033E));
  GtkWidget *join = gallery_row ("md");
  gtk_widget_set_halign (join, GTK_ALIGN_FILL);
  GtkWidget *password = sigmaos_password_field_new ();
  sigmaos_password_field_set_placeholder_text (SIGMAOS_PASSWORD_FIELD (password), "Password");
  gtk_widget_set_hexpand (password, TRUE);
  gallery_add (join, password);
  GtkWidget *connect = sigmaos_button_new ("Connect");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (connect), TRUE);
  gallery_add (join, connect);
  sigmaos_list_row_set_expansion (SIGMAOS_LIST_ROW (coffee), join);
  sigmaos_scroll_area_append (sa, coffee);

  GtkWidget *library = network ("Library", 0xF091F, "Saved");
  sigmaos_list_row_set_trailing_glyph (SIGMAOS_LIST_ROW (library), gallery_glyph (0xF033E));
  sigmaos_list_row_set_action_glyph (SIGMAOS_LIST_ROW (library), gallery_glyph (0xF0159));
  sigmaos_list_row_set_action_urgent (SIGMAOS_LIST_ROW (library), TRUE);
  sigmaos_scroll_area_append (sa, library);
  sigmaos_card_append (c, scroll);

  sigmaos_card_append (c, sigmaos_separator_new ());

  GtkWidget *kv = sigmaos_key_value_new ();
  sigmaos_key_value_append (SIGMAOS_KEY_VALUE (kv), "IP", "192.168.1.24");
  sigmaos_key_value_append (SIGMAOS_KEY_VALUE (kv), "Gateway", "192.168.1.1");
  sigmaos_key_value_append (SIGMAOS_KEY_VALUE (kv), "DNS", "1.1.1.1");
  gtk_widget_set_halign (kv, GTK_ALIGN_START);
  sigmaos_card_append (c, kv);
  return gallery_top (gallery_width (card, 360));
}

static GtkWidget *
setting (const char *label, GtkWidget *control, gboolean cursor)
{
  GtkWidget *row = sigmaos_setting_row_new (label, NULL, control);
  sigmaos_setting_row_set_cursor (SIGMAOS_SETTING_ROW (row), cursor);
  return row;
}

/* An app inspector, as omareel's side panel: a pane on the window, ruled off from the canvas. */
static GtkWidget *
inspector (void)
{
  GtkWidget *pane = sigmaos_pane_new ("Recording 1");
  SigmaOSPane *p = SIGMAOS_PANE (pane);
  sigmaos_pane_set_subtitle (p, "1920 × 1080 · 0:42");
  sigmaos_pane_set_divider (p, "left");
  sigmaos_pane_add_action (p, sigmaos_icon_button_new (gallery_glyph (0xF0E2)));
  sigmaos_pane_add_action (p, sigmaos_icon_button_new (gallery_glyph (0xF01E)));
  GtkWidget *export = sigmaos_button_new ("Export");
  sigmaos_button_set_bordered (SIGMAOS_BUTTON (export), TRUE);
  sigmaos_pane_add_action (p, export);

  const char *tabs[] = { "Shape", "Cursor", "Zoom", NULL };
  GtkWidget *t = sigmaos_tabs_new (tabs);
  sigmaos_tabs_set_current_index (SIGMAOS_TABS (t), 0);
  sigmaos_pane_append (p, t);

  sigmaos_pane_append (p, sigmaos_section_header_new ("Frame"));
  GtkWidget *frame = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (frame), setting ("Radius", gallery_width (sigmaos_slider_new (0.4), 110), FALSE));
  GtkWidget *border = sigmaos_dropdown_new (NULL);
  sigmaos_dropdown_append (SIGMAOS_DROPDOWN (border), "solid", "Solid");
  sigmaos_dropdown_append (SIGMAOS_DROPDOWN (border), "none", "None");
  sigmaos_dropdown_set_value (SIGMAOS_DROPDOWN (border), "solid");
  gtk_box_append (GTK_BOX (frame), setting ("Border", gallery_width (border, 110), FALSE));
  GtkWidget *shadow = sigmaos_toggle_switch_new ();
  sigmaos_toggle_switch_set_checked (SIGMAOS_TOGGLE_SWITCH (shadow), TRUE);
  gtk_box_append (GTK_BOX (frame), setting ("Shadow", shadow, TRUE));
  sigmaos_pane_append (p, frame);

  sigmaos_pane_append (p, sigmaos_section_header_new ("Background"));
  GtkWidget *background = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append (GTK_BOX (background), setting ("Fill", sigmaos_color_well_new_for_role ("accent"), FALSE));
  GtkWidget *padding = sigmaos_number_field_new (NULL, 0, 96);
  sigmaos_number_field_set_value (SIGMAOS_NUMBER_FIELD (padding), 24);
  gtk_box_append (GTK_BOX (background), setting ("Padding", padding, FALSE));
  sigmaos_pane_append (p, background);
  return gallery_top (gallery_width (pane, 300));
}

static const struct {
  gunichar glyph;
  const char *title, *subtitle, *detail;
} search_items[] = {
  { 0xF120, "Terminal", "App", "Open a new terminal window." },
  { 0xF031, "Terminal font", "Style", "Pick the monospace font every terminal uses." },
  { 0xF1FC, "Terminal theme", "Style", "Match the terminal colors to the desktop theme." },
  { 0xF0A3, "Intermediate CA", "Certificate", "Trust a certificate authority for this machine." },
};

/* A SearchList with `query` typed over the four items, filtered by matches() as a caller does. */
static GtkWidget *
search (const char *query, int width, int height, gboolean detail)
{
  GtkWidget *w = sigmaos_search_list_new ();
  SigmaOSSearchList *list = SIGMAOS_SEARCH_LIST (w);
  sigmaos_search_list_set_query (list, query);
  sigmaos_search_list_set_show_detail (list, detail);
  for (guint i = 0; i < G_N_ELEMENTS (search_items); i++)
    if (sigmaos_search_list_matches (search_items[i].title, query))
      sigmaos_search_list_append (list, search_items[i].title, search_items[i].subtitle, gallery_glyph (search_items[i].glyph),
                                  NULL, search_items[i].detail);
  gtk_widget_set_size_request (w, width, height);
  return gallery_top (w);
}

GtkWidget *
gallery_section_composed (void)
{
  GtkWidget *section = gallery_section ("Composed");

  GtkWidget *row = double_huge_row ();
  gallery_add (row, wifi_panel ());
  gallery_add (row, inspector ());
  gallery_add (section, row);

  row = double_huge_row ();
  /* "term": four results, the second under the cursor, and the detail pane. */
  GtkWidget *term = search ("term", 360, 300, TRUE);
  sigmaos_cursor_model_set (sigmaos_search_list_get_cursor (SIGMAOS_SEARCH_LIST (term)), "results", 1);
  gallery_add (row, term);
  /* Nothing matches "zzz". */
  gallery_add (row, search ("zzz", 300, 200, FALSE));
  gallery_add (section, row);
  return section;
}
