/* sigmaos-lists-tiles.c: Badge (Badge.qml), StatusDot (StatusDot.qml), Avatar (Avatar.qml) and
 * TileGrid (TileGrid.qml), drawn as the Qt kit draws them. */
#include "sigmaos-lists-private.h"

#include <math.h>
#include <string.h>

/* A ground: "" for the popups background, "background", or any role (sigmaos_role_color). */
static GdkRGBA
ground_color (const char *ground)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  if (!ground || !*ground || !strcmp (ground, "popups"))
    return p->popups.background;
  if (!strcmp (ground, "background"))
    return p->background;
  return sigmaos_role_color (ground);
}

static void
draw_dot (GtkSnapshot *s, float x, float y, int size, int ring, const char *tone, const GdkRGBA *ground)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  float full = size + ring * 2;
  if (ring > 0)
    sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (x, y, full, full), full / 2, ground);
  GdkRGBA c = sigmaos_lists_tone (tone, &p->foreground);
  sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (x + ring, y + ring, size, size), size / 2.0f, &c);
}

static int
dot_ring (void)
{
  return MAX (1, sigmaos_space (2));
}

/* ================================================================================= Badge === */

/**
 * SigmaOSBadge:
 *
 * A count or short label in a small pill. Neutral: foreground glass (the normal control fill
 * and border). Toned: the tone at the selected fill's alpha, text in the tone. Filled: the tone
 * solid, text in the background. Text `caption` bold; padding `space(6)` across and `space(1)`
 * down, each plus the normal border width; never narrower than tall; corners `min(4, radius)`.
 */
struct _SigmaOSBadge {
  GtkWidget parent_instance;
  char *text, *tone;
  gboolean filled;
};

enum { B_PROP_0, B_PROP_TEXT, B_PROP_TONE, B_PROP_FILLED, B_N_PROPS };
static GParamSpec *b_props[B_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSBadge, sigmaos_badge, GTK_TYPE_WIDGET)

static int
badge_line (void)
{
  return (int) sigmaos_tokens ()->normal.border.widths[0];
}

static void
badge_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSBadge *self = SIGMAOS_BADGE (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  int line = badge_line ();
  int h = sigmaos_line_height (t->caption) + (sigmaos_space (1) + line) * 2;
  if (o == GTK_ORIENTATION_VERTICAL) {
    *min = *nat = h;
    return;
  }
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, t->caption, TRUE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  *min = *nat = MAX (h, tw + (sigmaos_space (6) + line) * 2);
}

static void
badge_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSBadge *self = SIGMAOS_BADGE (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  int W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  gboolean neutral = !sigmaos_lists_toned (self->tone) && !self->filled;
  GdkRGBA tone = sigmaos_lists_tone (self->tone, &p->foreground);
  GdkRGBA fill = self->filled ? tone : (neutral ? p->normal.fill : sigmaos_rgba_alpha (&tone, p->selected.fill.alpha));
  SigmaOSBorder none = sigmaos_border_none ();
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, W, H), MIN (4, p->radius), &fill, neutral ? &p->normal.border : &none);
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->caption, TRUE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  int th = sigmaos_line_height (p->caption);
  sigmaos_draw_layout (s, l, sigmaos_lists_center (W, tw), sigmaos_lists_center (H, th), self->filled ? &p->background : &tone);
}

static void
sigmaos_badge_init (SigmaOSBadge *self)
{
  self->text = g_strdup ("");
  self->tone = g_strdup ("");
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
badge_finalize (GObject *o)
{
  SigmaOSBadge *self = SIGMAOS_BADGE (o);
  g_free (self->text);
  g_free (self->tone);
  G_OBJECT_CLASS (sigmaos_badge_parent_class)->finalize (o);
}

static void
badge_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSBadge *self = SIGMAOS_BADGE (o);
  switch (id) {
  case B_PROP_TEXT: sigmaos_badge_set_text (self, g_value_get_string (v)); break;
  case B_PROP_TONE: sigmaos_badge_set_tone (self, g_value_get_string (v)); break;
  case B_PROP_FILLED: sigmaos_badge_set_filled (self, g_value_get_boolean (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
badge_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSBadge *self = SIGMAOS_BADGE (o);
  switch (id) {
  case B_PROP_TEXT: g_value_set_string (v, self->text); break;
  case B_PROP_TONE: g_value_set_string (v, self->tone); break;
  case B_PROP_FILLED: g_value_set_boolean (v, self->filled); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_badge_class_init (SigmaOSBadgeClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = badge_finalize;
  oc->set_property = badge_set_property;
  oc->get_property = badge_get_property;
  wc->measure = badge_measure;
  wc->snapshot = badge_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSBadge:text:
   *
   * The count or label.
   */
  b_props[B_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", f);
  /**
   * SigmaOSBadge:tone:
   *
   * `""` (neutral glass), `accent`, `success`, `warning`, `urgent` or `muted`.
   */
  b_props[B_PROP_TONE] = g_param_spec_string ("tone", NULL, NULL, "", f);
  /**
   * SigmaOSBadge:filled:
   *
   * The tone solid, the text in the background.
   */
  b_props[B_PROP_FILLED] = g_param_spec_boolean ("filled", NULL, NULL, FALSE, f);
  g_object_class_install_properties (oc, B_N_PROPS, b_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-badge");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_STATUS);
}

/**
 * sigmaos_badge_new:
 * @text: (nullable): the count or label
 *
 * Returns: (transfer floating): a badge
 */
GtkWidget *
sigmaos_badge_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_BADGE, "text", text ? text : "", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSBadge, badge, text, b_props, B_PROP_TEXT, TRUE)
SIGMAOS_STRING_ACCESSORS (SigmaOSBadge, badge, tone, b_props, B_PROP_TONE, FALSE)
SIGMAOS_BOOL_ACCESSORS (SigmaOSBadge, badge, filled, b_props, B_PROP_FILLED, FALSE)

/* ============================================================================= StatusDot === */

/**
 * SigmaOSStatusDot:
 *
 * A dot (`space(8)`) in a tone, ringed (`max(1, space(2))`) in the surface it sits on, so it
 * reads as separate from it. Always a circle.
 */
struct _SigmaOSStatusDot {
  GtkWidget parent_instance;
  char *tone, *ground;
  int size, ring; /* -1: the token default */
  gboolean has_ground_color;
  GdkRGBA ground_color;
};

enum { D_PROP_0, D_PROP_TONE, D_PROP_SIZE, D_PROP_RING, D_PROP_GROUND, D_N_PROPS };
static GParamSpec *d_props[D_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSStatusDot, sigmaos_status_dot, GTK_TYPE_WIDGET)

static int
dot_size (SigmaOSStatusDot *self)
{
  return self->size >= 0 ? self->size : sigmaos_space (8);
}

static int
dot_ring_of (SigmaOSStatusDot *self)
{
  return self->ring >= 0 ? self->ring : dot_ring ();
}

static void
dot_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSStatusDot *self = SIGMAOS_STATUS_DOT (w);
  *min = *nat = dot_size (self) + dot_ring_of (self) * 2;
}

static void
dot_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSStatusDot *self = SIGMAOS_STATUS_DOT (w);
  GdkRGBA g = self->has_ground_color ? self->ground_color : ground_color (self->ground);
  draw_dot (s, 0, 0, dot_size (self), dot_ring_of (self), self->tone, &g);
}

static void
sigmaos_status_dot_init (SigmaOSStatusDot *self)
{
  self->tone = g_strdup ("success");
  self->ground = g_strdup ("");
  self->size = self->ring = -1;
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
dot_finalize (GObject *o)
{
  SigmaOSStatusDot *self = SIGMAOS_STATUS_DOT (o);
  g_free (self->tone);
  g_free (self->ground);
  G_OBJECT_CLASS (sigmaos_status_dot_parent_class)->finalize (o);
}

static void
dot_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSStatusDot *self = SIGMAOS_STATUS_DOT (o);
  switch (id) {
  case D_PROP_TONE: sigmaos_status_dot_set_tone (self, g_value_get_string (v)); break;
  case D_PROP_SIZE: sigmaos_status_dot_set_size (self, g_value_get_int (v)); break;
  case D_PROP_RING: sigmaos_status_dot_set_ring (self, g_value_get_int (v)); break;
  case D_PROP_GROUND: sigmaos_status_dot_set_ground (self, g_value_get_string (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
dot_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSStatusDot *self = SIGMAOS_STATUS_DOT (o);
  switch (id) {
  case D_PROP_TONE: g_value_set_string (v, self->tone); break;
  case D_PROP_SIZE: g_value_set_int (v, self->size); break;
  case D_PROP_RING: g_value_set_int (v, self->ring); break;
  case D_PROP_GROUND: g_value_set_string (v, self->ground); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_status_dot_class_init (SigmaOSStatusDotClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = dot_finalize;
  oc->set_property = dot_set_property;
  oc->get_property = dot_get_property;
  wc->measure = dot_measure;
  wc->snapshot = dot_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSStatusDot:tone:
   *
   * `success`, `warning`, `urgent`, `muted`, `accent`, or anything else for the foreground.
   */
  d_props[D_PROP_TONE] = g_param_spec_string ("tone", NULL, NULL, "success", f);
  /**
   * SigmaOSStatusDot:size:
   *
   * The dot's diameter without the ring, or -1 for `space(8)`.
   */
  d_props[D_PROP_SIZE] = g_param_spec_int ("size", NULL, NULL, -1, 1000, -1, f);
  /**
   * SigmaOSStatusDot:ring:
   *
   * The ring's width, or -1 for `max(1, space(2))`.
   */
  d_props[D_PROP_RING] = g_param_spec_int ("ring", NULL, NULL, -1, 1000, -1, f);
  /**
   * SigmaOSStatusDot:ground:
   *
   * The surface the dot sits on: `""` for the popups background, `background`, or a role.
   */
  d_props[D_PROP_GROUND] = g_param_spec_string ("ground", NULL, NULL, "", f);
  g_object_class_install_properties (oc, D_N_PROPS, d_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-status-dot");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_IMG);
}

/**
 * sigmaos_status_dot_new:
 * @tone: (nullable): the tone, or %NULL for `success`
 *
 * Returns: (transfer floating): a status dot
 */
GtkWidget *
sigmaos_status_dot_new (const char *tone)
{
  return g_object_new (SIGMAOS_TYPE_STATUS_DOT, "tone", tone ? tone : "success", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSStatusDot, status_dot, tone, d_props, D_PROP_TONE, FALSE)
SIGMAOS_STRING_ACCESSORS (SigmaOSStatusDot, status_dot, ground, d_props, D_PROP_GROUND, FALSE)

int
sigmaos_status_dot_get_size (SigmaOSStatusDot *self)
{
  return self->size;
}

void
sigmaos_status_dot_set_size (SigmaOSStatusDot *self, int size)
{
  if (self->size == size)
    return;
  self->size = MAX (-1, size);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), d_props[D_PROP_SIZE]);
}

int
sigmaos_status_dot_get_ring (SigmaOSStatusDot *self)
{
  return self->ring;
}

void
sigmaos_status_dot_set_ring (SigmaOSStatusDot *self, int ring)
{
  if (self->ring == ring)
    return;
  self->ring = MAX (-1, ring);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), d_props[D_PROP_RING]);
}

/**
 * sigmaos_status_dot_set_ground_color:
 * @self: the dot
 * @color: (nullable): the ring's color, or %NULL to follow #SigmaOSStatusDot:ground
 */
void
sigmaos_status_dot_set_ground_color (SigmaOSStatusDot *self, const GdkRGBA *color)
{
  self->has_ground_color = color != NULL;
  if (color)
    self->ground_color = *color;
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

/* ================================================================================ Avatar === */

/**
 * SigmaOSAvatar:
 *
 * A person's or an app's picture with fallbacks, tried in order: #SigmaOSAvatar:source (an
 * image file), #SigmaOSAvatar:icon-name (looked up in the SigmaOS theme's icon theme by
 * sigmaos_theme_lookup_icon()), #SigmaOSAvatar:glyph, then the first letter of
 * #SigmaOSAvatar:name; the last two on a `controls.selected.fill` tile. A source that fails to
 * load gives way to the next.
 *
 * Sizes: `small` (`iconLarge`, fills a #SigmaOSListRow's leading slot), `medium`
 * (`displayLarge`) or `large` (`display` × 2), or #SigmaOSAvatar:pixel-size. Corners
 * `min(radius, size / 2)`; #SigmaOSAvatar:round makes a disc. A picture covers the square,
 * clipped to the corners; an icon is drawn whole, fitted, rasterized at the device size.
 * #SigmaOSAvatar:status docks a #SigmaOSStatusDot on the bottom-right corner, ringed in
 * #SigmaOSAvatar:ground.
 */
struct _SigmaOSAvatar {
  GtkWidget parent_instance;
  char *name, *source, *icon_name, *glyph, *size, *status, *ground;
  int pixel_size; /* 0: from size */
  gboolean round;
  GdkTexture *picture; /* NULL: none or failed */
  gboolean picture_loaded;
  GdkPaintable *icon;
  char *icon_key; /* name|size|icon theme the icon was resolved for */
};

enum {
  A_PROP_0,
  A_PROP_NAME,
  A_PROP_SOURCE,
  A_PROP_ICON_NAME,
  A_PROP_GLYPH,
  A_PROP_SIZE,
  A_PROP_PIXEL_SIZE,
  A_PROP_ROUND,
  A_PROP_STATUS,
  A_PROP_GROUND,
  A_N_PROPS
};
static GParamSpec *a_props[A_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSAvatar, sigmaos_avatar, GTK_TYPE_WIDGET)

static int
avatar_px (SigmaOSAvatar *self)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  if (self->pixel_size > 0)
    return self->pixel_size;
  if (!g_strcmp0 (self->size, "small"))
    return t->icon_large;
  if (!g_strcmp0 (self->size, "large"))
    return t->display * 2;
  return t->display_large;
}

static GFile *
file_for (const char *source)
{
  if (!source || !*source)
    return NULL;
  if (g_path_is_absolute (source))
    return g_file_new_for_path (source);
  g_autofree char *scheme = g_uri_parse_scheme (source);
  if (scheme)
    return g_file_new_for_uri (source);
  return g_file_new_for_path (source);
}

static GdkTexture *
avatar_picture (SigmaOSAvatar *self)
{
  if (!self->picture_loaded) {
    self->picture_loaded = TRUE;
    g_autoptr (GFile) f = file_for (self->source);
    if (f)
      self->picture = gdk_texture_new_from_file (f, NULL);
  }
  return self->picture;
}

static int
avatar_scale (SigmaOSAvatar *self)
{
  return MAX (1, gtk_widget_get_scale_factor (GTK_WIDGET (self)));
}

static GdkPaintable *
avatar_icon (SigmaOSAvatar *self)
{
  if (!self->icon_name[0])
    return NULL;
  SigmaOSTheme *theme = sigmaos_theme_get_default ();
  int px = avatar_px (self), scale = avatar_scale (self);
  int pixels = px * scale;
  g_autofree char *key = g_strdup_printf ("%s|%d|%d|%s", self->icon_name, px, scale, sigmaos_theme_get_icon_theme (theme));
  if (self->icon_key && !strcmp (self->icon_key, key))
    return self->icon;
  g_free (self->icon_key);
  self->icon_key = g_steal_pointer (&key);
  g_clear_object (&self->icon);
  g_autofree char *path = sigmaos_theme_lookup_icon (theme, self->icon_name, pixels);
  if (path) {
    g_autoptr (GFile) f = g_file_new_for_path (path);
    self->icon = GDK_PAINTABLE (gtk_icon_paintable_new_for_file (f, px, scale));
  }
  return self->icon;
}

/**
 * sigmaos_avatar_get_pictured:
 * @self: the avatar
 *
 * Returns: whether it shows #SigmaOSAvatar:source
 */
gboolean
sigmaos_avatar_get_pictured (SigmaOSAvatar *self)
{
  return self->source[0] && avatar_picture (self) != NULL;
}

/**
 * sigmaos_avatar_get_iconed:
 * @self: the avatar
 *
 * Returns: whether it shows the icon #SigmaOSAvatar:icon-name names
 */
gboolean
sigmaos_avatar_get_iconed (SigmaOSAvatar *self)
{
  return !sigmaos_avatar_get_pictured (self) && avatar_icon (self) != NULL;
}

/**
 * sigmaos_avatar_initial:
 * @name: (nullable): a name
 *
 * Returns: (transfer full): its first letter, uppercased (`""` for none)
 */
char *
sigmaos_avatar_initial (const char *name)
{
  if (!name)
    return g_strdup ("");
  g_autofree char *trimmed = g_strstrip (g_strdup (name));
  if (!*trimmed)
    return g_strdup ("");
  const char *next = g_utf8_next_char (trimmed);
  g_autofree char *first = g_strndup (trimmed, next - trimmed);
  return g_utf8_strup (first, -1);
}

static void
avatar_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  *min = *nat = avatar_px (SIGMAOS_AVATAR (w));
}

static void
avatar_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSAvatar *self = SIGMAOS_AVATAR (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  int px = avatar_px (self);
  float corner = self->round ? px / 2.0f : MIN ((float) p->radius, px / 2.0f);
  graphene_rect_t box = GRAPHENE_RECT_INIT (0, 0, px, px);
  GdkTexture *pic = self->source[0] ? avatar_picture (self) : NULL;
  GdkPaintable *icon = pic ? NULL : avatar_icon (self);
  if (pic) {
    /* Cover the square, cropping the long side, clipped to the corners. */
    float iw = gdk_texture_get_width (pic), ih = gdk_texture_get_height (pic);
    float k = MAX (px / iw, px / ih);
    float dw = iw * k, dh = ih * k;
    GskRoundedRect rr;
    gsk_rounded_rect_init_from_rect (&rr, &box, corner);
    gtk_snapshot_push_rounded_clip (s, &rr);
    GskScalingFilter filter = k < 1 ? GSK_SCALING_FILTER_TRILINEAR : GSK_SCALING_FILTER_LINEAR;
    gtk_snapshot_append_scaled_texture (s, pic, filter, &GRAPHENE_RECT_INIT ((px - dw) / 2, (px - dh) / 2, dw, dh));
    gtk_snapshot_pop (s);
  } else if (icon) {
    /* Whole, fitted into the square, its aspect kept; no tile, no clipping. */
    double cw, ch;
    gdk_paintable_compute_concrete_size (icon, 0, 0, px, px, &cw, &ch);
    double k = MIN (px / MAX (1.0, cw), px / MAX (1.0, ch));
    cw *= k;
    ch *= k;
    gtk_snapshot_save (s);
    gtk_snapshot_translate (s, &GRAPHENE_POINT_INIT ((px - cw) / 2, (px - ch) / 2));
    gdk_paintable_snapshot (icon, s, cw, ch);
    gtk_snapshot_restore (s);
  } else {
    sigmaos_draw_fill (s, &box, corner, &p->selected.fill);
    g_autofree char *initial = sigmaos_avatar_initial (self->name);
    const char *mark = self->glyph[0] ? self->glyph : initial;
    if (*mark) {
      int mpx = (int) lround (px * 0.5);
      g_autoptr (PangoLayout) l = sigmaos_layout (w, mark, mpx, !self->glyph[0]);
      int mw;
      int dx = self->glyph[0] ? sigmaos_glyph_box (l, &mw, NULL) : 0;
      if (!self->glyph[0])
        sigmaos_layout_size (l, &mw, NULL);
      int mh = sigmaos_line_height (mpx);
      sigmaos_draw_layout (s, l, sigmaos_lists_center (px, mw) + dx, sigmaos_lists_center (px, mh), &p->foreground);
    }
  }
  if (self->status[0]) {
    int ring = dot_ring ();
    int size = MAX (sigmaos_space (6), (int) lround (px * 0.28));
    int full = size + ring * 2;
    GdkRGBA g = ground_color (self->ground);
    draw_dot (s, px - full + ring, px - full + ring, size, ring, self->status, &g);
  }
}

static void
avatar_theme_changed (SigmaOSAvatar *self)
{
  /* Another icon theme or size re-resolves on the next draw (the key changes). */
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

static void
avatar_scale_changed (SigmaOSAvatar *self)
{
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

static void
sigmaos_avatar_init (SigmaOSAvatar *self)
{
  self->name = g_strdup ("");
  self->source = g_strdup ("");
  self->icon_name = g_strdup ("");
  self->glyph = g_strdup ("");
  self->size = g_strdup ("medium");
  self->status = g_strdup ("");
  self->ground = g_strdup ("");
  sigmaos_widget_follow (GTK_WIDGET (self));
  g_signal_connect_object (sigmaos_theme_get_default (), "changed", G_CALLBACK (avatar_theme_changed), self,
                           G_CONNECT_SWAPPED);
  g_signal_connect (self, "notify::scale-factor", G_CALLBACK (avatar_scale_changed), NULL);
}

static void
avatar_dispose (GObject *o)
{
  SigmaOSAvatar *self = SIGMAOS_AVATAR (o);
  g_clear_object (&self->picture);
  g_clear_object (&self->icon);
  G_OBJECT_CLASS (sigmaos_avatar_parent_class)->dispose (o);
}

static void
avatar_finalize (GObject *o)
{
  SigmaOSAvatar *self = SIGMAOS_AVATAR (o);
  g_free (self->name);
  g_free (self->source);
  g_free (self->icon_name);
  g_free (self->glyph);
  g_free (self->size);
  g_free (self->status);
  g_free (self->ground);
  g_free (self->icon_key);
  G_OBJECT_CLASS (sigmaos_avatar_parent_class)->finalize (o);
}

static void
avatar_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSAvatar *self = SIGMAOS_AVATAR (o);
  switch (id) {
  case A_PROP_NAME: sigmaos_avatar_set_name (self, g_value_get_string (v)); break;
  case A_PROP_SOURCE: sigmaos_avatar_set_source (self, g_value_get_string (v)); break;
  case A_PROP_ICON_NAME: sigmaos_avatar_set_icon_name (self, g_value_get_string (v)); break;
  case A_PROP_GLYPH: sigmaos_avatar_set_glyph (self, g_value_get_string (v)); break;
  case A_PROP_SIZE: sigmaos_avatar_set_size (self, g_value_get_string (v)); break;
  case A_PROP_PIXEL_SIZE: sigmaos_avatar_set_pixel_size (self, g_value_get_int (v)); break;
  case A_PROP_ROUND: sigmaos_avatar_set_round (self, g_value_get_boolean (v)); break;
  case A_PROP_STATUS: sigmaos_avatar_set_status (self, g_value_get_string (v)); break;
  case A_PROP_GROUND: sigmaos_avatar_set_ground (self, g_value_get_string (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
avatar_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSAvatar *self = SIGMAOS_AVATAR (o);
  switch (id) {
  case A_PROP_NAME: g_value_set_string (v, self->name); break;
  case A_PROP_SOURCE: g_value_set_string (v, self->source); break;
  case A_PROP_ICON_NAME: g_value_set_string (v, self->icon_name); break;
  case A_PROP_GLYPH: g_value_set_string (v, self->glyph); break;
  case A_PROP_SIZE: g_value_set_string (v, self->size); break;
  case A_PROP_PIXEL_SIZE: g_value_set_int (v, self->pixel_size); break;
  case A_PROP_ROUND: g_value_set_boolean (v, self->round); break;
  case A_PROP_STATUS: g_value_set_string (v, self->status); break;
  case A_PROP_GROUND: g_value_set_string (v, self->ground); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_avatar_class_init (SigmaOSAvatarClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = avatar_dispose;
  oc->finalize = avatar_finalize;
  oc->set_property = avatar_set_property;
  oc->get_property = avatar_get_property;
  wc->measure = avatar_measure;
  wc->snapshot = avatar_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSAvatar:name:
   *
   * Whose or what's picture; its first letter is the last fallback.
   */
  a_props[A_PROP_NAME] = g_param_spec_string ("name", NULL, NULL, "", f);
  /**
   * SigmaOSAvatar:source:
   *
   * An image file (a path or a URI).
   */
  a_props[A_PROP_SOURCE] = g_param_spec_string ("source", NULL, NULL, "", f);
  /**
   * SigmaOSAvatar:icon-name:
   *
   * A freedesktop icon name (`firefox`, `org.gnome.Nautilus`) or an absolute path.
   */
  a_props[A_PROP_ICON_NAME] = g_param_spec_string ("icon-name", NULL, NULL, "", f);
  /**
   * SigmaOSAvatar:glyph:
   *
   * A Nerd Font glyph on the tile, before the initial.
   */
  a_props[A_PROP_GLYPH] = g_param_spec_string ("glyph", NULL, NULL, "", f);
  /**
   * SigmaOSAvatar:size:
   *
   * `small`, `medium` or `large`.
   */
  a_props[A_PROP_SIZE] = g_param_spec_string ("size", NULL, NULL, "medium", f);
  /**
   * SigmaOSAvatar:pixel-size:
   *
   * The side in points, or 0 to follow #SigmaOSAvatar:size.
   */
  a_props[A_PROP_PIXEL_SIZE] = g_param_spec_int ("pixel-size", NULL, NULL, 0, 4096, 0, f);
  /**
   * SigmaOSAvatar:round:
   *
   * A disc, for people.
   */
  a_props[A_PROP_ROUND] = g_param_spec_boolean ("round", NULL, NULL, FALSE, f);
  /**
   * SigmaOSAvatar:status:
   *
   * A tone docks a #SigmaOSStatusDot on the bottom-right corner; `""` none.
   */
  a_props[A_PROP_STATUS] = g_param_spec_string ("status", NULL, NULL, "", f);
  /**
   * SigmaOSAvatar:ground:
   *
   * The surface under the avatar, for the dot's ring: `""` for the popups background,
   * `background`, or a role.
   */
  a_props[A_PROP_GROUND] = g_param_spec_string ("ground", NULL, NULL, "", f);
  g_object_class_install_properties (oc, A_N_PROPS, a_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-avatar");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_IMG);
}

/**
 * sigmaos_avatar_new:
 * @name: (nullable): the name
 *
 * Returns: (transfer floating): an avatar
 */
GtkWidget *
sigmaos_avatar_new (const char *name)
{
  return g_object_new (SIGMAOS_TYPE_AVATAR, "name", name ? name : "", NULL);
}

const char *
sigmaos_avatar_get_name (SigmaOSAvatar *self)
{
  return self->name;
}

void
sigmaos_avatar_set_name (SigmaOSAvatar *self, const char *name)
{
  if (!g_strcmp0 (self->name, name))
    return;
  g_free (self->name);
  self->name = g_strdup (name ? name : "");
  gtk_accessible_update_property (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_PROPERTY_LABEL, self->name, -1);
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_NAME]);
}

const char *
sigmaos_avatar_get_source (SigmaOSAvatar *self)
{
  return self->source;
}

void
sigmaos_avatar_set_source (SigmaOSAvatar *self, const char *source)
{
  if (!g_strcmp0 (self->source, source))
    return;
  g_free (self->source);
  self->source = g_strdup (source ? source : "");
  g_clear_object (&self->picture);
  self->picture_loaded = FALSE;
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_SOURCE]);
}

const char *
sigmaos_avatar_get_icon_name (SigmaOSAvatar *self)
{
  return self->icon_name;
}

void
sigmaos_avatar_set_icon_name (SigmaOSAvatar *self, const char *icon_name)
{
  if (!g_strcmp0 (self->icon_name, icon_name))
    return;
  g_free (self->icon_name);
  self->icon_name = g_strdup (icon_name ? icon_name : "");
  g_clear_pointer (&self->icon_key, g_free);
  g_clear_object (&self->icon);
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_ICON_NAME]);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSAvatar, avatar, glyph, a_props, A_PROP_GLYPH, FALSE)
SIGMAOS_STRING_ACCESSORS (SigmaOSAvatar, avatar, size, a_props, A_PROP_SIZE, TRUE)
SIGMAOS_STRING_ACCESSORS (SigmaOSAvatar, avatar, status, a_props, A_PROP_STATUS, FALSE)
SIGMAOS_STRING_ACCESSORS (SigmaOSAvatar, avatar, ground, a_props, A_PROP_GROUND, FALSE)
SIGMAOS_BOOL_ACCESSORS (SigmaOSAvatar, avatar, round, a_props, A_PROP_ROUND, FALSE)

int
sigmaos_avatar_get_pixel_size (SigmaOSAvatar *self)
{
  return self->pixel_size;
}

void
sigmaos_avatar_set_pixel_size (SigmaOSAvatar *self, int pixel_size)
{
  if (self->pixel_size == pixel_size)
    return;
  self->pixel_size = MAX (0, pixel_size);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_PIXEL_SIZE]);
}

/* ============================================================================== TileGrid === */

/**
 * SigmaOSTileGrid:
 *
 * A grid of tiles, each a glyph (`display`) or a medium #SigmaOSAvatar above a label of up to
 * two lines (`bodySmall`, centered, elided): an app grid or an emoji picker. Tiles are
 * `space(88)` wide with no gap; padding `md`; every tile reserves two label lines. The cursor
 * tile takes the hover fill and border, the current one the selected fill.
 *
 * It keeps its own #SigmaOSCursorModel (sigmaos_tile_grid_get_cursor_model()) with
 * #SigmaOSCursorModel:columns set: the arrows and h/j/k/l move the cursor while it has focus,
 * the pointer moves it, and Return/Space or a click emit ::activated.
 */
typedef struct {
  char *label, *glyph;
  GtkWidget *avatar;
} Tile;

struct _SigmaOSTileGrid {
  GtkWidget parent_instance;
  GArray *tiles; /* Tile */
  int columns, cell_width; /* cell_width -1: space(88) */
  int cursor_index, current_index;
  SigmaOSCursorModel *model;
};

enum { G_PROP_0, G_PROP_COLUMNS, G_PROP_CELL_WIDTH, G_PROP_CURSOR_INDEX, G_PROP_CURRENT_INDEX, G_N_PROPS };
static GParamSpec *g_props[G_N_PROPS];
enum { G_ACTIVATED, G_POINTER_MOVED, G_N_SIGNALS };
static guint g_signals[G_N_SIGNALS];

G_DEFINE_FINAL_TYPE (SigmaOSTileGrid, sigmaos_tile_grid, GTK_TYPE_WIDGET)

typedef struct {
  int cell_w, cell_h, pad, icon_h, gap, label_h, cols, rows;
} GridGeom;

static void
grid_geom (SigmaOSTileGrid *self, GridGeom *g)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  g->cell_w = self->cell_width >= 0 ? self->cell_width : sigmaos_space (88);
  g->pad = t->md;
  g->icon_h = MAX (sigmaos_line_height (t->display), t->display_large);
  g->gap = t->md;
  g->label_h = sigmaos_line_height (t->body_small) * 2;
  g->cell_h = g->pad * 2 + g->icon_h + g->gap + g->label_h;
  int n = self->tiles->len;
  g->cols = MAX (1, MIN (self->columns, MAX (1, n)));
  g->rows = n ? (n + self->columns - 1) / self->columns : 0;
}

static graphene_rect_t
grid_cell (SigmaOSTileGrid *self, const GridGeom *g, int i)
{
  int col = i % self->columns, row = i / self->columns;
  float x = col * g->cell_w;
  if (gtk_widget_get_direction (GTK_WIDGET (self)) == GTK_TEXT_DIR_RTL)
    x = g->cols * g->cell_w - x - g->cell_w;
  return GRAPHENE_RECT_INIT (x, row * g->cell_h, g->cell_w, g->cell_h);
}

static int
grid_index_at (SigmaOSTileGrid *self, double x, double y)
{
  GridGeom g;
  grid_geom (self, &g);
  for (guint i = 0; i < self->tiles->len; i++) {
    graphene_rect_t r = grid_cell (self, &g, i);
    if (graphene_rect_contains_point (&r, &GRAPHENE_POINT_INIT (x, y)))
      return i;
  }
  return -1;
}

static void
grid_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  GridGeom g;
  grid_geom (SIGMAOS_TILE_GRID (w), &g);
  *min = *nat = o == GTK_ORIENTATION_HORIZONTAL ? (SIGMAOS_TILE_GRID (w)->tiles->len ? g.cols * g.cell_w : 0) : g.rows * g.cell_h;
}

static void
grid_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (w);
  GridGeom g;
  grid_geom (self, &g);
  for (guint i = 0; i < self->tiles->len; i++) {
    Tile *tile = &g_array_index (self->tiles, Tile, i);
    if (!tile->avatar)
      continue;
    graphene_rect_t r = grid_cell (self, &g, i);
    int aw, ah;
    gtk_widget_measure (tile->avatar, GTK_ORIENTATION_HORIZONTAL, -1, NULL, &aw, NULL, NULL);
    gtk_widget_measure (tile->avatar, GTK_ORIENTATION_VERTICAL, -1, NULL, &ah, NULL, NULL);
    GtkAllocation a = { (int) (r.origin.x + sigmaos_lists_center (g.cell_w, aw)),
                        (int) (r.origin.y + g.pad + sigmaos_lists_center (g.icon_h, ah)), aw, ah };
    gtk_widget_size_allocate (tile->avatar, &a, -1);
  }
}

static void
grid_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  GridGeom g;
  grid_geom (self, &g);
  for (guint i = 0; i < self->tiles->len; i++) {
    Tile *tile = &g_array_index (self->tiles, Tile, i);
    graphene_rect_t r = grid_cell (self, &g, i);
    if (self->cursor_index == (int) i)
      sigmaos_draw_surface (s, &r, p->radius, &p->hover.fill, &p->hover.border);
    else if (self->current_index == (int) i)
      sigmaos_draw_surface (s, &r, p->radius, &p->selected.fill, &p->selected.border);
    if (!tile->avatar)
      sigmaos_lists_draw_glyph (s, w, tile->glyph, p->display, r.origin.x, r.origin.y + g.pad, g.cell_w, g.icon_h,
                                &p->foreground);
    else
      gtk_widget_snapshot_child (w, tile->avatar, s);
    int lw = MAX (0, g.cell_w - g.pad * 2);
    g_autoptr (PangoLayout) l = sigmaos_layout (w, tile->label, p->body_small, FALSE);
    pango_layout_set_width (l, lw * PANGO_SCALE);
    pango_layout_set_wrap (l, PANGO_WRAP_WORD_CHAR);
    pango_layout_set_height (l, -2);
    pango_layout_set_ellipsize (l, PANGO_ELLIPSIZE_END);
    pango_layout_set_alignment (l, PANGO_ALIGN_CENTER);
    sigmaos_draw_layout (s, l, r.origin.x + g.pad, r.origin.y + g.pad + g.icon_h + g.gap, &p->foreground);
  }
}

static void
grid_sync_model (SigmaOSTileGrid *self)
{
  sigmaos_cursor_model_set_count (self->model, "", self->tiles->len);
  sigmaos_cursor_model_set_columns (self->model, self->columns);
}

static void
grid_model_changed (SigmaOSTileGrid *self)
{
  int index = sigmaos_cursor_model_get_cursor_active (self->model) ? sigmaos_cursor_model_get_selected_index (self->model)
                                                                   : -1;
  if (index >= (int) self->tiles->len)
    index = -1;
  if (self->cursor_index == index)
    return;
  self->cursor_index = index;
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), g_props[G_PROP_CURSOR_INDEX]);
}

static void
grid_model_activated (SigmaOSTileGrid *self, const char *section, int index)
{
  if (index >= 0 && index < (int) self->tiles->len)
    g_signal_emit (self, g_signals[G_ACTIVATED], 0, index);
}

static void
grid_clicked (GtkWidget *w, guint button, double x, double y)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (w);
  int i = grid_index_at (self, x, y);
  if (button == GDK_BUTTON_PRIMARY && i >= 0)
    g_signal_emit (self, g_signals[G_ACTIVATED], 0, i);
}

static gboolean
grid_key (GtkWidget *w, guint keyval, GdkModifierType state)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (w);
  /* Left and Right (and h/l) mirror in RTL, as the grid does. */
  guint k = keyval;
  if (gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL && !(state & (GDK_CONTROL_MASK | GDK_ALT_MASK | GDK_SUPER_MASK))) {
    switch (keyval) {
    case GDK_KEY_Left: k = GDK_KEY_Right; break;
    case GDK_KEY_Right: k = GDK_KEY_Left; break;
    case GDK_KEY_h: k = GDK_KEY_l; break;
    case GDK_KEY_l: k = GDK_KEY_h; break;
    default: break;
    }
  }
  return sigmaos_cursor_model_handle_key (self->model, k, state);
}

static void
grid_motion (GtkEventControllerMotion *c, double x, double y, SigmaOSTileGrid *self)
{
  int i = grid_index_at (self, x, y);
  if (i < 0)
    return;
  g_signal_emit (self, g_signals[G_POINTER_MOVED], 0, i, x, y);
  sigmaos_cursor_model_pointer_moved (self->model, GTK_WIDGET (self), x, y, "", i);
}

static void
tile_clear (gpointer data)
{
  Tile *t = data;
  g_free (t->label);
  g_free (t->glyph);
  if (t->avatar)
    gtk_widget_unparent (t->avatar);
}

static void
sigmaos_tile_grid_init (SigmaOSTileGrid *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->tiles = g_array_new (FALSE, TRUE, sizeof (Tile));
  g_array_set_clear_func (self->tiles, tile_clear);
  self->columns = 4;
  self->cell_width = -1;
  self->cursor_index = self->current_index = -1;
  self->model = sigmaos_cursor_model_new_list (0);
  sigmaos_cursor_model_set_columns (self->model, self->columns);
  g_signal_connect_object (self->model, "notify::selected-index", G_CALLBACK (grid_model_changed), self, G_CONNECT_SWAPPED);
  g_signal_connect_object (self->model, "notify::cursor-active", G_CALLBACK (grid_model_changed), self, G_CONNECT_SWAPPED);
  g_signal_connect_object (self->model, "activated", G_CALLBACK (grid_model_activated), self, G_CONNECT_SWAPPED);
  gtk_widget_set_focusable (w, TRUE);
  gtk_widget_set_focus_on_click (w, FALSE);
  sigmaos_widget_follow (w);
  sigmaos_widget_add_click (w, grid_clicked);
  sigmaos_widget_add_keys (w, grid_key);
  GtkEventController *m = gtk_event_controller_motion_new ();
  g_signal_connect (m, "motion", G_CALLBACK (grid_motion), self);
  gtk_widget_add_controller (w, m);
}

static void
grid_dispose (GObject *o)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (o);
  if (self->tiles)
    g_array_set_size (self->tiles, 0);
  g_clear_object (&self->model);
  G_OBJECT_CLASS (sigmaos_tile_grid_parent_class)->dispose (o);
}

static void
grid_finalize (GObject *o)
{
  g_array_unref (SIGMAOS_TILE_GRID (o)->tiles);
  G_OBJECT_CLASS (sigmaos_tile_grid_parent_class)->finalize (o);
}

static void
grid_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (o);
  switch (id) {
  case G_PROP_COLUMNS: sigmaos_tile_grid_set_columns (self, g_value_get_int (v)); break;
  case G_PROP_CELL_WIDTH: sigmaos_tile_grid_set_cell_width (self, g_value_get_int (v)); break;
  case G_PROP_CURSOR_INDEX: sigmaos_tile_grid_set_cursor_index (self, g_value_get_int (v)); break;
  case G_PROP_CURRENT_INDEX: sigmaos_tile_grid_set_current_index (self, g_value_get_int (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
grid_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSTileGrid *self = SIGMAOS_TILE_GRID (o);
  switch (id) {
  case G_PROP_COLUMNS: g_value_set_int (v, self->columns); break;
  case G_PROP_CELL_WIDTH: g_value_set_int (v, self->cell_width); break;
  case G_PROP_CURSOR_INDEX: g_value_set_int (v, self->cursor_index); break;
  case G_PROP_CURRENT_INDEX: g_value_set_int (v, self->current_index); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_tile_grid_class_init (SigmaOSTileGridClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = grid_dispose;
  oc->finalize = grid_finalize;
  oc->set_property = grid_set_property;
  oc->get_property = grid_get_property;
  wc->measure = grid_measure;
  wc->size_allocate = grid_allocate;
  wc->snapshot = grid_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSTileGrid:columns:
   *
   * Tiles to a line.
   */
  g_props[G_PROP_COLUMNS] = g_param_spec_int ("columns", NULL, NULL, 1, 1024, 4, f);
  /**
   * SigmaOSTileGrid:cell-width:
   *
   * A tile's width, or -1 for `space(88)`.
   */
  g_props[G_PROP_CELL_WIDTH] = g_param_spec_int ("cell-width", NULL, NULL, -1, 4096, -1, f);
  /**
   * SigmaOSTileGrid:cursor-index:
   *
   * The tile under the keyboard cursor, or -1.
   */
  g_props[G_PROP_CURSOR_INDEX] = g_param_spec_int ("cursor-index", NULL, NULL, -1, G_MAXINT, -1, f);
  /**
   * SigmaOSTileGrid:current-index:
   *
   * The current tile (the selected fill), or -1.
   */
  g_props[G_PROP_CURRENT_INDEX] = g_param_spec_int ("current-index", NULL, NULL, -1, G_MAXINT, -1, f);
  g_object_class_install_properties (oc, G_N_PROPS, g_props);
  /**
   * SigmaOSTileGrid::activated:
   * @self: the grid
   * @index: the tile
   *
   * A click on a tile, or Return/Space on the cursor's.
   */
  g_signals[G_ACTIVATED] = g_signal_new ("activated", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                         G_TYPE_NONE, 1, G_TYPE_INT);
  /**
   * SigmaOSTileGrid::pointer-moved:
   * @self: the grid
   * @index: the tile under the pointer
   * @x: the pointer in the grid's coordinates
   * @y: the pointer in the grid's coordinates
   */
  g_signals[G_POINTER_MOVED] = g_signal_new ("pointer-moved", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
                                             NULL, G_TYPE_NONE, 3, G_TYPE_INT, G_TYPE_DOUBLE, G_TYPE_DOUBLE);
  gtk_widget_class_set_css_name (wc, "sigmaos-tile-grid");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_GRID);
}

/**
 * sigmaos_tile_grid_new:
 *
 * Returns: (transfer floating): an empty tile grid
 */
GtkWidget *
sigmaos_tile_grid_new (void)
{
  return g_object_new (SIGMAOS_TYPE_TILE_GRID, NULL);
}

static void
grid_add (SigmaOSTileGrid *self, Tile *t)
{
  g_array_append_val (self->tiles, *t);
  if (t->avatar)
    gtk_widget_set_parent (t->avatar, GTK_WIDGET (self));
  grid_sync_model (self);
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/**
 * sigmaos_tile_grid_append:
 * @self: the grid
 * @label: the tile's label
 * @glyph: (nullable): its glyph
 */
void
sigmaos_tile_grid_append (SigmaOSTileGrid *self, const char *label, const char *glyph)
{
  Tile t = { g_strdup (label ? label : ""), g_strdup (glyph ? glyph : ""), NULL };
  grid_add (self, &t);
}

/**
 * sigmaos_tile_grid_append_avatar:
 * @self: the grid
 * @label: the tile's label
 * @name: (nullable): the avatar's name (the label when %NULL)
 * @source: (nullable): the avatar's picture
 * @glyph: (nullable): the avatar's glyph
 *
 * A tile with a medium #SigmaOSAvatar.
 */
void
sigmaos_tile_grid_append_avatar (SigmaOSTileGrid *self, const char *label, const char *name, const char *source,
                                 const char *glyph)
{
  GtkWidget *a = sigmaos_avatar_new (name ? name : label);
  sigmaos_avatar_set_source (SIGMAOS_AVATAR (a), source);
  sigmaos_avatar_set_glyph (SIGMAOS_AVATAR (a), glyph);
  Tile t = { g_strdup (label ? label : ""), g_strdup (""), a };
  grid_add (self, &t);
}

void
sigmaos_tile_grid_remove_all (SigmaOSTileGrid *self)
{
  g_array_set_size (self->tiles, 0);
  grid_sync_model (self);
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

guint
sigmaos_tile_grid_get_n_tiles (SigmaOSTileGrid *self)
{
  return self->tiles->len;
}

int
sigmaos_tile_grid_get_columns (SigmaOSTileGrid *self)
{
  return self->columns;
}

void
sigmaos_tile_grid_set_columns (SigmaOSTileGrid *self, int columns)
{
  columns = MAX (1, columns);
  if (self->columns == columns)
    return;
  self->columns = columns;
  grid_sync_model (self);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), g_props[G_PROP_COLUMNS]);
}

int
sigmaos_tile_grid_get_cell_width (SigmaOSTileGrid *self)
{
  return self->cell_width;
}

void
sigmaos_tile_grid_set_cell_width (SigmaOSTileGrid *self, int cell_width)
{
  if (self->cell_width == cell_width)
    return;
  self->cell_width = MAX (-1, cell_width);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), g_props[G_PROP_CELL_WIDTH]);
}

int
sigmaos_tile_grid_get_cursor_index (SigmaOSTileGrid *self)
{
  return self->cursor_index;
}

/**
 * sigmaos_tile_grid_set_cursor_index:
 * @self: the grid
 * @index: the tile under the cursor, or -1 to hide it
 */
void
sigmaos_tile_grid_set_cursor_index (SigmaOSTileGrid *self, int index)
{
  if (index < 0)
    sigmaos_cursor_model_reset (self->model);
  else
    sigmaos_cursor_model_set (self->model, "", index);
  grid_model_changed (self);
}

int
sigmaos_tile_grid_get_current_index (SigmaOSTileGrid *self)
{
  return self->current_index;
}

void
sigmaos_tile_grid_set_current_index (SigmaOSTileGrid *self, int index)
{
  if (self->current_index == index)
    return;
  self->current_index = MAX (-1, index);
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), g_props[G_PROP_CURRENT_INDEX]);
}

/**
 * sigmaos_tile_grid_get_cursor_model:
 * @self: the grid
 *
 * Returns: (transfer none): the cursor the grid's keys and pointer move
 */
SigmaOSCursorModel *
sigmaos_tile_grid_get_cursor_model (SigmaOSTileGrid *self)
{
  return self->model;
}
