/* sigmaos-forms-text.c: PasswordField (PasswordField.qml) and TextArea (TextArea.qml), drawn as
 * the Qt kit draws them around GTK's own GtkText and GtkTextView. */
#include "sigmaos-forms-private.h"

#include <math.h>

/* The field chrome every input shares: focus > hover-cursor > normal. */
static void
input_look (GtkWidget *w, gboolean cursor, const GdkRGBA **fill, const SigmaOSBorder **border)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  GtkStateFlags f = gtk_widget_get_state_flags (w);
  gboolean focused = (f & GTK_STATE_FLAG_FOCUS_WITHIN) != 0;
  gboolean hot = cursor || (f & GTK_STATE_FLAG_PRELIGHT);
  *fill = focused ? &p->focus.fill : hot ? &p->hover.fill : &p->normal.fill;
  *border = focused ? &p->focus.border : hot ? &p->hover.border : &p->normal.border;
}

/* Border widths reserved for every state (so a state change never relayouts) plus padding. */
static void
input_insets (float in[4])
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  const SigmaOSBorder *specs[] = { &t->normal.border, &t->hover.border, &t->focus.border };
  float r[4];
  sigmaos_border_reserve (r, specs, 3);
  in[0] = r[0] + t->input_padding_y;
  in[2] = r[2] + t->input_padding_y;
  in[1] = r[1] + t->control_padding_x;
  in[3] = r[3] + t->control_padding_x;
}

/* ===================================================================== PasswordField === */

/**
 * SigmaOSPasswordField:
 *
 * A text field for secrets: the TextField chrome with a lock glyph before dots (`•`), an
 * optional eye at the end that reveals what's typed (#SigmaOSPasswordField:revealable), and an
 * error state (#SigmaOSPasswordField:error): polkit's `borderError` border, the lock and the
 * message under the field in `textError`. Setting an error flashes and shakes the field
 * (polkit's shake); [method@SigmaOS.PasswordField.shake] replays it. Under reduced motion only
 * the colors change. It is a #GtkEditable through the GtkText inside; Return emits ::accepted.
 */
struct _SigmaOSPasswordField {
  GtkWidget parent_instance;
  GtkWidget *text;
  gboolean revealable, revealed, cursor, eye_hot;
  char *error;
  double shake, flash;
  gint64 start;
  guint tick;
};

enum { P_PROP_0, P_PROP_PLACEHOLDER, P_PROP_REVEALABLE, P_PROP_REVEALED, P_PROP_ERROR, P_PROP_CURSOR, P_N_PROPS };
static GParamSpec *p_props[P_N_PROPS];
enum { P_ACCEPTED, P_N_SIGNALS };
static guint p_signals[P_N_SIGNALS];

static GtkEditable *
password_delegate (GtkEditable *e)
{
  return GTK_EDITABLE (SIGMAOS_PASSWORD_FIELD (e)->text);
}

static void
password_editable_init (GtkEditableInterface *iface)
{
  iface->get_delegate = password_delegate;
}

G_DEFINE_FINAL_TYPE_WITH_CODE (SigmaOSPasswordField, sigmaos_password_field, GTK_TYPE_WIDGET,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_EDITABLE, password_editable_init))

static const char LOCK[] = "\xef\x80\xa3";          /* U+F023 */
static const char EYE[] = "\xf3\xb0\x88\x88";       /* U+F0208 */
static const char EYE_OFF[] = "\xf3\xb0\x88\x89";   /* U+F0209 */

typedef struct {
  int field_h, lock_w, lock_off, eye_w, eye_off, line;
} PasswordMetrics;

/* A Nerd Font glyph's width as Qt's Text reports it: its advance, or its ink when the ink runs
 * past it (the lock and the eye are wider than a cell). Returns the x to draw at. */
static int
glyph_width (PangoLayout *l, int *width)
{
  PangoRectangle ink, logical;
  pango_layout_get_extents (l, &ink, &logical);
  double left = MIN (0, ink.x) / (double) PANGO_SCALE;
  double right = MAX (logical.width, ink.x + ink.width) / (double) PANGO_SCALE;
  *width = (int) ceil (right - left);
  return (int) ceil (-left);
}

static PasswordMetrics
password_metrics (SigmaOSPasswordField *self)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  PasswordMetrics m;
  float in[4];
  input_insets (in);
  m.line = sigmaos_line_height (t->body);
  m.field_h = (int) (in[0] + in[2]) + m.line;
  g_autoptr (PangoLayout) lock = sigmaos_layout (GTK_WIDGET (self), LOCK, t->body, FALSE);
  m.lock_off = glyph_width (lock, &m.lock_w);
  g_autoptr (PangoLayout) eye = sigmaos_layout (GTK_WIDGET (self), self->revealed ? EYE_OFF : EYE, t->body, FALSE);
  m.eye_off = glyph_width (eye, &m.eye_w);
  return m;
}

static PangoLayout *
password_message (SigmaOSPasswordField *self, int width)
{
  PangoLayout *l = sigmaos_layout (GTK_WIDGET (self), self->error, sigmaos_tokens ()->caption, FALSE);
  pango_layout_set_width (l, MAX (1, width) * PANGO_SCALE);
  pango_layout_set_wrap (l, PANGO_WRAP_WORD_CHAR);
  return l;
}

static gboolean
password_has_error (SigmaOSPasswordField *self)
{
  return self->error && *self->error;
}

static void
password_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  PasswordMetrics m = password_metrics (self);
  float in[4];
  input_insets (in);
  if (o == GTK_ORIENTATION_HORIZONTAL) {
    *min = (int) (in[1] + in[3]) + m.lock_w + t->control_gap + sigmaos_space (40)
           + (self->revealable ? m.eye_w + t->control_gap : 0);
    *nat = MAX (*min, sigmaos_space (240));
    return;
  }
  int h = m.field_h;
  if (password_has_error (self)) {
    g_autoptr (PangoLayout) l = password_message (self, for_size >= 0 ? for_size : sigmaos_space (240));
    h += t->label_gap + sigmaos_forms_text_height (l, t->caption);
  }
  *min = *nat = h;
}

static GtkSizeRequestMode
password_request_mode (GtkWidget *w)
{
  return GTK_SIZE_REQUEST_HEIGHT_FOR_WIDTH;
}

static void
password_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  PasswordMetrics m = password_metrics (self);
  float in[4];
  input_insets (in);
  gboolean rtl = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL;
  int lead = (int) in[3] + m.lock_w + t->control_gap;
  int trail = (int) in[1] + (self->revealable ? m.eye_w + t->control_gap : 0);
  int ch;
  gtk_widget_measure (self->text, GTK_ORIENTATION_VERTICAL, -1, NULL, &ch, NULL, NULL);
  int inner = m.field_h - (int) (in[0] + in[2]);
  GtkAllocation a = { rtl ? trail : lead, (int) in[0] + (inner - ch) / 2, MAX (0, width - lead - trail), ch };
  gtk_widget_size_allocate (self->text, &a, -1);
}

/* The eye's hit box: the glyph and `xs` around it. */
static graphene_rect_t
password_eye_rect (SigmaOSPasswordField *self, const PasswordMetrics *m)
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  float in[4];
  input_insets (in);
  float W = gtk_widget_get_width (GTK_WIDGET (self));
  gboolean rtl = gtk_widget_get_direction (GTK_WIDGET (self)) == GTK_TEXT_DIR_RTL;
  float x = rtl ? in[3] : W - in[1] - m->eye_w;
  float y = roundf ((m->field_h - m->line) / 2.0f);
  return GRAPHENE_RECT_INIT (x - t->xs, y - t->xs, m->eye_w + 2 * t->xs, m->line + 2 * t->xs);
}

static void
password_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  PasswordMetrics m = password_metrics (self);
  float W = gtk_widget_get_width (w);
  gboolean rtl = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL;
  gboolean error = password_has_error (self);
  const GdkRGBA *fill;
  const SigmaOSBorder *border;
  input_look (w, self->cursor, &fill, &border);

  gtk_snapshot_save (s);
  gtk_snapshot_translate (s, &GRAPHENE_POINT_INIT ((float) self->shake, 0));
  graphene_rect_t field = GRAPHENE_RECT_INIT (0, 0, W, m.field_h);
  if (error) {
    SigmaOSBorder eb = sigmaos_border_flat (&p->polkit_border_error.color, MAX (1, border->widths[0]));
    sigmaos_draw_surface (s, &field, p->radius, fill, &eb);
  } else {
    sigmaos_draw_surface (s, &field, p->radius, fill, border);
  }
  if (self->flash > 0) {
    GdkRGBA flash = sigmaos_rgba_alpha (&p->polkit_text_error, p->selected.fill.alpha * self->flash);
    sigmaos_draw_fill (s, &field, p->radius, &flash);
  }

  float y = roundf ((m.field_h - m.line) / 2.0f);
  float lock_x = rtl ? W - p->control_padding_x - border->widths[1] - m.lock_w : p->control_padding_x + border->widths[3];
  g_autoptr (PangoLayout) lock = sigmaos_layout (w, LOCK, p->body, FALSE);
  sigmaos_draw_layout (s, lock, lock_x + m.lock_off, y, error ? &p->polkit_text_error : &p->text_dim);
  if (self->revealable) {
    float eye_x = rtl ? p->control_padding_x + border->widths[3] : W - p->control_padding_x - border->widths[1] - m.eye_w;
    g_autoptr (PangoLayout) eye = sigmaos_layout (w, self->revealed ? EYE_OFF : EYE, p->body, FALSE);
    sigmaos_draw_layout (s, eye, eye_x + m.eye_off, y, self->eye_hot ? &p->foreground : &p->text_dim);
  }
  gtk_widget_snapshot_child (w, self->text, s);
  gtk_snapshot_restore (s);

  if (error) {
    g_autoptr (PangoLayout) msg = password_message (self, (int) W);
    if (rtl)
      pango_layout_set_alignment (msg, PANGO_ALIGN_RIGHT);
    sigmaos_draw_layout (s, msg, 0, m.field_h + p->label_gap, &p->polkit_text_error);
  }
}

static gboolean
password_grab_focus (GtkWidget *w)
{
  return gtk_widget_grab_focus (SIGMAOS_PASSWORD_FIELD (w)->text);
}

static void
password_text_activate (GtkText *text, SigmaOSPasswordField *self)
{
  g_signal_emit (self, p_signals[P_ACCEPTED], 0);
}

static gboolean
password_on_eye (SigmaOSPasswordField *self, double x, double y)
{
  if (!self->revealable)
    return FALSE;
  PasswordMetrics m = password_metrics (self);
  graphene_rect_t r = password_eye_rect (self, &m);
  return graphene_rect_contains_point (&r, &GRAPHENE_POINT_INIT (x, y));
}

static void
password_pressed (GtkGestureClick *g, int n, double x, double y, SigmaOSPasswordField *self)
{
  if (password_on_eye (self, x, y)) {
    gtk_gesture_set_state (GTK_GESTURE (g), GTK_EVENT_SEQUENCE_CLAIMED);
    return;
  }
  gtk_widget_grab_focus (self->text);
}

static void
password_released (GtkGestureClick *g, int n, double x, double y, SigmaOSPasswordField *self)
{
  if (password_on_eye (self, x, y))
    sigmaos_password_field_set_revealed (self, !self->revealed);
}

static void
password_set_eye_hot (SigmaOSPasswordField *self, gboolean hot)
{
  if (self->eye_hot == hot)
    return;
  self->eye_hot = hot;
  gtk_widget_set_cursor_from_name (GTK_WIDGET (self), hot ? "pointer" : "text");
  gtk_widget_queue_draw (GTK_WIDGET (self));
}

static void
password_motion (GtkEventControllerMotion *c, double x, double y, SigmaOSPasswordField *self)
{
  password_set_eye_hot (self, password_on_eye (self, x, y));
}

static void
password_leave (GtkEventControllerMotion *c, SigmaOSPasswordField *self)
{
  password_set_eye_hot (self, FALSE);
}

static gboolean
password_tick (GtkWidget *w, GdkFrameClock *clock, gpointer data)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (w);
  double ms = (gdk_frame_clock_get_frame_time (clock) - self->start) / 1000.0;
  double a = sigmaos_space (8);
  /* -a over 35 ms, +a over 50, 0 over 55 (polkit's shake). */
  if (ms < 35)
    self->shake = -a * sigmaos_forms_out_quad (ms / 35);
  else if (ms < 85)
    self->shake = -a + 2 * a * sigmaos_forms_in_out_quad ((ms - 35) / 50);
  else if (ms < 140)
    self->shake = a - a * sigmaos_forms_out_quad ((ms - 85) / 55);
  else
    self->shake = 0;
  self->flash = ms < 400 ? 1 - sigmaos_forms_out_quad (ms / 400) : 0;
  gtk_widget_queue_draw (w);
  if (ms >= 400) {
    self->tick = 0;
    return G_SOURCE_REMOVE;
  }
  return G_SOURCE_CONTINUE;
}

/**
 * sigmaos_password_field_shake:
 * @self: the field
 *
 * Replay the error flash and shake (for a repeated failure). Nothing moves under reduced motion.
 */
void
sigmaos_password_field_shake (SigmaOSPasswordField *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  if (sigmaos_tokens ()->reduce_motion || !gtk_widget_get_mapped (w)) {
    self->shake = self->flash = 0;
    gtk_widget_queue_draw (w);
    return;
  }
  self->start = g_get_monotonic_time ();
  self->flash = 1;
  if (!self->tick)
    self->tick = gtk_widget_add_tick_callback (w, password_tick, NULL, NULL);
}

static void
sigmaos_password_field_init (SigmaOSPasswordField *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->error = g_strdup ("");
  self->text = gtk_text_new ();
  gtk_text_set_visibility (GTK_TEXT (self->text), FALSE);
  gtk_text_set_invisible_char (GTK_TEXT (self->text), 0x2022);
  gtk_text_set_input_purpose (GTK_TEXT (self->text), GTK_INPUT_PURPOSE_PASSWORD);
  gtk_widget_set_parent (self->text, w);
  gtk_editable_init_delegate (GTK_EDITABLE (self));
  g_signal_connect (self->text, "activate", G_CALLBACK (password_text_activate), self);
  GtkGesture *g = gtk_gesture_click_new ();
  g_signal_connect (g, "pressed", G_CALLBACK (password_pressed), self);
  g_signal_connect (g, "released", G_CALLBACK (password_released), self);
  gtk_event_controller_set_propagation_phase (GTK_EVENT_CONTROLLER (g), GTK_PHASE_CAPTURE);
  gtk_widget_add_controller (w, GTK_EVENT_CONTROLLER (g));
  GtkEventController *motion = gtk_event_controller_motion_new ();
  g_signal_connect (motion, "motion", G_CALLBACK (password_motion), self);
  g_signal_connect (motion, "leave", G_CALLBACK (password_leave), self);
  gtk_widget_add_controller (w, motion);
  gtk_widget_set_cursor_from_name (w, "text");
  sigmaos_widget_follow (w);
}

static void
password_dispose (GObject *o)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (o);
  if (self->text)
    gtk_editable_finish_delegate (GTK_EDITABLE (self));
  g_clear_pointer (&self->text, gtk_widget_unparent);
  G_OBJECT_CLASS (sigmaos_password_field_parent_class)->dispose (o);
}

static void
password_finalize (GObject *o)
{
  g_free (SIGMAOS_PASSWORD_FIELD (o)->error);
  G_OBJECT_CLASS (sigmaos_password_field_parent_class)->finalize (o);
}

static void
password_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (o);
  if (gtk_editable_delegate_set_property (o, id, v, pspec))
    return;
  switch (id) {
  case P_PROP_PLACEHOLDER: sigmaos_password_field_set_placeholder_text (self, g_value_get_string (v)); break;
  case P_PROP_REVEALABLE: sigmaos_password_field_set_revealable (self, g_value_get_boolean (v)); break;
  case P_PROP_REVEALED: sigmaos_password_field_set_revealed (self, g_value_get_boolean (v)); break;
  case P_PROP_ERROR: sigmaos_password_field_set_error (self, g_value_get_string (v)); break;
  case P_PROP_CURSOR: sigmaos_password_field_set_cursor (self, g_value_get_boolean (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
password_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSPasswordField *self = SIGMAOS_PASSWORD_FIELD (o);
  if (gtk_editable_delegate_get_property (o, id, v, pspec))
    return;
  switch (id) {
  case P_PROP_PLACEHOLDER: g_value_set_string (v, sigmaos_password_field_get_placeholder_text (self)); break;
  case P_PROP_REVEALABLE: g_value_set_boolean (v, self->revealable); break;
  case P_PROP_REVEALED: g_value_set_boolean (v, self->revealed); break;
  case P_PROP_ERROR: g_value_set_string (v, self->error); break;
  case P_PROP_CURSOR: g_value_set_boolean (v, self->cursor); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_password_field_class_init (SigmaOSPasswordFieldClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = password_dispose;
  oc->finalize = password_finalize;
  oc->set_property = password_set_property;
  oc->get_property = password_get_property;
  wc->measure = password_measure;
  wc->get_request_mode = password_request_mode;
  wc->size_allocate = password_allocate;
  wc->snapshot = password_snapshot;
  wc->grab_focus = password_grab_focus;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  p_props[P_PROP_PLACEHOLDER] = g_param_spec_string ("placeholder-text", NULL, NULL, "", f);
  /**
   * SigmaOSPasswordField:revealable:
   *
   * Show the eye at the end, which flips #SigmaOSPasswordField:revealed.
   */
  p_props[P_PROP_REVEALABLE] = g_param_spec_boolean ("revealable", NULL, NULL, FALSE, f);
  /**
   * SigmaOSPasswordField:revealed:
   *
   * Show the text instead of dots.
   */
  p_props[P_PROP_REVEALED] = g_param_spec_boolean ("revealed", NULL, NULL, FALSE, f);
  /**
   * SigmaOSPasswordField:error:
   *
   * A message under the field; non-empty is the error state (and shakes the field).
   */
  p_props[P_PROP_ERROR] = g_param_spec_string ("error", NULL, NULL, "", f);
  /**
   * SigmaOSPasswordField:cursor:
   *
   * Force the hover-cursor look, as a keyboard-driven panel's cursor does.
   */
  p_props[P_PROP_CURSOR] = g_param_spec_boolean ("cursor", NULL, NULL, FALSE, f);
  g_object_class_install_properties (oc, P_N_PROPS, p_props);
  gtk_editable_install_properties (oc, P_N_PROPS);
  /**
   * SigmaOSPasswordField::accepted:
   *
   * Return in the field.
   */
  p_signals[P_ACCEPTED] = g_signal_new ("accepted", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                        G_TYPE_NONE, 0);
  gtk_widget_class_set_css_name (wc, "sigmaos-password-field");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TEXT_BOX);
}

/**
 * sigmaos_password_field_new:
 *
 * Returns: (transfer floating): an empty password field
 */
GtkWidget *
sigmaos_password_field_new (void)
{
  return g_object_new (SIGMAOS_TYPE_PASSWORD_FIELD, NULL);
}

const char *
sigmaos_password_field_get_placeholder_text (SigmaOSPasswordField *self)
{
  const char *p = gtk_text_get_placeholder_text (GTK_TEXT (self->text));
  return p ? p : "";
}

void
sigmaos_password_field_set_placeholder_text (SigmaOSPasswordField *self, const char *text)
{
  gtk_text_set_placeholder_text (GTK_TEXT (self->text), text);
  g_object_notify_by_pspec (G_OBJECT (self), p_props[P_PROP_PLACEHOLDER]);
}

SIGMAOS_BOOL_ACCESSORS (SigmaOSPasswordField, password_field, revealable, p_props, P_PROP_REVEALABLE, TRUE)
SIGMAOS_BOOL_ACCESSORS (SigmaOSPasswordField, password_field, cursor, p_props, P_PROP_CURSOR, FALSE)

gboolean
sigmaos_password_field_get_revealed (SigmaOSPasswordField *self)
{
  return self->revealed;
}

void
sigmaos_password_field_set_revealed (SigmaOSPasswordField *self, gboolean revealed)
{
  if (self->revealed == !!revealed)
    return;
  self->revealed = !!revealed;
  gtk_text_set_visibility (GTK_TEXT (self->text), self->revealed);
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), p_props[P_PROP_REVEALED]);
}

const char *
sigmaos_password_field_get_error (SigmaOSPasswordField *self)
{
  return self->error;
}

void
sigmaos_password_field_set_error (SigmaOSPasswordField *self, const char *error)
{
  if (!g_strcmp0 (self->error, error))
    return;
  g_free (self->error);
  self->error = g_strdup (error ? error : "");
  gtk_widget_queue_resize (GTK_WIDGET (self));
  if (*self->error)
    sigmaos_password_field_shake (self);
  g_object_notify_by_pspec (G_OBJECT (self), p_props[P_PROP_ERROR]);
}

/**
 * sigmaos_password_field_get_text_widget:
 * @self: the field
 *
 * Returns: (transfer none): the GtkText inside, for what the editable API doesn't cover
 */
GtkText *
sigmaos_password_field_get_text_widget (SigmaOSPasswordField *self)
{
  return GTK_TEXT (self->text);
}

/* ========================================================================== TextArea === */

/**
 * SigmaOSTextArea:
 *
 * A multi-line TextField: the same chrome, padding (`controlPaddingX` × `inputPaddingY`), type
 * and `textFaint` placeholder, wrapping its text. It is #SigmaOSTextArea:min-rows lines tall at
 * least and grows with its text up to #SigmaOSTextArea:max-rows, then scrolls. The text lives
 * in a #GtkTextBuffer ([method@SigmaOS.TextArea.get_buffer]).
 */
struct _SigmaOSTextArea {
  GtkWidget parent_instance;
  GtkWidget *scroller, *view;
  char *placeholder;
  int min_rows, max_rows;
  gboolean cursor;
};

enum { A_PROP_0, A_PROP_TEXT, A_PROP_PLACEHOLDER, A_PROP_MIN_ROWS, A_PROP_MAX_ROWS, A_PROP_CURSOR, A_N_PROPS };
static GParamSpec *a_props[A_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSTextArea, sigmaos_text_area, GTK_TYPE_WIDGET)

static int
area_line_count (SigmaOSTextArea *self, int width)
{
  float in[4];
  input_insets (in);
  g_autofree char *text = sigmaos_text_area_get_text (self);
  g_autoptr (PangoLayout) l = sigmaos_layout (GTK_WIDGET (self), text, sigmaos_tokens ()->body, FALSE);
  pango_layout_set_width (l, MAX (1, width - (int) (in[1] + in[3])) * PANGO_SCALE);
  pango_layout_set_wrap (l, PANGO_WRAP_WORD_CHAR);
  return MAX (1, pango_layout_get_line_count (l));
}

static void
area_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (w);
  float in[4];
  input_insets (in);
  if (o == GTK_ORIENTATION_HORIZONTAL) {
    *min = (int) (in[1] + in[3]) + sigmaos_space (40);
    *nat = MAX (*min, sigmaos_space (240));
    return;
  }
  int width = for_size >= 0 ? for_size : sigmaos_space (240);
  int rows = CLAMP (area_line_count (self, width), self->min_rows, MAX (self->min_rows, self->max_rows));
  *min = *nat = rows * sigmaos_line_height (sigmaos_tokens ()->body) + (int) (in[0] + in[2]);
}

static GtkSizeRequestMode
area_request_mode (GtkWidget *w)
{
  return GTK_SIZE_REQUEST_HEIGHT_FOR_WIDTH;
}

static void
area_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (w);
  float in[4];
  input_insets (in);
  GtkTextView *v = GTK_TEXT_VIEW (self->view);
  /* The view scrolls under the whole field (as Qt's Flickable fills it); the padding is its margin. */
  gtk_text_view_set_left_margin (v, (int) in[3]);
  gtk_text_view_set_right_margin (v, (int) in[1]);
  gtk_text_view_set_top_margin (v, (int) in[0]);
  gtk_text_view_set_bottom_margin (v, (int) in[2]);
  gtk_widget_size_allocate (self->scroller, &(GtkAllocation) { 0, 0, width, height }, -1);
}

static void
area_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  const GdkRGBA *fill;
  const SigmaOSBorder *border;
  input_look (w, self->cursor, &fill, &border);
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, W, H), p->radius, fill, border);
  GtkTextBuffer *b = gtk_text_view_get_buffer (GTK_TEXT_VIEW (self->view));
  if (gtk_text_buffer_get_char_count (b) == 0 && self->placeholder && *self->placeholder) {
    float in[4];
    input_insets (in);
    g_autoptr (PangoLayout) l = sigmaos_layout (w, self->placeholder, p->body, FALSE);
    pango_layout_set_width (l, MAX (1, (int) (W - in[1] - in[3])) * PANGO_SCALE);
    pango_layout_set_wrap (l, PANGO_WRAP_WORD_CHAR);
    if (gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL)
      pango_layout_set_alignment (l, PANGO_ALIGN_RIGHT);
    sigmaos_draw_layout (s, l, in[3], in[0], &p->text_faint);
  }
  gtk_widget_snapshot_child (w, self->scroller, s);
}

static gboolean
area_grab_focus (GtkWidget *w)
{
  return gtk_widget_grab_focus (SIGMAOS_TEXT_AREA (w)->view);
}

static void
area_changed (GtkTextBuffer *b, SigmaOSTextArea *self)
{
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_TEXT]);
}

static void
sigmaos_text_area_init (SigmaOSTextArea *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->min_rows = 3;
  self->max_rows = 6;
  self->placeholder = g_strdup ("");
  self->view = gtk_text_view_new ();
  gtk_text_view_set_wrap_mode (GTK_TEXT_VIEW (self->view), GTK_WRAP_WORD_CHAR);
  gtk_text_view_set_pixels_above_lines (GTK_TEXT_VIEW (self->view), 0);
  gtk_text_view_set_pixels_below_lines (GTK_TEXT_VIEW (self->view), 0);
  self->scroller = gtk_scrolled_window_new ();
  gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (self->scroller), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
  gtk_scrolled_window_set_propagate_natural_height (GTK_SCROLLED_WINDOW (self->scroller), FALSE);
  gtk_scrolled_window_set_has_frame (GTK_SCROLLED_WINDOW (self->scroller), FALSE);
  gtk_scrolled_window_set_child (GTK_SCROLLED_WINDOW (self->scroller), self->view);
  gtk_widget_set_parent (self->scroller, w);
  g_signal_connect_object (gtk_text_view_get_buffer (GTK_TEXT_VIEW (self->view)), "changed", G_CALLBACK (area_changed),
                           self, 0);
  sigmaos_widget_follow (w);
}

static void
area_dispose (GObject *o)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (o);
  g_clear_pointer (&self->scroller, gtk_widget_unparent);
  self->view = NULL;
  G_OBJECT_CLASS (sigmaos_text_area_parent_class)->dispose (o);
}

static void
area_finalize (GObject *o)
{
  g_free (SIGMAOS_TEXT_AREA (o)->placeholder);
  G_OBJECT_CLASS (sigmaos_text_area_parent_class)->finalize (o);
}

static void
area_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (o);
  switch (id) {
  case A_PROP_TEXT: sigmaos_text_area_set_text (self, g_value_get_string (v)); break;
  case A_PROP_PLACEHOLDER: sigmaos_text_area_set_placeholder_text (self, g_value_get_string (v)); break;
  case A_PROP_MIN_ROWS: sigmaos_text_area_set_min_rows (self, g_value_get_int (v)); break;
  case A_PROP_MAX_ROWS: sigmaos_text_area_set_max_rows (self, g_value_get_int (v)); break;
  case A_PROP_CURSOR: sigmaos_text_area_set_cursor (self, g_value_get_boolean (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
area_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSTextArea *self = SIGMAOS_TEXT_AREA (o);
  switch (id) {
  case A_PROP_TEXT: g_value_take_string (v, sigmaos_text_area_get_text (self)); break;
  case A_PROP_PLACEHOLDER: g_value_set_string (v, self->placeholder); break;
  case A_PROP_MIN_ROWS: g_value_set_int (v, self->min_rows); break;
  case A_PROP_MAX_ROWS: g_value_set_int (v, self->max_rows); break;
  case A_PROP_CURSOR: g_value_set_boolean (v, self->cursor); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
sigmaos_text_area_class_init (SigmaOSTextAreaClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = area_dispose;
  oc->finalize = area_finalize;
  oc->set_property = area_set_property;
  oc->get_property = area_get_property;
  wc->measure = area_measure;
  wc->get_request_mode = area_request_mode;
  wc->size_allocate = area_allocate;
  wc->snapshot = area_snapshot;
  wc->grab_focus = area_grab_focus;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  a_props[A_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", f);
  a_props[A_PROP_PLACEHOLDER] = g_param_spec_string ("placeholder-text", NULL, NULL, "", f);
  /**
   * SigmaOSTextArea:min-rows:
   *
   * The fewest lines it is tall.
   */
  a_props[A_PROP_MIN_ROWS] = g_param_spec_int ("min-rows", NULL, NULL, 1, G_MAXINT, 3, f);
  /**
   * SigmaOSTextArea:max-rows:
   *
   * The most lines it grows to before it scrolls.
   */
  a_props[A_PROP_MAX_ROWS] = g_param_spec_int ("max-rows", NULL, NULL, 1, G_MAXINT, 6, f);
  /**
   * SigmaOSTextArea:cursor:
   *
   * Force the hover-cursor look, as a keyboard-driven panel's cursor does.
   */
  a_props[A_PROP_CURSOR] = g_param_spec_boolean ("cursor", NULL, NULL, FALSE, f);
  g_object_class_install_properties (oc, A_N_PROPS, a_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-text-area");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_TEXT_BOX);
}

/**
 * sigmaos_text_area_new:
 *
 * Returns: (transfer floating): an empty text area
 */
GtkWidget *
sigmaos_text_area_new (void)
{
  return g_object_new (SIGMAOS_TYPE_TEXT_AREA, NULL);
}

/**
 * sigmaos_text_area_get_text:
 * @self: the area
 *
 * Returns: (transfer full): the whole text
 */
char *
sigmaos_text_area_get_text (SigmaOSTextArea *self)
{
  GtkTextBuffer *b = gtk_text_view_get_buffer (GTK_TEXT_VIEW (self->view));
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds (b, &start, &end);
  return gtk_text_buffer_get_text (b, &start, &end, FALSE);
}

void
sigmaos_text_area_set_text (SigmaOSTextArea *self, const char *text)
{
  gtk_text_buffer_set_text (gtk_text_view_get_buffer (GTK_TEXT_VIEW (self->view)), text ? text : "", -1);
}

const char *
sigmaos_text_area_get_placeholder_text (SigmaOSTextArea *self)
{
  return self->placeholder;
}

void
sigmaos_text_area_set_placeholder_text (SigmaOSTextArea *self, const char *text)
{
  if (!g_strcmp0 (self->placeholder, text))
    return;
  g_free (self->placeholder);
  self->placeholder = g_strdup (text ? text : "");
  gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_PLACEHOLDER]);
}

int
sigmaos_text_area_get_min_rows (SigmaOSTextArea *self)
{
  return self->min_rows;
}

void
sigmaos_text_area_set_min_rows (SigmaOSTextArea *self, int rows)
{
  rows = MAX (1, rows);
  if (self->min_rows == rows)
    return;
  self->min_rows = rows;
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_MIN_ROWS]);
}

int
sigmaos_text_area_get_max_rows (SigmaOSTextArea *self)
{
  return self->max_rows;
}

void
sigmaos_text_area_set_max_rows (SigmaOSTextArea *self, int rows)
{
  rows = MAX (1, rows);
  if (self->max_rows == rows)
    return;
  self->max_rows = rows;
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), a_props[A_PROP_MAX_ROWS]);
}

SIGMAOS_BOOL_ACCESSORS (SigmaOSTextArea, text_area, cursor, a_props, A_PROP_CURSOR, FALSE)

/**
 * sigmaos_text_area_get_buffer:
 * @self: the area
 *
 * Returns: (transfer none): the text's buffer
 */
GtkTextBuffer *
sigmaos_text_area_get_buffer (SigmaOSTextArea *self)
{
  return gtk_text_view_get_buffer (GTK_TEXT_VIEW (self->view));
}

/**
 * sigmaos_text_area_get_text_view:
 * @self: the area
 *
 * Returns: (transfer none): the GtkTextView inside
 */
GtkTextView *
sigmaos_text_area_get_text_view (SigmaOSTextArea *self)
{
  return GTK_TEXT_VIEW (self->view);
}
