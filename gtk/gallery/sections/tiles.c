/* tiles: Badges `controlGap` apart; StatusDots and medium Avatars with docked dots; Avatars by
 * size and fallback; Avatars by icon name (the fixture icon tree under review); a TileGrid of 4
 * columns with the cursor on Browser (spec/components/lists.md, qt/gallery/sections/tiles.qml). */
#include "gallery.h"

/* The sample picture, qt/gallery/assets/avatar.png, from the repo root (where the review runs
 * the gallery) or beside the binary in build/gtk. */
static const char *
asset (const char *name)
{
  static char *paths[8];
  static int n;
  g_autofree char *rel = g_build_filename ("qt", "gallery", "assets", name, NULL);
  char *path = NULL;
  if (g_file_test (rel, G_FILE_TEST_EXISTS)) {
    path = g_canonicalize_filename (rel, NULL);
  } else {
    g_autofree char *exe = g_file_read_link ("/proc/self/exe", NULL);
    g_autofree char *dir = exe ? g_path_get_dirname (exe) : g_get_current_dir ();
    path = g_build_filename (dir, "..", "..", "qt", "gallery", "assets", name, NULL);
  }
  g_free (paths[n % 8]);
  paths[n++ % 8] = path;
  return path;
}

static GtkWidget *
badge (const char *text, const char *tone, gboolean filled)
{
  GtkWidget *b = sigmaos_badge_new (text);
  sigmaos_badge_set_tone (SIGMAOS_BADGE (b), tone);
  sigmaos_badge_set_filled (SIGMAOS_BADGE (b), filled);
  return b;
}

static GtkWidget *
avatar (const char *name, const char *size, gboolean round)
{
  GtkWidget *a = sigmaos_avatar_new (name);
  if (size)
    sigmaos_avatar_set_size (SIGMAOS_AVATAR (a), size);
  sigmaos_avatar_set_round (SIGMAOS_AVATAR (a), round);
  return a;
}

static GtkWidget *
pictured (const char *name, const char *source, const char *size, gboolean round)
{
  GtkWidget *a = avatar (name, size, round);
  sigmaos_avatar_set_source (SIGMAOS_AVATAR (a), source);
  return a;
}

static GtkWidget *
docked (GtkWidget *a, const char *status)
{
  sigmaos_avatar_set_status (SIGMAOS_AVATAR (a), status);
  sigmaos_avatar_set_ground (SIGMAOS_AVATAR (a), "background");
  return a;
}

static GtkWidget *
iconed (const char *name, const char *icon, const char *size)
{
  GtkWidget *a = avatar (name, size, FALSE);
  sigmaos_avatar_set_icon_name (SIGMAOS_AVATAR (a), icon);
  return a;
}

GtkWidget *
gallery_section_tiles (void)
{
  GtkWidget *section = gallery_section ("Tiles");
  const char *photo = asset ("avatar.png");

  GtkWidget *row = gallery_row ("controlGap");
  gallery_add (row, badge ("New", "", FALSE));
  gallery_add (row, badge ("3", "accent", TRUE));
  gallery_add (row, badge ("12", "urgent", TRUE));
  gallery_add (row, badge ("Online", "success", FALSE));
  gallery_add (row, badge ("Low", "warning", FALSE));
  gallery_add (row, badge ("Offline", "urgent", FALSE));
  gallery_add (section, row);

  row = gallery_row ("xxl");
  const char *tones[] = { "success", "warning", "urgent", "muted", "accent" };
  for (int i = 0; i < 5; i++)
    gallery_add (row, sigmaos_status_dot_new (tones[i]));
  gallery_add (row, docked (avatar ("Ryan", NULL, TRUE), "success"));
  gallery_add (row, docked (pictured ("Photo", photo, NULL, FALSE), "warning"));
  GtkWidget *server = avatar ("Server", NULL, FALSE);
  sigmaos_avatar_set_glyph (SIGMAOS_AVATAR (server), gallery_glyph (0xF048B));
  gallery_add (row, docked (server, "urgent"));
  gallery_add (section, row);

  row = gallery_row ("xxl");
  gallery_add (row, avatar ("ada", "small", FALSE));
  gallery_add (row, avatar ("Basecamp", NULL, FALSE));
  gallery_add (row, avatar ("SigmaOS", "large", TRUE));
  GtkWidget *robot = avatar ("Robot", NULL, FALSE);
  sigmaos_avatar_set_glyph (SIGMAOS_AVATAR (robot), gallery_glyph (0xF06A9));
  gallery_add (row, robot);
  gallery_add (row, pictured ("Photo", photo, "small", FALSE));
  gallery_add (row, pictured ("Photo", photo, NULL, TRUE));
  gallery_add (row, pictured ("Photo", photo, "large", FALSE));
  gallery_add (row, pictured ("Missing", asset ("missing.png"), NULL, FALSE));
  gallery_add (section, row);

  /* By icon name, from the icon theme (the fixture icon theme under review). */
  row = gallery_row ("xxl");
  gallery_add (row, iconed ("Files", "org.gnome.Nautilus", NULL));
  gallery_add (row, iconed ("Terminal", "utilities-terminal", NULL));
  gallery_add (row, iconed ("Firefox", "firefox", NULL));
  gallery_add (row, iconed ("Chromium", "chromium", "small"));
  gallery_add (row, iconed ("Steam", "steam", "large"));
  gallery_add (row, iconed ("Btop", "btop", "small"));
  GtkWidget *nothing = iconed ("Nothing", "no-such-app", NULL);
  sigmaos_avatar_set_glyph (SIGMAOS_AVATAR (nothing), gallery_glyph (0xF120));
  gallery_add (row, nothing);
  gallery_add (section, row);

  GtkWidget *grid = sigmaos_tile_grid_new ();
  SigmaOSTileGrid *g = SIGMAOS_TILE_GRID (grid);
  sigmaos_tile_grid_set_columns (g, 4);
  sigmaos_tile_grid_append (g, "Terminal", gallery_glyph (0xF120));
  sigmaos_tile_grid_append (g, "Files", gallery_glyph (0xF07B));
  sigmaos_tile_grid_append (g, "Browser", gallery_glyph (0xF0AC));
  sigmaos_tile_grid_append (g, "Music", gallery_glyph (0xF001));
  sigmaos_tile_grid_append (g, "Settings", gallery_glyph (0xF013));
  sigmaos_tile_grid_append (g, "Calendar", gallery_glyph (0xF073));
  sigmaos_tile_grid_append (g, "Screen Recorder", gallery_glyph (0xF03D));
  sigmaos_tile_grid_append_avatar (g, "Photos", "Photos", photo, NULL);
  sigmaos_tile_grid_set_cursor_index (g, 2);
  gallery_add (section, grid);
  return section;
}
