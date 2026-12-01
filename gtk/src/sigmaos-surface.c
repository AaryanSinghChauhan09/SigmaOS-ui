/* sigmaos-surface.c: SectionHeader (PanelSectionHeader.qml), Separator (PanelSeparator.qml),
 * Card (Card.qml), MenuRow (PopupMenuRow.qml) and Tooltip (PanelToolTip.qml), drawn as the Qt
 * kit draws them. */
#include "sigmaos-private.h"

#include <math.h>

/* ========================================================================= SectionHeader === */

/**
 * SigmaOSSectionHeader:
 *
 * The caption that introduces a panel section: `caption`, bold, `textDim`, with room above for
 * the font's overshoot (`ceil(caption × 0.15)`).
 */
struct _SigmaOSSectionHeader {
  GtkWidget parent_instance;
  char *text;
};

enum { H_PROP_0, H_PROP_TEXT, H_N_PROPS };
static GParamSpec *h_props[H_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSSectionHeader, sigmaos_section_header, GTK_TYPE_WIDGET)

static int
header_pad (void)
{
  return (int) ceil (sigmaos_tokens ()->caption * 0.15);
}

static void
header_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSSectionHeader *self = SIGMAOS_SECTION_HEADER (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  if (o == GTK_ORIENTATION_HORIZONTAL) {
    g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, t->caption, TRUE);
    int tw;
    sigmaos_layout_size (l, &tw, NULL);
    *min = 0;
    *nat = tw;
  } else {
    *min = *nat = sigmaos_line_height (t->caption) + header_pad ();
  }
}

static void
header_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSSectionHeader *self = SIGMAOS_SECTION_HEADER (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->caption, TRUE);
  int width = gtk_widget_get_width (w), tw;
  sigmaos_layout_size (l, &tw, NULL);
  float x = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL ? width - tw : 0;
  sigmaos_draw_layout (s, l, x, header_pad (), &p->text_dim);
}

static void
sigmaos_section_header_init (SigmaOSSectionHeader *self)
{
  self->text = g_strdup ("");
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
header_finalize (GObject *o)
{
  g_free (SIGMAOS_SECTION_HEADER (o)->text);
  G_OBJECT_CLASS (sigmaos_section_header_parent_class)->finalize (o);
}

static void
header_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == H_PROP_TEXT)
    sigmaos_section_header_set_text (SIGMAOS_SECTION_HEADER (o), g_value_get_string (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
header_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == H_PROP_TEXT)
    g_value_set_string (v, SIGMAOS_SECTION_HEADER (o)->text);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_section_header_class_init (SigmaOSSectionHeaderClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = header_finalize;
  oc->set_property = header_set_property;
  oc->get_property = header_get_property;
  wc->measure = header_measure;
  wc->snapshot = header_snapshot;
  h_props[H_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, H_N_PROPS, h_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-section-header");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_HEADING);
}

/**
 * sigmaos_section_header_new:
 * @text: (nullable): the caption
 *
 * Returns: (transfer floating): a section header
 */
GtkWidget *
sigmaos_section_header_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_SECTION_HEADER, "text", text ? text : "", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSSectionHeader, section_header, text, h_props, H_PROP_TEXT, TRUE)

/* ============================================================================= Separator === */

/**
 * SigmaOSSeparator:
 *
 * A 1 px rule in the foreground at 12% (the `track` role).
 */
struct _SigmaOSSeparator {
  GtkWidget parent_instance;
  gboolean vertical;
};

G_DEFINE_FINAL_TYPE (SigmaOSSeparator, sigmaos_separator, GTK_TYPE_WIDGET)

static void
separator_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  gboolean along = (o == GTK_ORIENTATION_HORIZONTAL) != SIGMAOS_SEPARATOR (w)->vertical;
  *min = along ? 0 : 1;
  *nat = along ? 100 : 1;
}

static void
separator_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  const GdkRGBA *c = &sigmaos_paint ()->track;
  gtk_snapshot_append_color (s, c, &GRAPHENE_RECT_INIT (0, 0, gtk_widget_get_width (w), gtk_widget_get_height (w)));
}

static void
sigmaos_separator_init (SigmaOSSeparator *self)
{
  sigmaos_widget_follow (GTK_WIDGET (self));
  gtk_widget_set_hexpand (GTK_WIDGET (self), FALSE);
}

static void
sigmaos_separator_class_init (SigmaOSSeparatorClass *klass)
{
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  wc->measure = separator_measure;
  wc->snapshot = separator_snapshot;
  gtk_widget_class_set_css_name (wc, "sigmaos-separator");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_SEPARATOR);
}

/**
 * sigmaos_separator_new:
 *
 * Returns: (transfer floating): a horizontal rule
 */
GtkWidget *
sigmaos_separator_new (void)
{
  return g_object_new (SIGMAOS_TYPE_SEPARATOR, NULL);
}

void
sigmaos_separator_set_vertical (SigmaOSSeparator *self, gboolean vertical)
{
  self->vertical = !!vertical;
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/* ================================================================================== Card === */

/**
 * SigmaOSCard:
 *
 * The raised surface panels, popups and flyouts are drawn on: the popups surface (background,
 * text, border, which follows Hyprland's active border), Hyprland's rounding, `panelPadding`
 * inside and children `panelGap` apart. #SigmaOSCard:title adds a section header above them.
 */
struct _SigmaOSCard {
  GtkWidget parent_instance;
  GtkWidget *box;
  GtkWidget *header;
  int spacing; /* -1: panelGap */
  int padding; /* -1: panelPadding */
};

enum { C_PROP_0, C_PROP_TITLE, C_N_PROPS };
static GParamSpec *c_props[C_N_PROPS];

static void card_buildable_init (GtkBuildableIface *iface);
G_DEFINE_FINAL_TYPE_WITH_CODE (SigmaOSCard, sigmaos_card, GTK_TYPE_WIDGET,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, card_buildable_init))

static SigmaOSBorder
card_border (void)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  return p->popups.border;
}

static void
card_insets (SigmaOSCard *self, float in[4])
{
  SigmaOSBorder b = card_border ();
  int pad = self->padding >= 0 ? self->padding : sigmaos_tokens ()->panel_padding;
  for (int i = 0; i < 4; i++)
    in[i] = b.widths[i] + pad;
}

static void
card_restyle (SigmaOSCard *self)
{
  gtk_box_set_spacing (GTK_BOX (self->box), self->spacing >= 0 ? self->spacing : sigmaos_tokens ()->panel_gap);
}

static void
card_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSCard *self = SIGMAOS_CARD (w);
  float in[4];
  card_insets (self, in);
  int extra = o == GTK_ORIENTATION_HORIZONTAL ? (int) (in[1] + in[3]) : (int) (in[0] + in[2]);
  int other = o == GTK_ORIENTATION_HORIZONTAL ? (int) (in[0] + in[2]) : (int) (in[1] + in[3]);
  gtk_widget_measure (self->box, o, for_size >= 0 ? MAX (0, for_size - other) : -1, min, nat, NULL, NULL);
  *min += extra;
  *nat += extra;
}

static void
card_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSCard *self = SIGMAOS_CARD (w);
  float in[4];
  card_insets (self, in);
  GtkAllocation a = { (int) in[3], (int) in[0], MAX (0, width - (int) (in[1] + in[3])), MAX (0, height - (int) (in[0] + in[2])) };
  gtk_widget_size_allocate (self->box, &a, -1);
}

static void
card_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  SigmaOSBorder b = card_border ();
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, gtk_widget_get_width (w), gtk_widget_get_height (w)), p->radius,
                        &p->popups.background, &b);
  GTK_WIDGET_CLASS (sigmaos_card_parent_class)->snapshot (w, s);
}

static void
sigmaos_card_init (SigmaOSCard *self)
{
  self->spacing = -1;
  self->padding = -1;
  self->box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_parent (self->box, GTK_WIDGET (self));
  self->header = sigmaos_section_header_new ("");
  gtk_widget_set_visible (self->header, FALSE);
  gtk_box_append (GTK_BOX (self->box), self->header);
  card_restyle (self);
  g_signal_connect_object (sigmaos_theme_get_default (), "restyle", G_CALLBACK (card_restyle), self, G_CONNECT_SWAPPED);
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
card_dispose (GObject *o)
{
  SigmaOSCard *self = SIGMAOS_CARD (o);
  g_clear_pointer (&self->box, gtk_widget_unparent);
  G_OBJECT_CLASS (sigmaos_card_parent_class)->dispose (o);
}

static void
card_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == C_PROP_TITLE)
    sigmaos_card_set_title (SIGMAOS_CARD (o), g_value_get_string (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
card_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == C_PROP_TITLE)
    g_value_set_string (v, sigmaos_card_get_title (SIGMAOS_CARD (o)));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static GtkBuildableIface *card_parent_buildable;

static void
card_add_child (GtkBuildable *b, GtkBuilder *builder, GObject *child, const char *type)
{
  if (GTK_IS_WIDGET (child))
    sigmaos_card_append (SIGMAOS_CARD (b), GTK_WIDGET (child));
  else
    card_parent_buildable->add_child (b, builder, child, type);
}

static void
card_buildable_init (GtkBuildableIface *iface)
{
  card_parent_buildable = g_type_interface_peek_parent (iface);
  iface->add_child = card_add_child;
}

static void
sigmaos_card_class_init (SigmaOSCardClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = card_dispose;
  oc->set_property = card_set_property;
  oc->get_property = card_get_property;
  wc->measure = card_measure;
  wc->size_allocate = card_allocate;
  wc->snapshot = card_snapshot;
  c_props[C_PROP_TITLE] = g_param_spec_string ("title", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, C_N_PROPS, c_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-card");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_GROUP);
}

/**
 * sigmaos_card_new:
 * @title: (nullable): a section header above the children, or %NULL
 *
 * Returns: (transfer floating): a card
 */
GtkWidget *
sigmaos_card_new (const char *title)
{
  return g_object_new (SIGMAOS_TYPE_CARD, "title", title ? title : "", NULL);
}

const char *
sigmaos_card_get_title (SigmaOSCard *self)
{
  return sigmaos_section_header_get_text (SIGMAOS_SECTION_HEADER (self->header));
}

void
sigmaos_card_set_title (SigmaOSCard *self, const char *title)
{
  sigmaos_section_header_set_text (SIGMAOS_SECTION_HEADER (self->header), title);
  gtk_widget_set_visible (self->header, title && *title);
  g_object_notify_by_pspec (G_OBJECT (self), c_props[C_PROP_TITLE]);
}

/**
 * sigmaos_card_append:
 * @self: the card
 * @child: (transfer floating): a child, stacked below the others
 */
void
sigmaos_card_append (SigmaOSCard *self, GtkWidget *child)
{
  gtk_box_append (GTK_BOX (self->box), child);
}

void
sigmaos_card_remove (SigmaOSCard *self, GtkWidget *child)
{
  gtk_box_remove (GTK_BOX (self->box), child);
}

/**
 * sigmaos_card_set_spacing:
 * @self: the card
 * @spacing: between children, or -1 for `panelGap`
 */
void
sigmaos_card_set_spacing (SigmaOSCard *self, int spacing)
{
  self->spacing = spacing;
  card_restyle (self);
}

/**
 * sigmaos_card_set_padding:
 * @self: the card
 * @padding: inside the border, or -1 for `panelPadding`
 */
void
sigmaos_card_set_padding (SigmaOSCard *self, int padding)
{
  self->padding = padding;
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/* =============================================================================== MenuRow === */

/**
 * SigmaOSMenuRow:
 *
 * One row of a small popup menu: a label, an accent check when #SigmaOSMenuRow:checked, the
 * hover fill under the pointer or when #SigmaOSMenuRow:highlighted (a menu walked with the
 * keyboard). ::triggered on a click, or Return/Space while focused.
 */
struct _SigmaOSMenuRow {
  GtkWidget parent_instance;
  char *text;
  gboolean checked, highlighted;
};

enum { M_PROP_0, M_PROP_TEXT, M_PROP_CHECKED, M_PROP_HIGHLIGHTED, M_N_PROPS };
static GParamSpec *m_props[M_N_PROPS];
enum { M_TRIGGERED, M_N_SIGNALS };
static guint m_signals[M_N_SIGNALS];

G_DEFINE_FINAL_TYPE (SigmaOSMenuRow, sigmaos_menu_row, GTK_TYPE_WIDGET)

static void
menu_row_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSMenuRow *self = SIGMAOS_MENU_ROW (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  if (o == GTK_ORIENTATION_VERTICAL) {
    *min = *nat = t->popup_row_height;
    return;
  }
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, t->body, FALSE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  *min = 0;
  *nat = tw + t->control_padding_x * 2 + (self->checked ? sigmaos_line_height (t->body) + t->control_padding_x : 0);
}

static void
menu_row_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSMenuRow *self = SIGMAOS_MENU_ROW (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  gboolean rtl = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL;
  if (sigmaos_widget_hovered (w) || self->highlighted || sigmaos_widget_focus_shown (w))
    sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (0, 0, W, H), p->radius, &p->hover.fill);
  int line = sigmaos_line_height (p->body);
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->body, FALSE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  sigmaos_draw_layout (s, l, rtl ? W - p->control_padding_x - tw : p->control_padding_x, roundf ((H - line) / 2), &p->popups.text);
  if (self->checked) {
    g_autoptr (PangoLayout) c = sigmaos_layout (w, "✓", p->body, FALSE);
    int cw;
    sigmaos_layout_size (c, &cw, NULL);
    sigmaos_draw_layout (s, c, rtl ? p->control_padding_x : W - p->control_padding_x - cw, roundf ((H - line) / 2), &p->accent);
  }
}

static void
menu_row_clicked (GtkWidget *w, guint button, double x, double y)
{
  if (button == GDK_BUTTON_PRIMARY)
    g_signal_emit (w, m_signals[M_TRIGGERED], 0);
}

static gboolean
menu_row_key (GtkWidget *w, guint keyval, GdkModifierType state)
{
  if (sigmaos_key_is_activate (keyval)) {
    g_signal_emit (w, m_signals[M_TRIGGERED], 0);
    return TRUE;
  }
  return FALSE;
}

static void
sigmaos_menu_row_init (SigmaOSMenuRow *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->text = g_strdup ("");
  gtk_widget_set_focusable (w, TRUE);
  gtk_widget_set_focus_on_click (w, FALSE);
  sigmaos_widget_follow (w);
  sigmaos_widget_add_click (w, menu_row_clicked);
  sigmaos_widget_add_keys (w, menu_row_key);
}

static void
menu_row_finalize (GObject *o)
{
  g_free (SIGMAOS_MENU_ROW (o)->text);
  G_OBJECT_CLASS (sigmaos_menu_row_parent_class)->finalize (o);
}

static void
menu_row_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSMenuRow *self = SIGMAOS_MENU_ROW (o);
  switch (id) {
  case M_PROP_TEXT: sigmaos_menu_row_set_text (self, g_value_get_string (v)); break;
  case M_PROP_CHECKED: sigmaos_menu_row_set_checked (self, g_value_get_boolean (v)); break;
  case M_PROP_HIGHLIGHTED: sigmaos_menu_row_set_highlighted (self, g_value_get_boolean (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
menu_row_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSMenuRow *self = SIGMAOS_MENU_ROW (o);
  switch (id) {
  case M_PROP_TEXT: g_value_set_string (v, self->text); break;
  case M_PROP_CHECKED: g_value_set_boolean (v, self->checked); break;
  case M_PROP_HIGHLIGHTED: g_value_set_boolean (v, self->highlighted); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_menu_row_class_init (SigmaOSMenuRowClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = menu_row_finalize;
  oc->set_property = menu_row_set_property;
  oc->get_property = menu_row_get_property;
  wc->measure = menu_row_measure;
  wc->snapshot = menu_row_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  m_props[M_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", f);
  m_props[M_PROP_CHECKED] = g_param_spec_boolean ("checked", NULL, NULL, FALSE, f);
  m_props[M_PROP_HIGHLIGHTED] = g_param_spec_boolean ("highlighted", NULL, NULL, FALSE, f);
  g_object_class_install_properties (oc, M_N_PROPS, m_props);
  m_signals[M_TRIGGERED] = g_signal_new ("triggered", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST | G_SIGNAL_ACTION, 0,
                                         NULL, NULL, NULL, G_TYPE_NONE, 0);
  gtk_widget_class_set_activate_signal (wc, m_signals[M_TRIGGERED]);
  gtk_widget_class_set_css_name (wc, "sigmaos-menu-row");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_MENU_ITEM);
}

/**
 * sigmaos_menu_row_new:
 * @text: (nullable): the label
 *
 * Returns: (transfer floating): a menu row
 */
GtkWidget *
sigmaos_menu_row_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_MENU_ROW, "text", text ? text : "", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSMenuRow, menu_row, text, m_props, M_PROP_TEXT, TRUE)
SIGMAOS_BOOL_ACCESSORS (SigmaOSMenuRow, menu_row, checked, m_props, M_PROP_CHECKED, FALSE)
SIGMAOS_BOOL_ACCESSORS (SigmaOSMenuRow, menu_row, highlighted, m_props, M_PROP_HIGHLIGHTED, FALSE)

/* =============================================================================== Tooltip === */

/**
 * SigmaOSTooltip:
 *
 * A tooltip as it draws, held open: the tooltip surface, `bodySmall` text, padding
 * `controlPaddingX` × `controlPaddingY`, Hyprland's rounding. With a #SigmaOSTooltip:shortcut,
 * an #SigmaOSKeyCombo follows the text `controlGap` after it, both vertically centered (Qt's
 * Tooltip). GTK's own tooltips (gtk_widget_set_tooltip_text()) get the plain look from
 * sigmaos_gtk_init()'s CSS.
 */
struct _SigmaOSTooltip {
  GtkWidget parent_instance;
  char *text;
  char *shortcut;
  GtkWidget *combo; /* the shortcut's keycaps, when there is one */
};

enum { T_PROP_0, T_PROP_TEXT, T_PROP_SHORTCUT, T_N_PROPS };
static GParamSpec *t_props[T_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSTooltip, sigmaos_tooltip, GTK_TYPE_WIDGET)

static SigmaOSBorder
tooltip_border (void)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  return p->tooltip.border;
}

/* The row inside the padding: the text, then the shortcut's keycaps. With a shortcut the text
 * keeps its fractional advance, so the keycaps land where Qt's Row puts them. */
static void
tooltip_row (SigmaOSTooltip *self, double *text_w, int *combo_w, int *combo_h, int *row_h)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  g_autoptr (PangoLayout) l = sigmaos_layout (GTK_WIDGET (self), self->text, t->body_small, FALSE);
  int rounded;
  sigmaos_layout_size (l, &rounded, NULL);
  *text_w = rounded;
  *combo_w = *combo_h = 0;
  if (self->combo) {
    PangoRectangle logical;
    pango_layout_get_extents (l, NULL, &logical);
    *text_w = logical.width / (double) PANGO_SCALE;
    gtk_widget_measure (self->combo, GTK_ORIENTATION_HORIZONTAL, -1, NULL, combo_w, NULL, NULL);
    gtk_widget_measure (self->combo, GTK_ORIENTATION_VERTICAL, -1, NULL, combo_h, NULL, NULL);
  }
  *row_h = MAX (sigmaos_line_height (t->body_small), *combo_h);
}

/* Qt's anchors.verticalCenter (alignWhenCentered): an odd height centers on its upper middle. */
static float
tooltip_center (float outer, float inner)
{
  float a = (int) outer % 2 ? (outer + 1) / 2 : outer / 2;
  float b = (int) inner % 2 ? (inner + 1) / 2 : inner / 2;
  return a - b;
}

static void
tooltip_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSTooltip *self = SIGMAOS_TOOLTIP (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  SigmaOSBorder b = tooltip_border ();
  double tw;
  int cw, ch, rh;
  tooltip_row (self, &tw, &cw, &ch, &rh);
  if (o == GTK_ORIENTATION_HORIZONTAL)
    *min = *nat = (int) ceil (tw + (self->combo ? t->control_gap + cw : 0) + t->control_padding_x * 2 + b.widths[1] + b.widths[3] - 1e-3);
  else
    *min = *nat = rh + t->control_padding_y * 2 + (int) (b.widths[0] + b.widths[2]);
}

static double
tooltip_combo_x (SigmaOSTooltip *self, double tw)
{
  SigmaOSBorder b = tooltip_border ();
  const SigmaOSTokens *t = sigmaos_tokens ();
  return b.widths[3] + t->control_padding_x + tw + t->control_gap;
}

static void
tooltip_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSTooltip *self = SIGMAOS_TOOLTIP (w);
  if (!self->combo)
    return;
  const SigmaOSTokens *t = sigmaos_tokens ();
  SigmaOSBorder b = tooltip_border ();
  double tw;
  int cw, ch, rh;
  tooltip_row (self, &tw, &cw, &ch, &rh);
  GtkAllocation a = { (int) floor (tooltip_combo_x (self, tw)),
                      (int) b.widths[0] + t->control_padding_y + (int) tooltip_center (rh, ch), cw, ch };
  gtk_widget_size_allocate (self->combo, &a, -1);
}

static void
tooltip_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSTooltip *self = SIGMAOS_TOOLTIP (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  SigmaOSBorder b = tooltip_border ();
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, gtk_widget_get_width (w), gtk_widget_get_height (w)), p->radius,
                        &p->tooltip.background, &b);
  double tw;
  int cw, ch, rh;
  tooltip_row (self, &tw, &cw, &ch, &rh);
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->body_small, FALSE);
  sigmaos_draw_layout (s, l, b.widths[3] + p->control_padding_x,
                       b.widths[0] + p->control_padding_y + tooltip_center (rh, sigmaos_line_height (p->body_small)),
                       &p->tooltip.text);
  if (self->combo) {
    /* The keycaps at the text's fractional end, as Qt's Row places them. */
    double x = tooltip_combo_x (self, tw);
    gtk_snapshot_save (s);
    gtk_snapshot_translate (s, &GRAPHENE_POINT_INIT ((float) (x - floor (x)), 0));
    gtk_widget_snapshot_child (w, self->combo, s);
    gtk_snapshot_restore (s);
  }
}

static void
sigmaos_tooltip_init (SigmaOSTooltip *self)
{
  self->text = g_strdup ("");
  self->shortcut = g_strdup ("");
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
tooltip_dispose (GObject *o)
{
  g_clear_pointer (&SIGMAOS_TOOLTIP (o)->combo, gtk_widget_unparent);
  G_OBJECT_CLASS (sigmaos_tooltip_parent_class)->dispose (o);
}

static void
tooltip_finalize (GObject *o)
{
  g_free (SIGMAOS_TOOLTIP (o)->text);
  g_free (SIGMAOS_TOOLTIP (o)->shortcut);
  G_OBJECT_CLASS (sigmaos_tooltip_parent_class)->finalize (o);
}

static void
tooltip_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == T_PROP_TEXT)
    sigmaos_tooltip_set_text (SIGMAOS_TOOLTIP (o), g_value_get_string (v));
  else if (id == T_PROP_SHORTCUT)
    sigmaos_tooltip_set_shortcut (SIGMAOS_TOOLTIP (o), g_value_get_string (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
tooltip_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == T_PROP_TEXT)
    g_value_set_string (v, SIGMAOS_TOOLTIP (o)->text);
  else if (id == T_PROP_SHORTCUT)
    g_value_set_string (v, SIGMAOS_TOOLTIP (o)->shortcut);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_tooltip_class_init (SigmaOSTooltipClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = tooltip_dispose;
  oc->finalize = tooltip_finalize;
  oc->set_property = tooltip_set_property;
  oc->get_property = tooltip_get_property;
  wc->measure = tooltip_measure;
  wc->size_allocate = tooltip_allocate;
  wc->snapshot = tooltip_snapshot;
  t_props[T_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  /**
   * SigmaOSTooltip:shortcut:
   *
   * A key combination ("Ctrl+S") drawn as keycaps after the text, or "" for none.
   */
  t_props[T_PROP_SHORTCUT] = g_param_spec_string ("shortcut", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, T_N_PROPS, t_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-tooltip");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TOOLTIP);
}

/**
 * sigmaos_tooltip_new:
 * @text: (nullable): the text
 *
 * Returns: (transfer floating): a tooltip surface
 */
GtkWidget *
sigmaos_tooltip_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_TOOLTIP, "text", text ? text : "", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSTooltip, tooltip, text, t_props, T_PROP_TEXT, TRUE)

const char *
sigmaos_tooltip_get_shortcut (SigmaOSTooltip *self)
{
  return self->shortcut;
}

/**
 * sigmaos_tooltip_set_shortcut:
 * @self: the tooltip
 * @shortcut: (nullable): a key combination ("Ctrl+S"), or %NULL or "" for none
 */
void
sigmaos_tooltip_set_shortcut (SigmaOSTooltip *self, const char *shortcut)
{
  if (!g_strcmp0 (self->shortcut, shortcut ? shortcut : ""))
    return;
  g_free (self->shortcut);
  self->shortcut = g_strdup (shortcut ? shortcut : "");
  if (!*self->shortcut) {
    g_clear_pointer (&self->combo, gtk_widget_unparent);
  } else if (self->combo) {
    sigmaos_key_combo_set_keys (SIGMAOS_KEY_COMBO (self->combo), self->shortcut);
  } else {
    self->combo = sigmaos_key_combo_new (self->shortcut);
    gtk_widget_set_parent (self->combo, GTK_WIDGET (self));
  }
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), t_props[T_PROP_SHORTCUT]);
}

/* =============================================================================== Surface === */

/**
 * SigmaOSSurface:
 *
 * Qt's BorderSurface: a fill and a border spec from the tokens, named by their canonical JSON
 * paths (`controls.hover.fill`, `surfaces.popups.border`), on Hyprland's rounding, around an
 * optional child. For an app's own panels and chips; follows the theme and its fade.
 */
struct _SigmaOSSurface {
  GtkWidget parent_instance;
  GtkWidget *child;
  char *fill, *border;
  int border_width; /* -1: the spec's */
  gboolean small;
  int pad_x, pad_y;
};

static void surface_buildable_init (GtkBuildableIface *iface);
G_DEFINE_FINAL_TYPE_WITH_CODE (SigmaOSSurface, sigmaos_surface, GTK_TYPE_WIDGET,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, surface_buildable_init))

static SigmaOSBorder
surface_border (SigmaOSSurface *self)
{
  const SigmaOSBorder *b = self->border ? sigmaos_tokens_border_at (sigmaos_paint (), self->border) : NULL;
  if (!b)
    return sigmaos_border_none ();
  return self->border_width >= 0 ? sigmaos_border_with_width (b, self->border_width) : *b;
}

static void
surface_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSSurface *self = SIGMAOS_SURFACE (w);
  SigmaOSBorder b = surface_border (self);
  int extra = o == GTK_ORIENTATION_HORIZONTAL ? (int) (b.widths[1] + b.widths[3]) + 2 * self->pad_x
                                              : (int) (b.widths[0] + b.widths[2]) + 2 * self->pad_y;
  *min = *nat = extra;
  if (self->child) {
    int cmin, cnat;
    gtk_widget_measure (self->child, o, -1, &cmin, &cnat, NULL, NULL);
    *min += cmin;
    *nat += cnat;
  }
}

static void
surface_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSSurface *self = SIGMAOS_SURFACE (w);
  if (!self->child)
    return;
  SigmaOSBorder b = surface_border (self);
  GtkAllocation a = { (int) b.widths[3] + self->pad_x, (int) b.widths[0] + self->pad_y,
                      MAX (0, width - (int) (b.widths[1] + b.widths[3]) - 2 * self->pad_x),
                      MAX (0, height - (int) (b.widths[0] + b.widths[2]) - 2 * self->pad_y) };
  gtk_widget_size_allocate (self->child, &a, -1);
}

static void
surface_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSSurface *self = SIGMAOS_SURFACE (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  const GdkRGBA *fill = self->fill ? sigmaos_tokens_color_at (p, self->fill) : NULL;
  SigmaOSBorder b = surface_border (self);
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, gtk_widget_get_width (w), gtk_widget_get_height (w)),
                        self->small ? MIN (4, p->radius) : p->radius, fill, &b);
  if (self->child)
    gtk_widget_snapshot_child (w, self->child, s);
}

static void
sigmaos_surface_init (SigmaOSSurface *self)
{
  self->border_width = -1;
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
surface_dispose (GObject *o)
{
  SigmaOSSurface *self = SIGMAOS_SURFACE (o);
  g_clear_pointer (&self->child, gtk_widget_unparent);
  G_OBJECT_CLASS (sigmaos_surface_parent_class)->dispose (o);
}

static void
surface_finalize (GObject *o)
{
  SigmaOSSurface *self = SIGMAOS_SURFACE (o);
  g_free (self->fill);
  g_free (self->border);
  G_OBJECT_CLASS (sigmaos_surface_parent_class)->finalize (o);
}

static GtkBuildableIface *surface_parent_buildable;

static void
surface_add_child (GtkBuildable *b, GtkBuilder *builder, GObject *child, const char *type)
{
  if (GTK_IS_WIDGET (child))
    sigmaos_surface_set_child (SIGMAOS_SURFACE (b), GTK_WIDGET (child));
  else
    surface_parent_buildable->add_child (b, builder, child, type);
}

static void
surface_buildable_init (GtkBuildableIface *iface)
{
  surface_parent_buildable = g_type_interface_peek_parent (iface);
  iface->add_child = surface_add_child;
}

static void
sigmaos_surface_class_init (SigmaOSSurfaceClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = surface_dispose;
  oc->finalize = surface_finalize;
  wc->measure = surface_measure;
  wc->size_allocate = surface_allocate;
  wc->snapshot = surface_snapshot;
  gtk_widget_class_set_css_name (wc, "sigmaos-surface");
}

/**
 * sigmaos_surface_new:
 * @fill: (nullable): a color's path (`controls.normal.fill`, `surfaces.popups.background`)
 * @border: (nullable): a border spec's path (`controls.normal.border`, `surfaces.popups.border`)
 *
 * Returns: (transfer floating): a surface
 */
GtkWidget *
sigmaos_surface_new (const char *fill, const char *border)
{
  SigmaOSSurface *self = g_object_new (SIGMAOS_TYPE_SURFACE, NULL);
  sigmaos_surface_set_fill (self, fill);
  sigmaos_surface_set_border (self, border);
  return GTK_WIDGET (self);
}

void
sigmaos_surface_set_fill (SigmaOSSurface *self, const char *fill)
{
  g_free (self->fill);
  self->fill = g_strdup (fill);
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

void
sigmaos_surface_set_border (SigmaOSSurface *self, const char *border)
{
  g_free (self->border);
  self->border = g_strdup (border);
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/**
 * sigmaos_surface_set_border_width:
 * @self: the surface
 * @width: every side's width, or -1 for the spec's own
 */
void
sigmaos_surface_set_border_width (SigmaOSSurface *self, int width)
{
  self->border_width = width;
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/**
 * sigmaos_surface_set_small:
 * @self: the surface
 * @small: corners `min(4, radius)`, for small parts
 */
void
sigmaos_surface_set_small (SigmaOSSurface *self, gboolean small)
{
  self->small = !!small;
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

void
sigmaos_surface_set_padding (SigmaOSSurface *self, int x, int y)
{
  self->pad_x = MAX (0, x);
  self->pad_y = MAX (0, y);
  gtk_widget_queue_resize (GTK_WIDGET (self));
}

/**
 * sigmaos_surface_set_child:
 * @self: the surface
 * @child: (nullable) (transfer floating): the content
 */
void
sigmaos_surface_set_child (SigmaOSSurface *self, GtkWidget *child)
{
  g_clear_pointer (&self->child, gtk_widget_unparent);
  self->child = child;
  if (child)
    gtk_widget_set_parent (child, GTK_WIDGET (self));
}

/**
 * sigmaos_surface_get_child:
 * @self: the surface
 *
 * Returns: (transfer none) (nullable): the content
 */
GtkWidget *
sigmaos_surface_get_child (SigmaOSSurface *self)
{
  return self->child;
}
