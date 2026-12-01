/* sigmaos-navigation.c: Keycap (Keycap.qml), KeyCombo (KeyCombo.qml), ShortcutSheet
 * (ShortcutSheet.qml), Toolbar and ToolbarSeparator (Toolbar.qml, ToolbarSeparator.qml), Tabs
 * (Tabs.qml) and IconRail (IconRail.qml), drawn as the Qt kit draws them. */
#include "sigmaos-navigation-private.h"

#include <math.h>
#include <string.h>

/* ================================================================================ shared === */

double
sigmaos_nav_ink_center (GtkWidget *w, const char *text, int px, gboolean bold)
{
  /* Tight bounds in whole pixels would shift the middle; a hundred times larger keeps them to
   * the outline (OpticalGlyph's metricsScale). */
  g_autoptr (PangoLayout) l = sigmaos_layout (w, text, MAX (1, px) * 100, bold);
  PangoRectangle ink;
  pango_layout_get_extents (l, &ink, NULL);
  return (ink.x + ink.width / 2.0) / PANGO_SCALE / 100.0;
}

void
sigmaos_nav_draw_glyph (GtkWidget *w, GtkSnapshot *s, const char *text, int px, float x, float y, float width,
                        float height, const GdkRGBA *color)
{
  if (!text || !*text)
    return;
  g_autoptr (PangoLayout) l = sigmaos_layout (w, text, px, FALSE);
  double c = sigmaos_nav_ink_center (w, text, px, FALSE);
  sigmaos_draw_layout (s, l, (float) (x + width / 2.0 - c), y + roundf ((height - sigmaos_line_height (px)) / 2), color);
}

static float
qt_center (float size)
{
  int i = (int) size;
  return i % 2 ? (size + 1) / 2 : size / 2;
}

float
sigmaos_nav_center (float outer, float inner)
{
  return qt_center (outer) - qt_center (inner);
}

double
sigmaos_nav_text_advance (GtkWidget *w, const char *text, int px, gboolean bold)
{
  if (!text || !*text)
    return 0;
  g_autoptr (PangoLayout) l = sigmaos_layout (w, text, px, bold);
  PangoRectangle logical;
  pango_layout_get_extents (l, NULL, &logical);
  return logical.width / (double) PANGO_SCALE;
}

int
sigmaos_nav_text_width (GtkWidget *w, const char *text, int px, gboolean bold)
{
  if (!text || !*text)
    return 0;
  g_autoptr (PangoLayout) l = sigmaos_layout (w, text, px, bold);
  PangoRectangle logical;
  pango_layout_get_extents (l, NULL, &logical);
  return (int) ceil (logical.width / (double) PANGO_SCALE - 1e-3);
}

static gboolean
slide_tick (GtkWidget *w, GdkFrameClock *clock, gpointer data)
{
  SigmaOSNavSlide *slide = data;
  double d = sigmaos_tokens ()->motion_press * 1000.0;
  double x = d > 0 ? (gdk_frame_clock_get_frame_time (clock) - slide->start) / d : 1;
  if (x >= 1) {
    slide->value = slide->to;
  } else {
    double e = sigmaos_cubic_bezier (sigmaos_tokens ()->ease_out, MAX (0, x));
    slide->value = slide->from + (slide->to - slide->from) * e;
  }
  gtk_widget_queue_draw (w);
  if (x >= 1) {
    slide->tick = 0;
    return G_SOURCE_REMOVE;
  }
  return G_SOURCE_CONTINUE;
}

void
sigmaos_nav_slide (GtkWidget *w, SigmaOSNavSlide *slide, double to)
{
  if (!slide->set || sigmaos_tokens ()->reduce_motion || !gtk_widget_get_mapped (w)) {
    sigmaos_nav_slide_stop (w, slide);
    slide->from = slide->to = slide->value = to;
    slide->set = TRUE;
    gtk_widget_queue_draw (w);
    return;
  }
  slide->from = slide->value;
  slide->to = to;
  slide->start = g_get_monotonic_time ();
  if (!slide->tick)
    slide->tick = gtk_widget_add_tick_callback (w, slide_tick, slide, NULL);
}

void
sigmaos_nav_slide_stop (GtkWidget *w, SigmaOSNavSlide *slide)
{
  if (slide->tick) {
    gtk_widget_remove_tick_callback (w, slide->tick);
    slide->tick = 0;
  }
  slide->value = slide->to;
}

/* ================================================================================ Keycap === */

/**
 * SigmaOSKeycap:
 *
 * One key, drawn as a small cap: `space(18)` tall, the small radius, the normal control fill and
 * border, the label in `caption` centered by its ink (so arrows and ⇧ sit in the middle like
 * letters do), at least square. Key names are normalized as every binding does
 * (sigmaos_keycap_normalize()).
 */
struct _SigmaOSKeycap {
  GtkWidget parent_instance;
  char *key, *label, *foreground;
};

enum { K_PROP_0, K_PROP_KEY, K_PROP_LABEL, K_PROP_FOREGROUND, K_N_PROPS };
static GParamSpec *k_props[K_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSKeycap, sigmaos_keycap, GTK_TYPE_WIDGET)

/**
 * sigmaos_keycap_normalize:
 * @key: a key name ("ctrl", "shift", "Enter", "k")
 *
 * The label a key name draws as: modifiers read "Super", "Ctrl", "Alt", "⇧"; Enter, Backspace
 * and the arrows are glyphs; one character is upper case; anything else is shown as given.
 *
 * Returns: (transfer full): the label
 */
char *
sigmaos_keycap_normalize (const char *key)
{
  static const char *const names[][2] = {
    { "super", "Super" }, { "meta", "Super" }, { "win", "Super" }, { "cmd", "Super" }, { "logo", "Super" },
    { "ctrl", "Ctrl" }, { "control", "Ctrl" }, { "alt", "Alt" }, { "option", "Alt" }, { "shift", "⇧" },
    { "enter", "⏎" }, { "return", "⏎" }, { "backspace", "⌫" }, { "esc", "Esc" }, { "escape", "Esc" },
    { "tab", "Tab" }, { "space", "Space" }, { "up", "↑" }, { "down", "↓" }, { "left", "←" }, { "right", "→" },
    { "pageup", "PgUp" }, { "pagedown", "PgDn" }, { "delete", "Del" }, { "del", "Del" }, { "home", "Home" },
    { "end", "End" },
  };
  g_autofree char *s = g_strstrip (g_strdup (key ? key : ""));
  g_autofree char *lower = g_utf8_strdown (s, -1);
  for (gsize i = 0; i < G_N_ELEMENTS (names); i++)
    if (!strcmp (lower, names[i][0]))
      return g_strdup (names[i][1]);
  if (g_utf8_strlen (s, -1) == 1)
    return g_utf8_strup (s, -1);
  return g_steal_pointer (&s);
}

static void
keycap_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSKeycap *self = SIGMAOS_KEYCAP (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  int h = sigmaos_space (18);
  if (o == GTK_ORIENTATION_VERTICAL) {
    *min = *nat = h;
    return;
  }
  int advance = sigmaos_nav_text_width (w, self->label, t->caption, FALSE);
  *min = *nat = MAX (h, (int) ceilf (advance + t->sm * 2 + t->normal.border.widths[3] + t->normal.border.widths[1]));
}

static void
keycap_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSKeycap *self = SIGMAOS_KEYCAP (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, W, H), MIN (4, p->radius), &p->normal.fill, &p->normal.border);
  GdkRGBA fg = sigmaos_role_color (self->foreground);
  sigmaos_nav_draw_glyph (w, s, self->label, p->caption, 0, 0, W, H, &fg);
}

static void
sigmaos_keycap_init (SigmaOSKeycap *self)
{
  self->key = g_strdup ("");
  self->label = g_strdup ("");
  self->foreground = g_strdup ("foreground");
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
keycap_finalize (GObject *o)
{
  SigmaOSKeycap *self = SIGMAOS_KEYCAP (o);
  g_free (self->key);
  g_free (self->label);
  g_free (self->foreground);
  G_OBJECT_CLASS (sigmaos_keycap_parent_class)->finalize (o);
}

static void
keycap_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSKeycap *self = SIGMAOS_KEYCAP (o);
  switch (id) {
  case K_PROP_KEY: sigmaos_keycap_set_key (self, g_value_get_string (v)); break;
  case K_PROP_FOREGROUND: sigmaos_keycap_set_foreground (self, g_value_get_string (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
keycap_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSKeycap *self = SIGMAOS_KEYCAP (o);
  switch (id) {
  case K_PROP_KEY: g_value_set_string (v, self->key); break;
  case K_PROP_LABEL: g_value_set_string (v, self->label); break;
  case K_PROP_FOREGROUND: g_value_set_string (v, self->foreground); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_keycap_class_init (SigmaOSKeycapClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = keycap_finalize;
  oc->set_property = keycap_set_property;
  oc->get_property = keycap_get_property;
  wc->measure = keycap_measure;
  wc->snapshot = keycap_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSKeycap:key:
   *
   * The key's name, any case ("ctrl", "Shift", "k").
   */
  k_props[K_PROP_KEY] = g_param_spec_string ("key", NULL, NULL, "", f);
  /**
   * SigmaOSKeycap:label:
   *
   * What the cap shows: #SigmaOSKeycap:key normalized.
   */
  k_props[K_PROP_LABEL] = g_param_spec_string ("label", NULL, NULL, "", G_PARAM_READABLE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  /**
   * SigmaOSKeycap:foreground:
   *
   * The label's color role (`foreground`, `dim`, `accent`, …).
   */
  k_props[K_PROP_FOREGROUND] = g_param_spec_string ("foreground", NULL, NULL, "foreground", f);
  g_object_class_install_properties (oc, K_N_PROPS, k_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-keycap");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_GENERIC);
}

/**
 * sigmaos_keycap_new:
 * @key: (nullable): the key's name
 *
 * Returns: (transfer floating): a keycap
 */
GtkWidget *
sigmaos_keycap_new (const char *key)
{
  return g_object_new (SIGMAOS_TYPE_KEYCAP, "key", key ? key : "", NULL);
}

const char *
sigmaos_keycap_get_key (SigmaOSKeycap *self)
{
  return self->key;
}

void
sigmaos_keycap_set_key (SigmaOSKeycap *self, const char *key)
{
  if (!g_strcmp0 (self->key, key))
    return;
  g_free (self->key);
  self->key = g_strdup (key ? key : "");
  g_free (self->label);
  self->label = sigmaos_keycap_normalize (self->key);
  gtk_accessible_update_property (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_PROPERTY_LABEL, self->label, -1);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), k_props[K_PROP_KEY]);
  g_object_notify_by_pspec (G_OBJECT (self), k_props[K_PROP_LABEL]);
}

const char *
sigmaos_keycap_get_label (SigmaOSKeycap *self)
{
  return self->label;
}

SIGMAOS_STRING_ACCESSORS (SigmaOSKeycap, keycap, foreground, k_props, K_PROP_FOREGROUND, FALSE)

/* ============================================================================== KeyCombo === */

/**
 * SigmaOSKeyCombo:
 *
 * A key combination as #SigmaOSKeycap caps `xxs` apart: "Ctrl+Shift+S" draws Ctrl, ⇧, S. A lone
 * "+" is the plus key ("Ctrl++").
 */
struct _SigmaOSKeyCombo {
  GtkWidget parent_instance;
  char *keys;
};

enum { KC_PROP_0, KC_PROP_KEYS, KC_N_PROPS };
static GParamSpec *kc_props[KC_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSKeyCombo, sigmaos_key_combo, GTK_TYPE_WIDGET)

/**
 * sigmaos_key_combo_split:
 * @combo: a combination ("Ctrl+Shift+S", "Ctrl++")
 *
 * Returns: (transfer full) (array zero-terminated=1): the keys, in order
 */
char **
sigmaos_key_combo_split (const char *combo)
{
  g_auto (GStrv) parts = g_strsplit (combo ? combo : "", "+", -1);
  GStrvBuilder *b = g_strv_builder_new ();
  guint n = g_strv_length (parts);
  for (guint i = 0; i < n; i++) {
    if (*parts[i]) {
      g_strv_builder_take (b, g_strstrip (g_strdup (parts[i])));
    } else if (i + 1 < n && !*parts[i + 1]) {
      g_strv_builder_add (b, "+");
      i++;
    }
  }
  char **out = g_strv_builder_end (b);
  g_strv_builder_unref (b);
  return out;
}

static void
combo_restyle (SigmaOSKeyCombo *self)
{
  GtkLayoutManager *lm = gtk_widget_get_layout_manager (GTK_WIDGET (self));
  gtk_box_layout_set_spacing (GTK_BOX_LAYOUT (lm), sigmaos_tokens ()->xxs);
}

static void
sigmaos_key_combo_init (SigmaOSKeyCombo *self)
{
  self->keys = g_strdup ("");
  combo_restyle (self);
  g_signal_connect_object (sigmaos_theme_get_default (), "restyle", G_CALLBACK (combo_restyle), self, G_CONNECT_SWAPPED);
}

static void
combo_dispose (GObject *o)
{
  sigmaos_widget_dispose_children (GTK_WIDGET (o));
  G_OBJECT_CLASS (sigmaos_key_combo_parent_class)->dispose (o);
}

static void
combo_finalize (GObject *o)
{
  g_free (SIGMAOS_KEY_COMBO (o)->keys);
  G_OBJECT_CLASS (sigmaos_key_combo_parent_class)->finalize (o);
}

static void
combo_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == KC_PROP_KEYS)
    sigmaos_key_combo_set_keys (SIGMAOS_KEY_COMBO (o), g_value_get_string (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
combo_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == KC_PROP_KEYS)
    g_value_set_string (v, SIGMAOS_KEY_COMBO (o)->keys);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_key_combo_class_init (SigmaOSKeyComboClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = combo_dispose;
  oc->finalize = combo_finalize;
  oc->set_property = combo_set_property;
  oc->get_property = combo_get_property;
  kc_props[KC_PROP_KEYS] = g_param_spec_string ("keys", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, KC_N_PROPS, kc_props);
  gtk_widget_class_set_layout_manager_type (wc, GTK_TYPE_BOX_LAYOUT);
  gtk_widget_class_set_css_name (wc, "sigmaos-key-combo");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_GROUP);
}

/**
 * sigmaos_key_combo_new:
 * @keys: (nullable): the combination ("Ctrl+Shift+P")
 *
 * Returns: (transfer floating): a key combination
 */
GtkWidget *
sigmaos_key_combo_new (const char *keys)
{
  return g_object_new (SIGMAOS_TYPE_KEY_COMBO, "keys", keys ? keys : "", NULL);
}

const char *
sigmaos_key_combo_get_keys (SigmaOSKeyCombo *self)
{
  return self->keys;
}

void
sigmaos_key_combo_set_keys (SigmaOSKeyCombo *self, const char *keys)
{
  if (!g_strcmp0 (self->keys, keys))
    return;
  g_free (self->keys);
  self->keys = g_strdup (keys ? keys : "");
  sigmaos_widget_dispose_children (GTK_WIDGET (self));
  g_auto (GStrv) parts = sigmaos_key_combo_split (self->keys);
  for (char **k = parts; *k; k++) {
    GtkWidget *cap = sigmaos_keycap_new (*k);
    gtk_widget_set_valign (cap, GTK_ALIGN_CENTER);
    gtk_widget_set_parent (cap, GTK_WIDGET (self));
  }
  gtk_accessible_update_property (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_PROPERTY_LABEL, self->keys, -1);
  g_object_notify_by_pspec (G_OBJECT (self), kc_props[KC_PROP_KEYS]);
}

/* ========================================================================= ShortcutSheet === */

/**
 * SigmaOSShortcutSheet:
 *
 * Keyboard shortcuts, grouped: each group is a section header over rows of an
 * #SigmaOSKeyCombo and what it does (`body`, foreground), the combos in a column as wide as the
 * group's widest, `xxl` before the descriptions, rows `md` apart. Groups fill
 * #SigmaOSShortcutSheet:columns columns left to right in turn, `panelGap × 2` apart, and stack
 * `panelGap` apart within a column. It is the sheet's content: put it on a card or in a dialog.
 */
typedef struct {
  char *title;
  GPtrArray *combos, *descriptions;
} SheetGroup;

struct _SigmaOSShortcutSheet {
  GtkWidget parent_instance;
  GPtrArray *groups;
  int columns;
};

enum { SS_PROP_0, SS_PROP_COLUMNS, SS_N_PROPS };
static GParamSpec *ss_props[SS_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSShortcutSheet, sigmaos_shortcut_sheet, GTK_TYPE_WIDGET)

static void
sheet_group_free (gpointer data)
{
  SheetGroup *g = data;
  g_free (g->title);
  g_ptr_array_unref (g->combos);
  g_ptr_array_unref (g->descriptions);
  g_free (g);
}

static void
sheet_rebuild (SigmaOSShortcutSheet *self)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  GtkWidget *w = GTK_WIDGET (self);
  sigmaos_widget_dispose_children (w);
  gtk_box_layout_set_spacing (GTK_BOX_LAYOUT (gtk_widget_get_layout_manager (w)), t->panel_gap * 2);
  int n = (int) self->groups->len;
  int columns = MAX (1, MIN (self->columns, n));
  for (int c = 0; c < columns; c++) {
    GtkWidget *column = gtk_box_new (GTK_ORIENTATION_VERTICAL, t->panel_gap);
    gtk_widget_set_valign (column, GTK_ALIGN_START);
    for (int i = c; i < n; i += MAX (1, self->columns)) {
      SheetGroup *g = g_ptr_array_index (self->groups, i);
      GtkWidget *group = gtk_box_new (GTK_ORIENTATION_VERTICAL, t->md);
      GtkWidget *header = sigmaos_section_header_new (g->title);
      gtk_widget_set_halign (header, GTK_ALIGN_START);
      gtk_box_append (GTK_BOX (group), header);
      GtkWidget *grid = gtk_grid_new ();
      gtk_grid_set_column_spacing (GTK_GRID (grid), t->xxl);
      gtk_grid_set_row_spacing (GTK_GRID (grid), t->md);
      gtk_widget_set_halign (grid, GTK_ALIGN_START);
      for (guint r = 0; r < g->combos->len; r++) {
        GtkWidget *combo = sigmaos_key_combo_new (g_ptr_array_index (g->combos, r));
        gtk_widget_set_halign (combo, GTK_ALIGN_START);
        gtk_widget_set_valign (combo, GTK_ALIGN_CENTER);
        gtk_grid_attach (GTK_GRID (grid), combo, 0, (int) r, 1, 1);
        GtkWidget *label = sigmaos_label_new (g_ptr_array_index (g->descriptions, r));
        gtk_widget_set_halign (label, GTK_ALIGN_START);
        gtk_widget_set_valign (label, GTK_ALIGN_CENTER);
        gtk_grid_attach (GTK_GRID (grid), label, 1, (int) r, 1, 1);
      }
      gtk_box_append (GTK_BOX (group), grid);
      gtk_box_append (GTK_BOX (column), group);
    }
    gtk_widget_set_parent (column, w);
  }
}

static void
sigmaos_shortcut_sheet_init (SigmaOSShortcutSheet *self)
{
  self->groups = g_ptr_array_new_with_free_func (sheet_group_free);
  self->columns = 2;
  sheet_rebuild (self);
  g_signal_connect_object (sigmaos_theme_get_default (), "restyle", G_CALLBACK (sheet_rebuild), self, G_CONNECT_SWAPPED);
}

static void
sheet_dispose (GObject *o)
{
  sigmaos_widget_dispose_children (GTK_WIDGET (o));
  G_OBJECT_CLASS (sigmaos_shortcut_sheet_parent_class)->dispose (o);
}

static void
sheet_finalize (GObject *o)
{
  g_ptr_array_unref (SIGMAOS_SHORTCUT_SHEET (o)->groups);
  G_OBJECT_CLASS (sigmaos_shortcut_sheet_parent_class)->finalize (o);
}

static void
sheet_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == SS_PROP_COLUMNS)
    sigmaos_shortcut_sheet_set_columns (SIGMAOS_SHORTCUT_SHEET (o), g_value_get_int (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sheet_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == SS_PROP_COLUMNS)
    g_value_set_int (v, SIGMAOS_SHORTCUT_SHEET (o)->columns);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_shortcut_sheet_class_init (SigmaOSShortcutSheetClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = sheet_dispose;
  oc->finalize = sheet_finalize;
  oc->set_property = sheet_set_property;
  oc->get_property = sheet_get_property;
  ss_props[SS_PROP_COLUMNS] = g_param_spec_int ("columns", NULL, NULL, 1, G_MAXINT, 2, G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, SS_N_PROPS, ss_props);
  gtk_widget_class_set_layout_manager_type (wc, GTK_TYPE_BOX_LAYOUT);
  gtk_widget_class_set_css_name (wc, "sigmaos-shortcut-sheet");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_GROUP);
}

/**
 * sigmaos_shortcut_sheet_new:
 *
 * Returns: (transfer floating): an empty sheet; add groups with
 *   sigmaos_shortcut_sheet_add_group() and their rows with sigmaos_shortcut_sheet_add_shortcut()
 */
GtkWidget *
sigmaos_shortcut_sheet_new (void)
{
  return g_object_new (SIGMAOS_TYPE_SHORTCUT_SHEET, NULL);
}

/**
 * sigmaos_shortcut_sheet_add_group:
 * @self: the sheet
 * @title: the group's header
 *
 * Starts a group; sigmaos_shortcut_sheet_add_shortcut() adds rows to the newest group.
 */
void
sigmaos_shortcut_sheet_add_group (SigmaOSShortcutSheet *self, const char *title)
{
  SheetGroup *g = g_new0 (SheetGroup, 1);
  g->title = g_strdup (title ? title : "");
  g->combos = g_ptr_array_new_with_free_func (g_free);
  g->descriptions = g_ptr_array_new_with_free_func (g_free);
  g_ptr_array_add (self->groups, g);
  sheet_rebuild (self);
}

/**
 * sigmaos_shortcut_sheet_add_shortcut:
 * @self: the sheet
 * @combo: the combination ("Ctrl+S")
 * @description: what it does
 *
 * Adds a row to the newest group (a group with no title when there is none yet).
 */
void
sigmaos_shortcut_sheet_add_shortcut (SigmaOSShortcutSheet *self, const char *combo, const char *description)
{
  if (self->groups->len == 0)
    sigmaos_shortcut_sheet_add_group (self, "");
  SheetGroup *g = g_ptr_array_index (self->groups, self->groups->len - 1);
  g_ptr_array_add (g->combos, g_strdup (combo ? combo : ""));
  g_ptr_array_add (g->descriptions, g_strdup (description ? description : ""));
  sheet_rebuild (self);
}

void
sigmaos_shortcut_sheet_remove_all (SigmaOSShortcutSheet *self)
{
  g_ptr_array_set_size (self->groups, 0);
  sheet_rebuild (self);
}

int
sigmaos_shortcut_sheet_get_columns (SigmaOSShortcutSheet *self)
{
  return self->columns;
}

void
sigmaos_shortcut_sheet_set_columns (SigmaOSShortcutSheet *self, int columns)
{
  columns = MAX (1, columns);
  if (self->columns == columns)
    return;
  self->columns = columns;
  sheet_rebuild (self);
  g_object_notify_by_pspec (G_OBJECT (self), ss_props[SS_PROP_COLUMNS]);
}

/* ====================================================================== ToolbarSeparator === */

/**
 * SigmaOSToolbarSeparator:
 *
 * The vertical rule between groups in a toolbar: 1 px in `track`, `space(16)` tall, `sm` clear
 * on each side.
 */
struct _SigmaOSToolbarSeparator {
  GtkWidget parent_instance;
};

G_DEFINE_FINAL_TYPE (SigmaOSToolbarSeparator, sigmaos_toolbar_separator, GTK_TYPE_WIDGET)

static void
tsep_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  *min = *nat = o == GTK_ORIENTATION_HORIZONTAL ? sigmaos_tokens ()->sm * 2 + 1 : sigmaos_space (16);
}

static void
tsep_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  gtk_snapshot_append_color (s, &p->track, &GRAPHENE_RECT_INIT (p->sm, 0, 1, gtk_widget_get_height (w)));
}

static void
sigmaos_toolbar_separator_init (SigmaOSToolbarSeparator *self)
{
  sigmaos_widget_follow (GTK_WIDGET (self));
  gtk_widget_set_valign (GTK_WIDGET (self), GTK_ALIGN_CENTER);
}

static void
sigmaos_toolbar_separator_class_init (SigmaOSToolbarSeparatorClass *klass)
{
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  wc->measure = tsep_measure;
  wc->snapshot = tsep_snapshot;
  gtk_widget_class_set_css_name (wc, "sigmaos-toolbar-separator");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_SEPARATOR);
}

/**
 * sigmaos_toolbar_separator_new:
 *
 * Returns: (transfer floating): a toolbar rule
 */
GtkWidget *
sigmaos_toolbar_separator_new (void)
{
  return g_object_new (SIGMAOS_TYPE_TOOLBAR_SEPARATOR, NULL);
}

/* =============================================================================== Toolbar === */

/**
 * SigmaOSToolbar:
 *
 * An app toolbar: buttons in three slots (leading at the left, center centered on the whole
 * bar, trailing at the right), items `xxs` apart and vertically centered, groups split by
 * #SigmaOSToolbarSeparator rules, an optional overflow "…" icon button after the trailing slot
 * (::overflow-triggered), `sm` inside its edges, and a 1 px `track` rule along the bottom when
 * #SigmaOSToolbar:divided. Builder children go to the leading slot; `<child type="center">` and
 * `<child type="trailing">` to the others.
 */
struct _SigmaOSToolbar {
  GtkWidget parent_instance;
  GtkWidget *leading, *center, *end, *trailing, *more;
  gboolean overflow, overflow_cursor, divided;
};

enum { TB_PROP_0, TB_PROP_OVERFLOW, TB_PROP_OVERFLOW_CURSOR, TB_PROP_DIVIDED, TB_N_PROPS };
static GParamSpec *tb_props[TB_N_PROPS];
enum { TB_OVERFLOW_TRIGGERED, TB_N_SIGNALS };
static guint tb_signals[TB_N_SIGNALS];

static void toolbar_buildable_init (GtkBuildableIface *iface);
G_DEFINE_FINAL_TYPE_WITH_CODE (SigmaOSToolbar, sigmaos_toolbar, GTK_TYPE_WIDGET,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, toolbar_buildable_init))

static void
toolbar_restyle (SigmaOSToolbar *self)
{
  int xxs = sigmaos_tokens ()->xxs;
  gtk_box_set_spacing (GTK_BOX (self->leading), xxs);
  gtk_box_set_spacing (GTK_BOX (self->center), xxs);
  gtk_box_set_spacing (GTK_BOX (self->end), xxs);
  gtk_box_set_spacing (GTK_BOX (self->trailing), xxs);
}

static void
toolbar_sizes (SigmaOSToolbar *self, int w[3], int h[3])
{
  GtkWidget *slots[3] = { self->leading, self->center, self->end };
  for (int i = 0; i < 3; i++) {
    gtk_widget_measure (slots[i], GTK_ORIENTATION_HORIZONTAL, -1, NULL, &w[i], NULL, NULL);
    gtk_widget_measure (slots[i], GTK_ORIENTATION_VERTICAL, -1, NULL, &h[i], NULL, NULL);
  }
}

static void
toolbar_measure (GtkWidget *wd, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (wd);
  const SigmaOSTokens *t = sigmaos_tokens ();
  int w[3], h[3];
  toolbar_sizes (self, w, h);
  if (o == GTK_ORIENTATION_HORIZONTAL) {
    *nat = w[0] + w[1] + w[2] + t->sm * 2 + t->huge * 2;
    *min = w[0] + w[1] + w[2] + t->sm * 2;
  } else {
    *min = *nat = MAX (h[0], MAX (h[1], h[2])) + t->sm * 2 + (self->divided ? 1 : 0);
  }
}

static void
toolbar_allocate (GtkWidget *wd, int width, int height, int baseline)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (wd);
  const SigmaOSTokens *t = sigmaos_tokens ();
  int w[3], h[3];
  toolbar_sizes (self, w, h);
  int pad = t->sm, content = MAX (h[0], MAX (h[1], h[2]));
  gboolean rtl = gtk_widget_get_direction (wd) == GTK_TEXT_DIR_RTL;
  int x[3] = { pad, (int) lround ((width - w[1]) / 2.0), width - pad - w[2] };
  if (rtl) {
    x[0] = width - pad - w[0];
    x[2] = pad;
  }
  GtkWidget *slots[3] = { self->leading, self->center, self->end };
  for (int i = 0; i < 3; i++) {
    GtkAllocation a = { x[i], pad + (int) lround ((content - h[i]) / 2.0), w[i], h[i] };
    gtk_widget_size_allocate (slots[i], &a, -1);
  }
}

static void
toolbar_snapshot (GtkWidget *wd, GtkSnapshot *s)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (wd);
  const SigmaOSTokens *p = sigmaos_paint ();
  if (self->divided)
    gtk_snapshot_append_color (s, &p->track, &GRAPHENE_RECT_INIT (0, gtk_widget_get_height (wd) - 1, gtk_widget_get_width (wd), 1));
  GTK_WIDGET_CLASS (sigmaos_toolbar_parent_class)->snapshot (wd, s);
}

static void
toolbar_more_clicked (GtkWidget *b, SigmaOSToolbar *self)
{
  g_signal_emit (self, tb_signals[TB_OVERFLOW_TRIGGERED], 0);
}

static GtkWidget *
toolbar_box (void)
{
  return gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
}

static void
sigmaos_toolbar_init (SigmaOSToolbar *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->divided = TRUE;
  self->leading = toolbar_box ();
  self->center = toolbar_box ();
  self->end = toolbar_box ();
  self->trailing = toolbar_box ();
  gtk_widget_set_parent (self->leading, w);
  gtk_widget_set_parent (self->center, w);
  gtk_widget_set_parent (self->end, w);
  gtk_box_append (GTK_BOX (self->end), self->trailing);
  self->more = sigmaos_icon_button_new ("\xef\x85\x81"); /* U+F141 */
  gtk_widget_set_valign (self->more, GTK_ALIGN_CENTER);
  gtk_widget_set_visible (self->more, FALSE);
  g_signal_connect (self->more, "clicked", G_CALLBACK (toolbar_more_clicked), self);
  gtk_box_append (GTK_BOX (self->end), self->more);
  toolbar_restyle (self);
  g_signal_connect_object (sigmaos_theme_get_default (), "restyle", G_CALLBACK (toolbar_restyle), self, G_CONNECT_SWAPPED);
  sigmaos_widget_follow (w);
}

static void
toolbar_dispose (GObject *o)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (o);
  g_clear_pointer (&self->leading, gtk_widget_unparent);
  g_clear_pointer (&self->center, gtk_widget_unparent);
  g_clear_pointer (&self->end, gtk_widget_unparent);
  self->trailing = self->more = NULL;
  G_OBJECT_CLASS (sigmaos_toolbar_parent_class)->dispose (o);
}

static void
toolbar_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (o);
  switch (id) {
  case TB_PROP_OVERFLOW: sigmaos_toolbar_set_overflow (self, g_value_get_boolean (v)); break;
  case TB_PROP_OVERFLOW_CURSOR: sigmaos_toolbar_set_overflow_cursor (self, g_value_get_boolean (v)); break;
  case TB_PROP_DIVIDED: sigmaos_toolbar_set_divided (self, g_value_get_boolean (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
toolbar_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (o);
  switch (id) {
  case TB_PROP_OVERFLOW: g_value_set_boolean (v, self->overflow); break;
  case TB_PROP_OVERFLOW_CURSOR: g_value_set_boolean (v, self->overflow_cursor); break;
  case TB_PROP_DIVIDED: g_value_set_boolean (v, self->divided); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static GtkBuildableIface *toolbar_parent_buildable;

static void
toolbar_add_child (GtkBuildable *b, GtkBuilder *builder, GObject *child, const char *type)
{
  SigmaOSToolbar *self = SIGMAOS_TOOLBAR (b);
  if (!GTK_IS_WIDGET (child))
    toolbar_parent_buildable->add_child (b, builder, child, type);
  else if (!g_strcmp0 (type, "center"))
    sigmaos_toolbar_append_center (self, GTK_WIDGET (child));
  else if (!g_strcmp0 (type, "trailing"))
    sigmaos_toolbar_append_trailing (self, GTK_WIDGET (child));
  else
    sigmaos_toolbar_append_leading (self, GTK_WIDGET (child));
}

static void
toolbar_buildable_init (GtkBuildableIface *iface)
{
  toolbar_parent_buildable = g_type_interface_peek_parent (iface);
  iface->add_child = toolbar_add_child;
}

static void
sigmaos_toolbar_class_init (SigmaOSToolbarClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = toolbar_dispose;
  oc->set_property = toolbar_set_property;
  oc->get_property = toolbar_get_property;
  wc->measure = toolbar_measure;
  wc->size_allocate = toolbar_allocate;
  wc->snapshot = toolbar_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSToolbar:overflow:
   *
   * Show the overflow "…" icon button after the trailing slot.
   */
  tb_props[TB_PROP_OVERFLOW] = g_param_spec_boolean ("overflow", NULL, NULL, FALSE, f);
  /**
   * SigmaOSToolbar:overflow-cursor:
   *
   * Force the cursor look on the overflow button (Qt's overflowHasCursor).
   */
  tb_props[TB_PROP_OVERFLOW_CURSOR] = g_param_spec_boolean ("overflow-cursor", NULL, NULL, FALSE, f);
  /**
   * SigmaOSToolbar:divided:
   *
   * The 1 px `track` rule along the bottom.
   */
  tb_props[TB_PROP_DIVIDED] = g_param_spec_boolean ("divided", NULL, NULL, TRUE, f);
  g_object_class_install_properties (oc, TB_N_PROPS, tb_props);
  /**
   * SigmaOSToolbar::overflow-triggered:
   *
   * The overflow button was clicked (or Return/Space on it).
   */
  tb_signals[TB_OVERFLOW_TRIGGERED] = g_signal_new ("overflow-triggered", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0,
                                                    NULL, NULL, NULL, G_TYPE_NONE, 0);
  gtk_widget_class_set_css_name (wc, "sigmaos-toolbar");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TOOLBAR);
}

/**
 * sigmaos_toolbar_new:
 *
 * Returns: (transfer floating): an empty toolbar
 */
GtkWidget *
sigmaos_toolbar_new (void)
{
  return g_object_new (SIGMAOS_TYPE_TOOLBAR, NULL);
}

static void
toolbar_append (GtkWidget *box, GtkWidget *child)
{
  gtk_widget_set_valign (child, GTK_ALIGN_CENTER);
  gtk_box_append (GTK_BOX (box), child);
}

/**
 * sigmaos_toolbar_append_leading:
 * @self: the toolbar
 * @child: (transfer floating): an item for the left slot
 */
void
sigmaos_toolbar_append_leading (SigmaOSToolbar *self, GtkWidget *child)
{
  toolbar_append (self->leading, child);
}

/**
 * sigmaos_toolbar_append_center:
 * @self: the toolbar
 * @child: (transfer floating): an item for the slot centered on the bar
 */
void
sigmaos_toolbar_append_center (SigmaOSToolbar *self, GtkWidget *child)
{
  toolbar_append (self->center, child);
}

/**
 * sigmaos_toolbar_append_trailing:
 * @self: the toolbar
 * @child: (transfer floating): an item for the right slot
 */
void
sigmaos_toolbar_append_trailing (SigmaOSToolbar *self, GtkWidget *child)
{
  toolbar_append (self->trailing, child);
}

/**
 * sigmaos_toolbar_append_separator:
 * @self: the toolbar
 *
 * Adds an #SigmaOSToolbarSeparator to the leading slot.
 */
void
sigmaos_toolbar_append_separator (SigmaOSToolbar *self)
{
  toolbar_append (self->leading, sigmaos_toolbar_separator_new ());
}

/**
 * sigmaos_toolbar_remove:
 * @self: the toolbar
 * @child: an item in any slot
 */
void
sigmaos_toolbar_remove (SigmaOSToolbar *self, GtkWidget *child)
{
  GtkWidget *parent = gtk_widget_get_parent (child);
  if (parent == self->leading || parent == self->center || parent == self->trailing)
    gtk_box_remove (GTK_BOX (parent), child);
}

gboolean
sigmaos_toolbar_get_overflow (SigmaOSToolbar *self)
{
  return self->overflow;
}

void
sigmaos_toolbar_set_overflow (SigmaOSToolbar *self, gboolean overflow)
{
  if (self->overflow == !!overflow)
    return;
  self->overflow = !!overflow;
  gtk_widget_set_visible (self->more, self->overflow);
  g_object_notify_by_pspec (G_OBJECT (self), tb_props[TB_PROP_OVERFLOW]);
}

gboolean
sigmaos_toolbar_get_overflow_cursor (SigmaOSToolbar *self)
{
  return self->overflow_cursor;
}

void
sigmaos_toolbar_set_overflow_cursor (SigmaOSToolbar *self, gboolean cursor)
{
  if (self->overflow_cursor == !!cursor)
    return;
  self->overflow_cursor = !!cursor;
  sigmaos_icon_button_set_cursor (SIGMAOS_ICON_BUTTON (self->more), self->overflow_cursor);
  g_object_notify_by_pspec (G_OBJECT (self), tb_props[TB_PROP_OVERFLOW_CURSOR]);
}

SIGMAOS_BOOL_ACCESSORS (SigmaOSToolbar, toolbar, divided, tb_props, TB_PROP_DIVIDED, TRUE)

/**
 * sigmaos_toolbar_get_overflow_button:
 * @self: the toolbar
 *
 * Returns: (transfer none): the overflow "…" button (to anchor a menu to)
 */
GtkWidget *
sigmaos_toolbar_get_overflow_button (SigmaOSToolbar *self)
{
  return self->more;
}

/* ================================================================================== Tabs === */

/**
 * SigmaOSTabs:
 *
 * Text tabs `xxs` apart over a 1 px `track` rule the full width of the control. Each tab is
 * `⌈label⌉ + 2 × controlPaddingX` wide and `line(body) + 2 × controlPaddingY` tall, with small
 * corners. The selected tab is bold in the selected text color, with an `xxs` accent underline
 * that slides between tabs (motion.press, easeOut). A tab under the pointer, the keyboard cursor
 * (#SigmaOSTabs:cursor-index) or the focus takes the hover fill and full foreground; the rest are
 * dim. For a small choice inside a form, use #SigmaOSButtonGroup.
 *
 * Keyboard (focusable): Left/Right or h/l move the selection, Home/End jump. Choosing sets
 * #SigmaOSTabs:current-index and emits ::activated.
 */
struct _SigmaOSTabs {
  GtkWidget parent_instance;
  GPtrArray *labels;
  int current, cursor, hover;
  SigmaOSNavSlide underline;
};

enum { TA_PROP_0, TA_PROP_CURRENT_INDEX, TA_PROP_CURSOR_INDEX, TA_N_PROPS };
static GParamSpec *ta_props[TA_N_PROPS];
enum { TA_ACTIVATED, TA_N_SIGNALS };
static guint ta_signals[TA_N_SIGNALS];

G_DEFINE_FINAL_TYPE (SigmaOSTabs, sigmaos_tabs, GTK_TYPE_WIDGET)

static int
tab_width (SigmaOSTabs *self, int i)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  return sigmaos_nav_text_width (GTK_WIDGET (self), g_ptr_array_index (self->labels, i), t->body, i == self->current)
         + t->control_padding_x * 2;
}

/* The tabs' left edges and widths, mirrored in RTL. */
static void
tabs_geometry (SigmaOSTabs *self, int *x, int *w)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  gboolean rtl = gtk_widget_get_direction (GTK_WIDGET (self)) == GTK_TEXT_DIR_RTL;
  int W = gtk_widget_get_width (GTK_WIDGET (self)), at = 0;
  for (guint i = 0; i < self->labels->len; i++) {
    w[i] = tab_width (self, (int) i);
    x[i] = rtl ? W - at - w[i] : at;
    at += w[i] + t->xxs;
  }
}

static int
tabs_height (void)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  return sigmaos_line_height (t->body) + t->control_padding_y * 2;
}

static int
tabs_index_at (SigmaOSTabs *self, double px, double py)
{
  int n = (int) self->labels->len;
  if (n == 0 || py < 0 || py >= tabs_height ())
    return -1;
  int *x = g_newa (int, n), *w = g_newa (int, n);
  tabs_geometry (self, x, w);
  for (int i = 0; i < n; i++)
    if (px >= x[i] && px < x[i] + w[i])
      return i;
  return -1;
}

static void
tabs_measure (GtkWidget *wd, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSTabs *self = SIGMAOS_TABS (wd);
  if (o == GTK_ORIENTATION_VERTICAL) {
    *min = *nat = tabs_height ();
    return;
  }
  int sum = 0;
  for (guint i = 0; i < self->labels->len; i++)
    sum += tab_width (self, (int) i) + (i ? sigmaos_tokens ()->xxs : 0);
  *min = *nat = sum;
}

static void
tabs_snapshot (GtkWidget *wd, GtkSnapshot *s)
{
  SigmaOSTabs *self = SIGMAOS_TABS (wd);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (wd), H = gtk_widget_get_height (wd);
  int n = (int) self->labels->len;
  gtk_snapshot_append_color (s, &p->track, &GRAPHENE_RECT_INIT (0, H - 1, W, 1));
  if (n == 0)
    return;
  int *x = g_newa (int, n), *w = g_newa (int, n);
  tabs_geometry (self, x, w);
  int th = tabs_height (), line = sigmaos_line_height (p->body);
  gboolean focus = sigmaos_widget_focus_shown (wd), pressed = sigmaos_widget_pressed (wd);
  for (int i = 0; i < n; i++) {
    gboolean selected = i == self->current;
    gboolean hot = i == self->hover || i == self->cursor || (focus && selected);
    graphene_rect_t r = GRAPHENE_RECT_INIT (x[i], 0, w[i], th);
    if (pressed && i == self->hover)
      sigmaos_draw_fill (s, &r, MIN (4, p->radius), &p->pressed);
    else if (hot)
      sigmaos_draw_fill (s, &r, MIN (4, p->radius), &p->hover.fill);
    g_autoptr (PangoLayout) l = sigmaos_layout (wd, g_ptr_array_index (self->labels, i), p->body, selected);
    float tw = (float) sigmaos_nav_text_advance (wd, g_ptr_array_index (self->labels, i), p->body, selected);
    const GdkRGBA *c = selected ? &p->selected.text : hot ? &p->foreground : &p->text_dim;
    sigmaos_draw_layout (s, l, x[i] + sigmaos_nav_center (w[i], tw), sigmaos_nav_center (th, line), c);
  }
  if (self->current >= 0 && self->current < n) {
    /* The underline, between the tabs it slides from and to. */
    double v = CLAMP (self->underline.set ? self->underline.value : self->current, 0, n - 1);
    int a = (int) floor (v), b = MIN (n - 1, a + 1);
    double f = v - a;
    float ux = x[a] + (x[b] - x[a]) * f, uw = w[a] + (w[b] - w[a]) * f;
    gtk_snapshot_append_color (s, &p->accent, &GRAPHENE_RECT_INIT (ux, H - p->xxs, uw, p->xxs));
  }
}

static void
tabs_motion (GtkEventControllerMotion *c, double x, double y, SigmaOSTabs *self)
{
  int i = tabs_index_at (self, x, y);
  if (i != self->hover) {
    self->hover = i;
    gtk_widget_queue_draw (GTK_WIDGET (self));
  }
}

static void
tabs_leave (GtkEventControllerMotion *c, SigmaOSTabs *self)
{
  self->hover = -1;
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

static void
tabs_clicked (GtkWidget *w, guint button, double x, double y)
{
  SigmaOSTabs *self = SIGMAOS_TABS (w);
  int i = tabs_index_at (self, x, y);
  if (button != GDK_BUTTON_PRIMARY || i < 0)
    return;
  gtk_widget_grab_focus (w);
  sigmaos_tabs_select (self, i);
}

static gboolean
tabs_key (GtkWidget *w, guint keyval, GdkModifierType state)
{
  SigmaOSTabs *self = SIGMAOS_TABS (w);
  guint k = sigmaos_reading_key (w, keyval, TRUE);
  if (k == GDK_KEY_Left || k == GDK_KEY_KP_Left)
    sigmaos_tabs_select (self, self->current - 1);
  else if (k == GDK_KEY_Right || k == GDK_KEY_KP_Right)
    sigmaos_tabs_select (self, self->current + 1);
  else if (k == GDK_KEY_Home || k == GDK_KEY_KP_Home)
    sigmaos_tabs_select (self, 0);
  else if (k == GDK_KEY_End || k == GDK_KEY_KP_End)
    sigmaos_tabs_select (self, (int) self->labels->len - 1);
  else
    return FALSE;
  return TRUE;
}

static void
tabs_map (GtkWidget *w)
{
  SigmaOSTabs *self = SIGMAOS_TABS (w);
  GTK_WIDGET_CLASS (sigmaos_tabs_parent_class)->map (w);
  self->underline.set = FALSE;
  sigmaos_nav_slide (w, &self->underline, self->current);
}

static void
sigmaos_tabs_init (SigmaOSTabs *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->labels = g_ptr_array_new_with_free_func (g_free);
  self->cursor = -1;
  self->hover = -1;
  gtk_widget_set_focusable (w, TRUE);
  gtk_widget_set_focus_on_click (w, FALSE);
  sigmaos_widget_follow (w);
  sigmaos_widget_add_click (w, tabs_clicked);
  sigmaos_widget_add_keys (w, tabs_key);
  GtkEventController *motion = gtk_event_controller_motion_new ();
  g_signal_connect (motion, "enter", G_CALLBACK (tabs_motion), self);
  g_signal_connect (motion, "motion", G_CALLBACK (tabs_motion), self);
  g_signal_connect (motion, "leave", G_CALLBACK (tabs_leave), self);
  gtk_widget_add_controller (w, motion);
}

static void
tabs_dispose (GObject *o)
{
  SigmaOSTabs *self = SIGMAOS_TABS (o);
  sigmaos_nav_slide_stop (GTK_WIDGET (o), &self->underline);
  G_OBJECT_CLASS (sigmaos_tabs_parent_class)->dispose (o);
}

static void
tabs_finalize (GObject *o)
{
  g_ptr_array_unref (SIGMAOS_TABS (o)->labels);
  G_OBJECT_CLASS (sigmaos_tabs_parent_class)->finalize (o);
}

static void
tabs_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSTabs *self = SIGMAOS_TABS (o);
  switch (id) {
  case TA_PROP_CURRENT_INDEX: sigmaos_tabs_set_current_index (self, g_value_get_int (v)); break;
  case TA_PROP_CURSOR_INDEX: sigmaos_tabs_set_cursor_index (self, g_value_get_int (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
tabs_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSTabs *self = SIGMAOS_TABS (o);
  switch (id) {
  case TA_PROP_CURRENT_INDEX: g_value_set_int (v, self->current); break;
  case TA_PROP_CURSOR_INDEX: g_value_set_int (v, self->cursor); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_tabs_class_init (SigmaOSTabsClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = tabs_dispose;
  oc->finalize = tabs_finalize;
  oc->set_property = tabs_set_property;
  oc->get_property = tabs_get_property;
  wc->measure = tabs_measure;
  wc->snapshot = tabs_snapshot;
  wc->map = tabs_map;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSTabs:current-index:
   *
   * The selected tab.
   */
  ta_props[TA_PROP_CURRENT_INDEX] = g_param_spec_int ("current-index", NULL, NULL, -1, G_MAXINT, 0, f);
  /**
   * SigmaOSTabs:cursor-index:
   *
   * The tab a panel's keyboard cursor is on (the hover look), or -1.
   */
  ta_props[TA_PROP_CURSOR_INDEX] = g_param_spec_int ("cursor-index", NULL, NULL, -1, G_MAXINT, -1, f);
  g_object_class_install_properties (oc, TA_N_PROPS, ta_props);
  /**
   * SigmaOSTabs::activated:
   * @self: the tabs
   * @index: the tab chosen
   *
   * A click or a key chose another tab.
   */
  ta_signals[TA_ACTIVATED] = g_signal_new ("activated", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
                                           NULL, G_TYPE_NONE, 1, G_TYPE_INT);
  gtk_widget_class_set_css_name (wc, "sigmaos-tabs");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TAB_LIST);
}

/**
 * sigmaos_tabs_new:
 * @labels: (nullable) (array zero-terminated=1): the tabs' labels
 *
 * Returns: (transfer floating): tabs, the first selected
 */
GtkWidget *
sigmaos_tabs_new (const char *const *labels)
{
  SigmaOSTabs *self = g_object_new (SIGMAOS_TYPE_TABS, NULL);
  for (const char *const *l = labels; l && *l; l++)
    sigmaos_tabs_append (self, *l);
  return GTK_WIDGET (self);
}

void
sigmaos_tabs_append (SigmaOSTabs *self, const char *label)
{
  g_ptr_array_add (self->labels, g_strdup (label ? label : ""));
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

void
sigmaos_tabs_remove_all (SigmaOSTabs *self)
{
  g_ptr_array_set_size (self->labels, 0);
  self->hover = -1;
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

guint
sigmaos_tabs_get_n_tabs (SigmaOSTabs *self)
{
  return self->labels->len;
}

/**
 * sigmaos_tabs_get_label:
 * @self: the tabs
 * @index: a tab
 *
 * Returns: (nullable): its label
 */
const char *
sigmaos_tabs_get_label (SigmaOSTabs *self, guint index)
{
  return index < self->labels->len ? g_ptr_array_index (self->labels, index) : NULL;
}

int
sigmaos_tabs_get_current_index (SigmaOSTabs *self)
{
  return self->current;
}

void
sigmaos_tabs_set_current_index (SigmaOSTabs *self, int index)
{
  if (self->current == index)
    return;
  self->current = index;
  sigmaos_nav_slide (GTK_WIDGET (self), &self->underline, MAX (0, index));
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), ta_props[TA_PROP_CURRENT_INDEX]);
}

int
sigmaos_tabs_get_cursor_index (SigmaOSTabs *self)
{
  return self->cursor;
}

void
sigmaos_tabs_set_cursor_index (SigmaOSTabs *self, int index)
{
  if (self->cursor == index)
    return;
  self->cursor = index;
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), ta_props[TA_PROP_CURSOR_INDEX]);
}

/**
 * sigmaos_tabs_select:
 * @self: the tabs
 * @index: a tab (clamped to the tabs)
 *
 * Chooses a tab as a click does: sets #SigmaOSTabs:current-index and emits ::activated when it
 * changed.
 */
void
sigmaos_tabs_select (SigmaOSTabs *self, int index)
{
  int n = (int) self->labels->len;
  if (n == 0)
    return;
  index = CLAMP (index, 0, n - 1);
  if (index == self->current)
    return;
  sigmaos_tabs_set_current_index (self, index);
  g_signal_emit (self, ta_signals[TA_ACTIVATED], 0, index);
}

/* ============================================================================== IconRail === */

/**
 * SigmaOSIconRail:
 *
 * A vertical rail of icon tabs, as an app's side-panel switcher: square items
 * `controlHeight + 2 × sm` on a side, `sm` apart and `sm` inside the rail, glyphs `iconLarge`
 * centered by ink, `radius` corners, a 1 px `track` rule down the trailing edge. The selected
 * glyph is the accent, with an accent bar (`xxs` × `iconLarge`) at the leading edge that slides
 * between items. Under the pointer, the keyboard cursor (#SigmaOSIconRail:cursor-index) or the
 * focus an item takes the hover fill; the rest are dim.
 *
 * Keyboard (focusable): Up/Down or k/j move the selection, Home/End jump. Choosing sets
 * #SigmaOSIconRail:current-index and emits ::activated.
 */
struct _SigmaOSIconRail {
  GtkWidget parent_instance;
  GPtrArray *glyphs, *labels;
  int current, cursor, hover;
  SigmaOSNavSlide bar;
};

enum { IR_PROP_0, IR_PROP_CURRENT_INDEX, IR_PROP_CURSOR_INDEX, IR_PROP_ITEM_SIZE, IR_N_PROPS };
static GParamSpec *ir_props[IR_N_PROPS];
enum { IR_ACTIVATED, IR_N_SIGNALS };
static guint ir_signals[IR_N_SIGNALS];

G_DEFINE_FINAL_TYPE (SigmaOSIconRail, sigmaos_icon_rail, GTK_TYPE_WIDGET)

int
sigmaos_icon_rail_get_item_size (SigmaOSIconRail *self)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  return t->control_height + t->sm * 2;
}

static int
rail_item_y (SigmaOSIconRail *self, int i)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  return t->sm + i * (sigmaos_icon_rail_get_item_size (self) + t->sm);
}

static int
rail_index_at (SigmaOSIconRail *self, double px, double py)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  int item = sigmaos_icon_rail_get_item_size (self);
  gboolean rtl = gtk_widget_get_direction (GTK_WIDGET (self)) == GTK_TEXT_DIR_RTL;
  int x0 = rtl ? gtk_widget_get_width (GTK_WIDGET (self)) - t->sm - item : t->sm;
  if (px < x0 || px >= x0 + item || py < t->sm)
    return -1;
  int i = (int) ((py - t->sm) / (item + t->sm));
  if (i >= (int) self->glyphs->len || py >= rail_item_y (self, i) + item)
    return -1;
  return i;
}

static void
rail_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  int item = sigmaos_icon_rail_get_item_size (self), n = (int) self->glyphs->len;
  if (o == GTK_ORIENTATION_HORIZONTAL)
    *min = *nat = item + t->sm * 2 + 1;
  else
    *min = *nat = n * item + MAX (0, n - 1) * t->sm + t->sm * 2;
}

static void
rail_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  gboolean rtl = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL;
  int item = sigmaos_icon_rail_get_item_size (self), n = (int) self->glyphs->len;
  float x0 = rtl ? W - p->sm - item : p->sm;
  gtk_snapshot_append_color (s, &p->track, &GRAPHENE_RECT_INIT (rtl ? 0 : W - 1, 0, 1, H));
  gboolean focus = sigmaos_widget_focus_shown (w), pressed = sigmaos_widget_pressed (w);
  for (int i = 0; i < n; i++) {
    gboolean selected = i == self->current;
    gboolean hot = i == self->hover || i == self->cursor || (focus && selected);
    graphene_rect_t r = GRAPHENE_RECT_INIT (x0, rail_item_y (self, i), item, item);
    if (pressed && i == self->hover)
      sigmaos_draw_fill (s, &r, p->radius, &p->pressed);
    else if (hot)
      sigmaos_draw_fill (s, &r, p->radius, &p->hover.fill);
    const GdkRGBA *c = selected ? &p->accent : hot ? &p->foreground : &p->text_dim;
    sigmaos_nav_draw_glyph (w, s, g_ptr_array_index (self->glyphs, i), p->icon_large, r.origin.x, r.origin.y, item, item, c);
  }
  if (self->current >= 0 && self->current < n) {
    double v = self->bar.set ? self->bar.value : self->current;
    float y = p->sm + v * (item + p->sm) + roundf ((item - p->icon_large) / 2.0f);
    sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (rtl ? W - p->xxs : 0, y, p->xxs, p->icon_large), MIN (1, p->radius), &p->accent);
  }
}

static void
rail_motion (GtkEventControllerMotion *c, double x, double y, SigmaOSIconRail *self)
{
  int i = rail_index_at (self, x, y);
  if (i != self->hover) {
    self->hover = i;
    gtk_widget_queue_draw (GTK_WIDGET (self));
  }
}

static void
rail_leave (GtkEventControllerMotion *c, SigmaOSIconRail *self)
{
  self->hover = -1;
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

static void
rail_clicked (GtkWidget *w, guint button, double x, double y)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (w);
  int i = rail_index_at (self, x, y);
  if (button != GDK_BUTTON_PRIMARY || i < 0)
    return;
  gtk_widget_grab_focus (w);
  sigmaos_icon_rail_select (self, i);
}

static gboolean
rail_key (GtkWidget *w, guint keyval, GdkModifierType state)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (w);
  if (keyval == GDK_KEY_Up || keyval == GDK_KEY_KP_Up || keyval == GDK_KEY_k)
    sigmaos_icon_rail_select (self, self->current - 1);
  else if (keyval == GDK_KEY_Down || keyval == GDK_KEY_KP_Down || keyval == GDK_KEY_j)
    sigmaos_icon_rail_select (self, self->current + 1);
  else if (keyval == GDK_KEY_Home || keyval == GDK_KEY_KP_Home)
    sigmaos_icon_rail_select (self, 0);
  else if (keyval == GDK_KEY_End || keyval == GDK_KEY_KP_End)
    sigmaos_icon_rail_select (self, (int) self->glyphs->len - 1);
  else
    return FALSE;
  return TRUE;
}

static void
rail_map (GtkWidget *w)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (w);
  GTK_WIDGET_CLASS (sigmaos_icon_rail_parent_class)->map (w);
  self->bar.set = FALSE;
  sigmaos_nav_slide (w, &self->bar, self->current);
}

static void
sigmaos_icon_rail_init (SigmaOSIconRail *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->glyphs = g_ptr_array_new_with_free_func (g_free);
  self->labels = g_ptr_array_new_with_free_func (g_free);
  self->cursor = -1;
  self->hover = -1;
  gtk_widget_set_focusable (w, TRUE);
  gtk_widget_set_focus_on_click (w, FALSE);
  sigmaos_widget_follow (w);
  sigmaos_widget_add_click (w, rail_clicked);
  sigmaos_widget_add_keys (w, rail_key);
  GtkEventController *motion = gtk_event_controller_motion_new ();
  g_signal_connect (motion, "enter", G_CALLBACK (rail_motion), self);
  g_signal_connect (motion, "motion", G_CALLBACK (rail_motion), self);
  g_signal_connect (motion, "leave", G_CALLBACK (rail_leave), self);
  gtk_widget_add_controller (w, motion);
}

static void
rail_dispose (GObject *o)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (o);
  sigmaos_nav_slide_stop (GTK_WIDGET (o), &self->bar);
  G_OBJECT_CLASS (sigmaos_icon_rail_parent_class)->dispose (o);
}

static void
rail_finalize (GObject *o)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (o);
  g_ptr_array_unref (self->glyphs);
  g_ptr_array_unref (self->labels);
  G_OBJECT_CLASS (sigmaos_icon_rail_parent_class)->finalize (o);
}

static void
rail_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (o);
  switch (id) {
  case IR_PROP_CURRENT_INDEX: sigmaos_icon_rail_set_current_index (self, g_value_get_int (v)); break;
  case IR_PROP_CURSOR_INDEX: sigmaos_icon_rail_set_cursor_index (self, g_value_get_int (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
rail_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSIconRail *self = SIGMAOS_ICON_RAIL (o);
  switch (id) {
  case IR_PROP_CURRENT_INDEX: g_value_set_int (v, self->current); break;
  case IR_PROP_CURSOR_INDEX: g_value_set_int (v, self->cursor); break;
  case IR_PROP_ITEM_SIZE: g_value_set_int (v, sigmaos_icon_rail_get_item_size (self)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_icon_rail_class_init (SigmaOSIconRailClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = rail_dispose;
  oc->finalize = rail_finalize;
  oc->set_property = rail_set_property;
  oc->get_property = rail_get_property;
  wc->measure = rail_measure;
  wc->snapshot = rail_snapshot;
  wc->map = rail_map;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  ir_props[IR_PROP_CURRENT_INDEX] = g_param_spec_int ("current-index", NULL, NULL, -1, G_MAXINT, 0, f);
  /**
   * SigmaOSIconRail:cursor-index:
   *
   * The item a panel's keyboard cursor is on (the hover look), or -1.
   */
  ir_props[IR_PROP_CURSOR_INDEX] = g_param_spec_int ("cursor-index", NULL, NULL, -1, G_MAXINT, -1, f);
  /**
   * SigmaOSIconRail:item-size:
   *
   * An item's side: `controlHeight + 2 × sm`.
   */
  ir_props[IR_PROP_ITEM_SIZE] = g_param_spec_int ("item-size", NULL, NULL, 0, G_MAXINT, 0, G_PARAM_READABLE | G_PARAM_STATIC_STRINGS);
  g_object_class_install_properties (oc, IR_N_PROPS, ir_props);
  /**
   * SigmaOSIconRail::activated:
   * @self: the iconrail
   * @index: the item chosen
   *
   * A click or a key chose another item.
   */
  ir_signals[IR_ACTIVATED] = g_signal_new ("activated", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
                                           NULL, G_TYPE_NONE, 1, G_TYPE_INT);
  gtk_widget_class_set_css_name (wc, "sigmaos-icon-rail");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TAB_LIST);
}

/**
 * sigmaos_icon_rail_new:
 *
 * Returns: (transfer floating): an empty rail; add items with sigmaos_icon_rail_append()
 */
GtkWidget *
sigmaos_icon_rail_new (void)
{
  return g_object_new (SIGMAOS_TYPE_ICON_RAIL, NULL);
}

/**
 * sigmaos_icon_rail_append:
 * @self: the rail
 * @glyph: the item's Nerd Font glyph
 * @label: (nullable): what it switches to ("Search"), for assistive technology
 */
void
sigmaos_icon_rail_append (SigmaOSIconRail *self, const char *glyph, const char *label)
{
  g_ptr_array_add (self->glyphs, g_strdup (glyph ? glyph : ""));
  g_ptr_array_add (self->labels, g_strdup (label ? label : ""));
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

void
sigmaos_icon_rail_remove_all (SigmaOSIconRail *self)
{
  g_ptr_array_set_size (self->glyphs, 0);
  g_ptr_array_set_size (self->labels, 0);
  self->hover = -1;
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

guint
sigmaos_icon_rail_get_n_items (SigmaOSIconRail *self)
{
  return self->glyphs->len;
}

/**
 * sigmaos_icon_rail_get_label:
 * @self: the rail
 * @index: an item
 *
 * Returns: (nullable): its label
 */
const char *
sigmaos_icon_rail_get_label (SigmaOSIconRail *self, guint index)
{
  return index < self->labels->len ? g_ptr_array_index (self->labels, index) : NULL;
}

int
sigmaos_icon_rail_get_current_index (SigmaOSIconRail *self)
{
  return self->current;
}

void
sigmaos_icon_rail_set_current_index (SigmaOSIconRail *self, int index)
{
  if (self->current == index)
    return;
  self->current = index;
  sigmaos_nav_slide (GTK_WIDGET (self), &self->bar, MAX (0, index));
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), ir_props[IR_PROP_CURRENT_INDEX]);
}

int
sigmaos_icon_rail_get_cursor_index (SigmaOSIconRail *self)
{
  return self->cursor;
}

void
sigmaos_icon_rail_set_cursor_index (SigmaOSIconRail *self, int index)
{
  if (self->cursor == index)
    return;
  self->cursor = index;
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), ir_props[IR_PROP_CURSOR_INDEX]);
}

/**
 * sigmaos_icon_rail_select:
 * @self: the rail
 * @index: an item (clamped to the items)
 *
 * Chooses an item as a click does: sets #SigmaOSIconRail:current-index and emits ::activated
 * when it changed.
 */
void
sigmaos_icon_rail_select (SigmaOSIconRail *self, int index)
{
  int n = (int) self->glyphs->len;
  if (n == 0)
    return;
  index = CLAMP (index, 0, n - 1);
  if (index == self->current)
    return;
  sigmaos_icon_rail_set_current_index (self, index);
  g_signal_emit (self, ir_signals[IR_ACTIVATED], 0, index);
}
