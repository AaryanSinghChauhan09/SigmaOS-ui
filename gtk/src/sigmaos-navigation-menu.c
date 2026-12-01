/* sigmaos-navigation-menu.c: Menu (Menu.qml), MenuItem (MenuItem.qml), MenuSection
 * (MenuSection.qml), MenuSeparator (MenuSeparator.qml) and ContextMenu (ContextMenu.qml), drawn
 * as the Qt kit draws them. */
#include "sigmaos-navigation-private.h"

#include <math.h>

/* ================================================================================== Menu === */

/**
 * SigmaOSMenu:
 *
 * A menu: #SigmaOSMenuItem rows, #SigmaOSMenuSeparator rules and #SigmaOSMenuSection labels on
 * the menu surface (`surfaces.menu` background and border, Hyprland's rounding), `sm` inside its
 * border, at least #SigmaOSMenu:minimum-width wide.
 *
 * Give it a #SigmaOSMenu:trigger and sigmaos_menu_open() opens it `gap` below the trigger, in a
 * popover the trigger owns; sigmaos_menu_popup() opens it at a point. #SigmaOSMenu:held draws it
 * open in place (put it in a layout) with no positioning or dismissal, for galleries and stills.
 *
 * Keyboard (while open it holds the focus): Up/Down or k/j move the cursor over enabled rows and
 * wrap, Home/End jump, Return, Enter or Space runs the row, Right or l opens its submenu, Left or
 * h goes back out of a submenu, Escape closes. A press outside closes it. Running a row closes
 * the whole chain (a held menu stays, with the keys back).
 */
typedef struct {
  GtkWidget *box;
  gboolean opened, held;
  GtkWidget *trigger; /* weak */
  int gap;            /* -1: xs */
  int minimum_width;  /* -1: space(160) */
  int current_index;
  SigmaOSMenu *parent_menu; /* while open as another's submenu */
  GtkPopover *popover;      /* weak: its parent (the trigger, a target, a row) owns it */
} SigmaOSMenuPrivate;

enum { MN_PROP_0, MN_PROP_OPENED, MN_PROP_HELD, MN_PROP_TRIGGER, MN_PROP_GAP, MN_PROP_MINIMUM_WIDTH,
       MN_PROP_CURRENT_INDEX, MN_PROP_HAS_ICONS, MN_PROP_HAS_MARKS, MN_N_PROPS };
static GParamSpec *mn_props[MN_N_PROPS];
enum { MN_TRIGGERED, MN_CLOSED, MN_N_SIGNALS };
static guint mn_signals[MN_N_SIGNALS];

static void menu_buildable_init (GtkBuildableIface *iface);
G_DEFINE_TYPE_WITH_CODE (SigmaOSMenu, sigmaos_menu, GTK_TYPE_WIDGET,
                         G_ADD_PRIVATE (SigmaOSMenu)
                         G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, menu_buildable_init))

#define MENU_PRIV(m) ((SigmaOSMenuPrivate *) sigmaos_menu_get_instance_private (SIGMAOS_MENU (m)))

/* ============================================================================== MenuItem === */

/**
 * SigmaOSMenuItem:
 *
 * One row of an #SigmaOSMenu: an optional leading glyph, the label, a dim shortcut hint at the
 * right, and a trailing mark: an accent check (a radio dot when #SigmaOSMenuItem:exclusive) when
 * #SigmaOSMenuItem:checked, or a chevron when it opens a submenu. Under the pointer or the
 * menu's keyboard cursor it takes the menu surface's selected background and text. Insensitive
 * rows are faint and inert; destructive rows are urgent.
 *
 * Running it (a click, or Return/Space on the menu's cursor) opens its submenu, or flips a
 * checkable row (an exclusive one checks itself and unchecks the exclusive rows next to it),
 * emits ::triggered, then the menu's ::triggered, and closes the menu.
 */
struct _SigmaOSMenuItem {
  GtkWidget parent_instance;
  char *text, *icon, *shortcut;
  gboolean checkable, checked, exclusive, destructive, cursor, has_submenu;
  SigmaOSMenu *submenu; /* owned */
};

enum { MI_PROP_0, MI_PROP_TEXT, MI_PROP_ICON, MI_PROP_SHORTCUT, MI_PROP_CHECKABLE, MI_PROP_CHECKED, MI_PROP_EXCLUSIVE,
       MI_PROP_DESTRUCTIVE, MI_PROP_CURSOR, MI_PROP_HAS_SUBMENU, MI_PROP_SUBMENU, MI_PROP_HIGHLIGHTED, MI_PROP_HOT,
       MI_N_PROPS };
static GParamSpec *mi_props[MI_N_PROPS];
enum { MI_TRIGGERED, MI_N_SIGNALS };
static guint mi_signals[MI_N_SIGNALS];

static void item_buildable_init (GtkBuildableIface *iface);
G_DEFINE_FINAL_TYPE_WITH_CODE (SigmaOSMenuItem, sigmaos_menu_item, GTK_TYPE_WIDGET,
                               G_IMPLEMENT_INTERFACE (GTK_TYPE_BUILDABLE, item_buildable_init))

/* ---- the menu's rows --------------------------------------------------------------------- */

static void menu_open_submenu (SigmaOSMenu *self, SigmaOSMenuItem *item);
static void menu_item_triggered (SigmaOSMenu *self, SigmaOSMenuItem *item);

static gboolean
is_row (GtkWidget *c)
{
  return SIGMAOS_IS_MENU_ITEM (c) && gtk_widget_get_visible (c);
}

static GPtrArray *
menu_rows (SigmaOSMenu *self)
{
  GPtrArray *rows = g_ptr_array_new ();
  for (GtkWidget *c = gtk_widget_get_first_child (MENU_PRIV (self)->box); c; c = gtk_widget_get_next_sibling (c))
    if (is_row (c))
      g_ptr_array_add (rows, c);
  return rows;
}

static int
menu_row_index (SigmaOSMenu *self, SigmaOSMenuItem *item)
{
  int i = 0;
  for (GtkWidget *c = gtk_widget_get_first_child (MENU_PRIV (self)->box); c; c = gtk_widget_get_next_sibling (c)) {
    if (!is_row (c))
      continue;
    if (c == GTK_WIDGET (item))
      return i;
    i++;
  }
  return -1;
}

static void
menu_redraw_rows (SigmaOSMenu *self, gboolean resize)
{
  for (GtkWidget *c = gtk_widget_get_first_child (MENU_PRIV (self)->box); c; c = gtk_widget_get_next_sibling (c)) {
    if (resize)
      gtk_widget_queue_resize (c);
    else
      gtk_widget_queue_draw (c);
  }
}

/* The rows' reserve flags or sizes changed: every row relays out. */
static void
menu_reflow (SigmaOSMenu *self)
{
  menu_redraw_rows (self, TRUE);
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_HAS_ICONS]);
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_HAS_MARKS]);
}

static void
menu_insets (float in[4])
{
  const SigmaOSTokens *t = sigmaos_tokens ();
  for (int i = 0; i < 4; i++)
    in[i] = t->menu.border.widths[i] + t->sm;
}

static int
menu_min_width (SigmaOSMenu *self)
{
  int w = MENU_PRIV (self)->minimum_width;
  return w >= 0 ? w : sigmaos_space (160);
}

/* ---- Menu widget ------------------------------------------------------------------------- */

static void
menu_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (w);
  float in[4];
  menu_insets (in);
  int bmin, bnat;
  gtk_widget_measure (priv->box, o, -1, &bmin, &bnat, NULL, NULL);
  if (o == GTK_ORIENTATION_HORIZONTAL) {
    *min = *nat = MAX (menu_min_width (SIGMAOS_MENU (w)), bnat) + (int) ceilf (in[1] + in[3]);
  } else {
    *min = *nat = bnat + (int) ceilf (in[0] + in[2]);
  }
}

static void
menu_allocate (GtkWidget *w, int width, int height, int baseline)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (w);
  float in[4];
  menu_insets (in);
  GtkAllocation a = { (int) in[3], (int) in[0], MAX (0, width - (int) (in[1] + in[3])), MAX (0, height - (int) (in[0] + in[2])) };
  gtk_widget_size_allocate (priv->box, &a, -1);
}

static void
menu_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  sigmaos_draw_surface (s, &GRAPHENE_RECT_INIT (0, 0, gtk_widget_get_width (w), gtk_widget_get_height (w)), p->radius,
                        &p->menu.background, &p->menu.border);
  gtk_widget_snapshot_child (w, MENU_PRIV (w)->box, s);
}

static void
menu_move (SigmaOSMenu *self, int step)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  g_autoptr (GPtrArray) rows = menu_rows (self);
  int n = (int) rows->len;
  if (n == 0)
    return;
  int i = priv->current_index < 0 ? (step > 0 ? -1 : n) : priv->current_index;
  for (int tries = 0; tries < n; tries++) {
    i = ((i + step) % n + n) % n;
    if (gtk_widget_get_sensitive (g_ptr_array_index (rows, i))) {
      sigmaos_menu_set_current_index (self, i);
      return;
    }
  }
}

static void
menu_jump (SigmaOSMenu *self, gboolean to_end)
{
  MENU_PRIV (self)->current_index = -1;
  menu_move (self, to_end ? -1 : 1);
}

static void
menu_close_submenus (SigmaOSMenu *self)
{
  g_autoptr (GPtrArray) rows = menu_rows (self);
  for (guint i = 0; i < rows->len; i++) {
    SigmaOSMenuItem *item = g_ptr_array_index (rows, i);
    if (item->submenu && MENU_PRIV (item->submenu)->opened)
      sigmaos_menu_close (item->submenu);
  }
}

static SigmaOSMenu *
menu_root (SigmaOSMenu *self)
{
  SigmaOSMenu *m = self;
  while (MENU_PRIV (m)->parent_menu)
    m = MENU_PRIV (m)->parent_menu;
  return m;
}

static void
menu_close_all (SigmaOSMenu *self)
{
  SigmaOSMenu *m = menu_root (self);
  if (!MENU_PRIV (m)->held) {
    sigmaos_menu_close (m);
  } else {
    /* A held menu stays: the keys come back to it from the submenu that just closed. */
    menu_close_submenus (m);
    gtk_widget_grab_focus (GTK_WIDGET (m));
  }
}

static void
menu_item_triggered (SigmaOSMenu *self, SigmaOSMenuItem *item)
{
  SigmaOSMenu *root = menu_root (self);
  g_object_ref (item);
  g_signal_emit (root, mn_signals[MN_TRIGGERED], 0, item);
  menu_close_all (self);
  g_object_unref (item);
}

static void
menu_popover_closed (GtkPopover *pop, SigmaOSMenu *self)
{
  /* Dismissed from outside (a press outside the popup): the menu closes too. */
  if (MENU_PRIV (self)->opened)
    sigmaos_menu_close (self);
}

static void menu_anchor_destroyed (GtkWidget *anchor, SigmaOSMenu *self);

/* Takes the menu out of its popover and drops the popover. The caller gets a reference to the
 * menu, to hand on or release. */
static void
menu_drop_popover (SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  g_object_ref (self);
  if (!priv->popover)
    return;
  GtkPopover *old = priv->popover;
  GtkWidget *anchor = gtk_widget_get_parent (GTK_WIDGET (old));
  g_object_remove_weak_pointer (G_OBJECT (old), (gpointer *) &priv->popover);
  priv->popover = NULL;
  g_signal_handlers_disconnect_by_data (old, self);
  if (anchor)
    g_signal_handlers_disconnect_by_func (anchor, menu_anchor_destroyed, self);
  gtk_popover_set_child (old, NULL);
  gtk_widget_unparent (GTK_WIDGET (old));
}

/* The widget the popover hangs off is going: take the popover off it (GTK wants children gone
 * before a widget finalizes), which releases the menu. */
static void
menu_anchor_destroyed (GtkWidget *anchor, SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->popover && gtk_widget_get_parent (GTK_WIDGET (priv->popover)) == anchor) {
    menu_drop_popover (self);
    g_object_unref (self);
  }
}

/* The popover the menu floats in, a child of `anchor` (made on first use, moved when the anchor
 * changes). NULL when the menu sits in a layout of its own. */
static GtkPopover *
menu_popover_on (SigmaOSMenu *self, GtkWidget *anchor)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  GtkWidget *me = GTK_WIDGET (self);
  if (!anchor)
    return priv->popover;
  if (priv->popover && gtk_widget_get_parent (GTK_WIDGET (priv->popover)) == anchor)
    return priv->popover;
  if (priv->popover)
    menu_drop_popover (self);
  else if (gtk_widget_get_parent (me))
    return NULL;
  else
    g_object_ref (me);
  priv->popover = sigmaos_popup_new (anchor, me);
  g_object_unref (me);
  g_object_add_weak_pointer (G_OBJECT (priv->popover), (gpointer *) &priv->popover);
  g_signal_connect (priv->popover, "closed", G_CALLBACK (menu_popover_closed), self);
  g_signal_connect_object (anchor, "destroy", G_CALLBACK (menu_anchor_destroyed), self, 0);
  return priv->popover;
}

static void
menu_show (SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  sigmaos_menu_set_current_index (self, -1);
  if (!priv->opened) {
    priv->opened = TRUE;
    g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_OPENED]);
  }
}

static void
menu_open_submenu (SigmaOSMenu *self, SigmaOSMenuItem *item)
{
  SigmaOSMenu *sub = item ? item->submenu : NULL;
  if (!sub)
    return;
  menu_close_submenus (self);
  sigmaos_menu_set_current_index (self, menu_row_index (self, item));
  MENU_PRIV (sub)->parent_menu = self;
  menu_show (sub);
  GtkPopover *pop = menu_popover_on (sub, GTK_WIDGET (item));
  if (pop) {
    float in[4], sub_in[4];
    menu_insets (in);
    menu_insets (sub_in);
    gboolean rtl = gtk_widget_get_direction (GTK_WIDGET (item)) == GTK_TEXT_DIR_RTL;
    int w = MAX (1, gtk_widget_get_width (GTK_WIDGET (item)));
    gtk_popover_set_position (pop, rtl ? GTK_POS_LEFT : GTK_POS_RIGHT);
    gtk_widget_set_valign (GTK_WIDGET (pop), GTK_ALIGN_START);
    gtk_popover_set_pointing_to (pop, &(GdkRectangle) { 0, 0, w, 1 });
    gtk_popover_set_offset (pop, (int) (rtl ? -in[3] : in[1]), (int) -sub_in[0]);
    gtk_popover_popup (pop);
  }
  menu_move (sub, 1);
  gtk_widget_grab_focus (GTK_WIDGET (sub));
}

/**
 * sigmaos_menu_handle_key:
 * @self: the menu
 * @keyval: the key
 * @state: its modifiers
 *
 * Handles a key for the menu, for a panel's own key catcher (the menu's own key controller calls
 * it while the menu has the focus).
 *
 * Returns: %TRUE when the key was the menu's
 */
gboolean
sigmaos_menu_handle_key (SigmaOSMenu *self, guint keyval, GdkModifierType state)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (state & (GDK_CONTROL_MASK | GDK_ALT_MASK | GDK_SUPER_MASK))
    return FALSE;
  if (keyval == GDK_KEY_Down || keyval == GDK_KEY_KP_Down || keyval == GDK_KEY_j) {
    menu_move (self, 1);
  } else if (keyval == GDK_KEY_Up || keyval == GDK_KEY_KP_Up || keyval == GDK_KEY_k) {
    menu_move (self, -1);
  } else if (keyval == GDK_KEY_Home || keyval == GDK_KEY_KP_Home) {
    menu_jump (self, FALSE);
  } else if (keyval == GDK_KEY_End || keyval == GDK_KEY_KP_End) {
    menu_jump (self, TRUE);
  } else if (sigmaos_key_is_activate (keyval)) {
    SigmaOSMenuItem *item = sigmaos_menu_get_current_item (self);
    if (item)
      sigmaos_menu_item_activate (item);
  } else if (keyval == GDK_KEY_Escape) {
    if (priv->parent_menu) {
      SigmaOSMenu *back = priv->parent_menu;
      sigmaos_menu_close (self);
      gtk_widget_grab_focus (GTK_WIDGET (back));
    } else {
      sigmaos_menu_close (self);
    }
  } else {
    guint k = sigmaos_reading_key (GTK_WIDGET (self), keyval, TRUE);
    if (k == GDK_KEY_Right || k == GDK_KEY_KP_Right) {
      SigmaOSMenuItem *item = sigmaos_menu_get_current_item (self);
      if (item && sigmaos_menu_item_get_has_submenu (item))
        menu_open_submenu (self, item);
    } else if (k == GDK_KEY_Left || k == GDK_KEY_KP_Left) {
      if (priv->parent_menu) {
        SigmaOSMenu *back = priv->parent_menu;
        sigmaos_menu_close (self);
        gtk_widget_grab_focus (GTK_WIDGET (back));
      }
    } else {
      return FALSE;
    }
  }
  return TRUE;
}

static gboolean
menu_key (GtkWidget *w, guint keyval, GdkModifierType state)
{
  return sigmaos_menu_handle_key (SIGMAOS_MENU (w), keyval, state);
}

static void
menu_child_visible (GtkWidget *child, GParamSpec *pspec, SigmaOSMenu *self)
{
  menu_reflow (self);
}

static void
sigmaos_menu_init (SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  GtkWidget *w = GTK_WIDGET (self);
  priv->gap = -1;
  priv->minimum_width = -1;
  priv->current_index = -1;
  priv->box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_parent (priv->box, w);
  gtk_widget_set_focusable (w, TRUE);
  sigmaos_widget_follow (w);
  sigmaos_widget_add_keys (w, menu_key);
}

static void
menu_dispose (GObject *o)
{
  SigmaOSMenu *self = SIGMAOS_MENU (o);
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->trigger) {
    g_object_remove_weak_pointer (G_OBJECT (priv->trigger), (gpointer *) &priv->trigger);
    priv->trigger = NULL;
  }
  if (priv->popover) {
    g_object_remove_weak_pointer (G_OBJECT (priv->popover), (gpointer *) &priv->popover);
    g_signal_handlers_disconnect_by_data (priv->popover, self);
    priv->popover = NULL;
  }
  g_clear_pointer (&priv->box, gtk_widget_unparent);
  G_OBJECT_CLASS (sigmaos_menu_parent_class)->dispose (o);
}

static void
menu_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSMenu *self = SIGMAOS_MENU (o);
  switch (id) {
  case MN_PROP_HELD: sigmaos_menu_set_held (self, g_value_get_boolean (v)); break;
  case MN_PROP_TRIGGER: sigmaos_menu_set_trigger (self, g_value_get_object (v)); break;
  case MN_PROP_GAP: sigmaos_menu_set_gap (self, g_value_get_int (v)); break;
  case MN_PROP_MINIMUM_WIDTH: sigmaos_menu_set_minimum_width (self, g_value_get_int (v)); break;
  case MN_PROP_CURRENT_INDEX: sigmaos_menu_set_current_index (self, g_value_get_int (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
menu_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSMenu *self = SIGMAOS_MENU (o);
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  switch (id) {
  case MN_PROP_OPENED: g_value_set_boolean (v, priv->opened); break;
  case MN_PROP_HELD: g_value_set_boolean (v, priv->held); break;
  case MN_PROP_TRIGGER: g_value_set_object (v, priv->trigger); break;
  case MN_PROP_GAP: g_value_set_int (v, priv->gap); break;
  case MN_PROP_MINIMUM_WIDTH: g_value_set_int (v, priv->minimum_width); break;
  case MN_PROP_CURRENT_INDEX: g_value_set_int (v, priv->current_index); break;
  case MN_PROP_HAS_ICONS: g_value_set_boolean (v, sigmaos_menu_get_has_icons (self)); break;
  case MN_PROP_HAS_MARKS: g_value_set_boolean (v, sigmaos_menu_get_has_marks (self)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static GtkBuildableIface *menu_parent_buildable;

static void
menu_add_child (GtkBuildable *b, GtkBuilder *builder, GObject *child, const char *type)
{
  if (GTK_IS_WIDGET (child))
    sigmaos_menu_append (SIGMAOS_MENU (b), GTK_WIDGET (child));
  else
    menu_parent_buildable->add_child (b, builder, child, type);
}

static void
menu_buildable_init (GtkBuildableIface *iface)
{
  menu_parent_buildable = g_type_interface_peek_parent (iface);
  iface->add_child = menu_add_child;
}

static void
sigmaos_menu_class_init (SigmaOSMenuClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = menu_dispose;
  oc->set_property = menu_set_property;
  oc->get_property = menu_get_property;
  wc->measure = menu_measure;
  wc->size_allocate = menu_allocate;
  wc->snapshot = menu_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  const GParamFlags ro = G_PARAM_READABLE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  /**
   * SigmaOSMenu:opened:
   *
   * Open: by sigmaos_menu_open(), sigmaos_menu_popup() or as a submenu, until it closes.
   */
  mn_props[MN_PROP_OPENED] = g_param_spec_boolean ("opened", NULL, NULL, FALSE, ro);
  /**
   * SigmaOSMenu:held:
   *
   * Drawn open in place (in a layout), with no positioning and no dismissal.
   */
  mn_props[MN_PROP_HELD] = g_param_spec_boolean ("held", NULL, NULL, FALSE, f);
  /**
   * SigmaOSMenu:trigger:
   *
   * The widget sigmaos_menu_open() opens the menu below. It owns the menu from then on.
   */
  mn_props[MN_PROP_TRIGGER] = g_param_spec_object ("trigger", NULL, NULL, GTK_TYPE_WIDGET, f);
  /**
   * SigmaOSMenu:gap:
   *
   * The distance from the trigger, or -1 for `xs`.
   */
  mn_props[MN_PROP_GAP] = g_param_spec_int ("gap", NULL, NULL, -1, G_MAXINT, -1, f);
  /**
   * SigmaOSMenu:minimum-width:
   *
   * The narrowest the rows get, or -1 for `space(160)`.
   */
  mn_props[MN_PROP_MINIMUM_WIDTH] = g_param_spec_int ("minimum-width", NULL, NULL, -1, G_MAXINT, -1, f);
  /**
   * SigmaOSMenu:current-index:
   *
   * The keyboard cursor: an index into the visible #SigmaOSMenuItem rows, or -1.
   */
  mn_props[MN_PROP_CURRENT_INDEX] = g_param_spec_int ("current-index", NULL, NULL, -1, G_MAXINT, -1, f);
  /**
   * SigmaOSMenu:has-icons:
   *
   * Some row has a leading glyph, so every row reserves the glyph column.
   */
  mn_props[MN_PROP_HAS_ICONS] = g_param_spec_boolean ("has-icons", NULL, NULL, FALSE, ro);
  /**
   * SigmaOSMenu:has-marks:
   *
   * Some row is checkable or opens a submenu, so every row reserves the mark column.
   */
  mn_props[MN_PROP_HAS_MARKS] = g_param_spec_boolean ("has-marks", NULL, NULL, FALSE, ro);
  g_object_class_install_properties (oc, MN_N_PROPS, mn_props);
  /**
   * SigmaOSMenu::triggered:
   * @self: the menu
   * @item: the row that ran
   *
   * A row ran, in this menu or one of its submenus. The menu has closed itself unless held.
   */
  mn_signals[MN_TRIGGERED] = g_signal_new ("triggered", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
                                           NULL, G_TYPE_NONE, 1, SIGMAOS_TYPE_MENU_ITEM);
  /**
   * SigmaOSMenu::closed:
   *
   * The open menu closed: Escape, a press outside, a row ran, or sigmaos_menu_close().
   */
  mn_signals[MN_CLOSED] = g_signal_new ("closed", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL, NULL,
                                        G_TYPE_NONE, 0);
  gtk_widget_class_set_css_name (wc, "sigmaos-menu");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_MENU);
}

/**
 * sigmaos_menu_new:
 *
 * Returns: (transfer floating): an empty menu; add rows with sigmaos_menu_append()
 */
GtkWidget *
sigmaos_menu_new (void)
{
  return g_object_new (SIGMAOS_TYPE_MENU, NULL);
}

/**
 * sigmaos_menu_append:
 * @self: the menu
 * @row: (transfer floating): an #SigmaOSMenuItem, #SigmaOSMenuSeparator or #SigmaOSMenuSection
 */
void
sigmaos_menu_append (SigmaOSMenu *self, GtkWidget *row)
{
  gtk_box_append (GTK_BOX (MENU_PRIV (self)->box), row);
  g_signal_connect_object (row, "notify::visible", G_CALLBACK (menu_child_visible), self, 0);
  menu_reflow (self);
}

/**
 * sigmaos_menu_remove:
 * @self: the menu
 * @row: a row of the menu
 */
void
sigmaos_menu_remove (SigmaOSMenu *self, GtkWidget *row)
{
  g_signal_handlers_disconnect_by_data (row, self);
  gtk_box_remove (GTK_BOX (MENU_PRIV (self)->box), row);
  sigmaos_menu_set_current_index (self, -1);
  menu_reflow (self);
}

/**
 * sigmaos_menu_append_item:
 * @self: the menu
 * @text: the label
 *
 * Returns: (transfer none): the new row, to set up further
 */
SigmaOSMenuItem *
sigmaos_menu_append_item (SigmaOSMenu *self, const char *text)
{
  GtkWidget *item = sigmaos_menu_item_new (text);
  sigmaos_menu_append (self, item);
  return SIGMAOS_MENU_ITEM (item);
}

void
sigmaos_menu_append_separator (SigmaOSMenu *self)
{
  sigmaos_menu_append (self, sigmaos_menu_separator_new ());
}

void
sigmaos_menu_append_section (SigmaOSMenu *self, const char *text)
{
  sigmaos_menu_append (self, sigmaos_menu_section_new (text));
}

/**
 * sigmaos_menu_get_n_rows:
 * @self: the menu
 *
 * Returns: how many visible #SigmaOSMenuItem rows the cursor walks
 */
guint
sigmaos_menu_get_n_rows (SigmaOSMenu *self)
{
  g_autoptr (GPtrArray) rows = menu_rows (self);
  return rows->len;
}

/**
 * sigmaos_menu_get_row:
 * @self: the menu
 * @index: an index into the visible rows
 *
 * Returns: (transfer none) (nullable): the row
 */
SigmaOSMenuItem *
sigmaos_menu_get_row (SigmaOSMenu *self, guint index)
{
  g_autoptr (GPtrArray) rows = menu_rows (self);
  return index < rows->len ? g_ptr_array_index (rows, index) : NULL;
}

/**
 * sigmaos_menu_get_current_item:
 * @self: the menu
 *
 * Returns: (transfer none) (nullable): the row under the keyboard cursor
 */
SigmaOSMenuItem *
sigmaos_menu_get_current_item (SigmaOSMenu *self)
{
  int i = MENU_PRIV (self)->current_index;
  return i >= 0 ? sigmaos_menu_get_row (self, (guint) i) : NULL;
}

int
sigmaos_menu_get_current_index (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->current_index;
}

void
sigmaos_menu_set_current_index (SigmaOSMenu *self, int index)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  index = MAX (-1, index);
  if (priv->current_index == index)
    return;
  priv->current_index = index;
  menu_redraw_rows (self, FALSE);
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_CURRENT_INDEX]);
}

gboolean
sigmaos_menu_get_opened (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->opened;
}

gboolean
sigmaos_menu_get_held (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->held;
}

void
sigmaos_menu_set_held (SigmaOSMenu *self, gboolean held)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->held == !!held)
    return;
  priv->held = !!held;
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_HELD]);
}

/**
 * sigmaos_menu_get_trigger:
 * @self: the menu
 *
 * Returns: (transfer none) (nullable): the widget it opens below
 */
GtkWidget *
sigmaos_menu_get_trigger (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->trigger;
}

/**
 * sigmaos_menu_set_trigger:
 * @self: the menu
 * @trigger: (nullable): the widget sigmaos_menu_open() opens it below
 *
 * Unless the menu is in a layout (held), the trigger takes it: the menu floats in a popover the
 * trigger owns.
 */
void
sigmaos_menu_set_trigger (SigmaOSMenu *self, GtkWidget *trigger)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->trigger == trigger)
    return;
  if (priv->trigger)
    g_object_remove_weak_pointer (G_OBJECT (priv->trigger), (gpointer *) &priv->trigger);
  priv->trigger = trigger;
  if (trigger) {
    g_object_add_weak_pointer (G_OBJECT (trigger), (gpointer *) &priv->trigger);
    if (!priv->held)
      menu_popover_on (self, trigger);
  }
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_TRIGGER]);
}

int
sigmaos_menu_get_gap (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->gap;
}

void
sigmaos_menu_set_gap (SigmaOSMenu *self, int gap)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->gap == gap)
    return;
  priv->gap = gap;
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_GAP]);
}

int
sigmaos_menu_get_minimum_width (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->minimum_width;
}

void
sigmaos_menu_set_minimum_width (SigmaOSMenu *self, int width)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  if (priv->minimum_width == width)
    return;
  priv->minimum_width = width;
  gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_MINIMUM_WIDTH]);
}

gboolean
sigmaos_menu_get_has_icons (SigmaOSMenu *self)
{
  g_autoptr (GPtrArray) rows = menu_rows (self);
  for (guint i = 0; i < rows->len; i++) {
    SigmaOSMenuItem *r = g_ptr_array_index (rows, i);
    if (r->icon && *r->icon)
      return TRUE;
  }
  return FALSE;
}

gboolean
sigmaos_menu_get_has_marks (SigmaOSMenu *self)
{
  g_autoptr (GPtrArray) rows = menu_rows (self);
  for (guint i = 0; i < rows->len; i++) {
    SigmaOSMenuItem *r = g_ptr_array_index (rows, i);
    if (r->checkable || sigmaos_menu_item_get_has_submenu (r))
      return TRUE;
  }
  return FALSE;
}

/**
 * sigmaos_menu_get_parent_menu:
 * @self: the menu
 *
 * Returns: (transfer none) (nullable): the menu this one last opened from as a submenu
 */
SigmaOSMenu *
sigmaos_menu_get_parent_menu (SigmaOSMenu *self)
{
  return MENU_PRIV (self)->parent_menu;
}

/**
 * sigmaos_menu_open:
 * @self: the menu
 *
 * Opens the menu `gap` below its #SigmaOSMenu:trigger, its left edges lined up, with the focus.
 */
void
sigmaos_menu_open (SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  menu_show (self);
  GtkPopover *pop = priv->held ? NULL : menu_popover_on (self, priv->trigger);
  if (pop && priv->trigger) {
    int gap = priv->gap >= 0 ? priv->gap : sigmaos_tokens ()->xs;
    gtk_popover_set_position (pop, GTK_POS_BOTTOM);
    gtk_widget_set_halign (GTK_WIDGET (pop), GTK_ALIGN_START);
    gtk_popover_set_pointing_to (pop, &(GdkRectangle) { 0, 0, MAX (1, gtk_widget_get_width (priv->trigger)),
                                                        MAX (1, gtk_widget_get_height (priv->trigger)) });
    gtk_popover_set_offset (pop, 0, gap);
    gtk_popover_popup (pop);
  }
  gtk_widget_grab_focus (GTK_WIDGET (self));
}

/**
 * sigmaos_menu_popup:
 * @self: the menu
 * @parent: (nullable): the widget the point is in (and that then owns the menu), or %NULL for
 *   the trigger
 * @x: the menu's left edge, in @parent's coordinates
 * @y: its top edge
 *
 * Opens the menu with its top-left corner at a point, kept on screen, with the focus.
 */
void
sigmaos_menu_popup (SigmaOSMenu *self, GtkWidget *parent, double x, double y)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  menu_show (self);
  GtkPopover *pop = priv->held ? NULL : menu_popover_on (self, parent ? parent : priv->trigger);
  if (pop) {
    gtk_popover_set_position (pop, GTK_POS_BOTTOM);
    gtk_widget_set_halign (GTK_WIDGET (pop), GTK_ALIGN_START);
    gtk_popover_set_pointing_to (pop, &(GdkRectangle) { (int) x, (int) y, 1, 1 });
    gtk_popover_set_offset (pop, 0, -1);
    gtk_popover_popup (pop);
  }
  gtk_widget_grab_focus (GTK_WIDGET (self));
}

/**
 * sigmaos_menu_close:
 * @self: the menu
 *
 * Closes the menu and its open submenus; ::closed when it was open.
 */
void
sigmaos_menu_close (SigmaOSMenu *self)
{
  SigmaOSMenuPrivate *priv = MENU_PRIV (self);
  menu_close_submenus (self);
  if (!priv->opened)
    return;
  priv->opened = FALSE;
  sigmaos_menu_set_current_index (self, -1);
  if (priv->popover && gtk_widget_get_visible (GTK_WIDGET (priv->popover)))
    gtk_popover_popdown (priv->popover);
  g_object_notify_by_pspec (G_OBJECT (self), mn_props[MN_PROP_OPENED]);
  g_signal_emit (self, mn_signals[MN_CLOSED], 0);
}

/* ---- MenuItem widget --------------------------------------------------------------------- */

/**
 * sigmaos_menu_item_get_menu:
 * @self: the row
 *
 * Returns: (transfer none) (nullable): the menu the row is in
 */
SigmaOSMenu *
sigmaos_menu_item_get_menu (SigmaOSMenuItem *self)
{
  GtkWidget *m = gtk_widget_get_ancestor (GTK_WIDGET (self), SIGMAOS_TYPE_MENU);
  return m ? SIGMAOS_MENU (m) : NULL;
}

static void
item_menu_reflow (SigmaOSMenuItem *self)
{
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  if (m)
    menu_reflow (m);
  else
    gtk_widget_queue_resize (GTK_WIDGET (self));
}

static gboolean
item_reserve_icon (SigmaOSMenuItem *self)
{
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  return m ? sigmaos_menu_get_has_icons (m) : (self->icon && *self->icon);
}

static gboolean
item_reserve_mark (SigmaOSMenuItem *self)
{
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  return m ? sigmaos_menu_get_has_marks (m) : (self->checkable || sigmaos_menu_item_get_has_submenu (self));
}

static void
item_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  if (o == GTK_ORIENTATION_VERTICAL) {
    *min = *nat = t->popup_row_height;
    return;
  }
  int width = t->control_padding_x * 2 + sigmaos_nav_text_width (w, self->text, t->body, FALSE);
  if (item_reserve_icon (self))
    width += t->icon + t->control_gap;
  if (self->shortcut && *self->shortcut)
    width += t->huge + sigmaos_nav_text_width (w, self->shortcut, t->body_small, FALSE);
  if (item_reserve_mark (self))
    width += t->control_gap + t->icon;
  *min = *nat = width;
}

static void
item_allocate (GtkWidget *w, int width, int height, int baseline)
{
  /* A submenu's popover hangs off the row. */
  for (GtkWidget *c = gtk_widget_get_first_child (w); c; c = gtk_widget_get_next_sibling (c))
    if (GTK_IS_POPOVER (c))
      gtk_popover_present (GTK_POPOVER (c));
}

static void
item_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  float W = gtk_widget_get_width (w), H = gtk_widget_get_height (w);
  gboolean rtl = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL;
  gboolean enabled = gtk_widget_is_sensitive (w);
  gboolean hot = sigmaos_menu_item_get_hot (self);
#define MX(x, width) (rtl ? W - (x) - (width) : (x))

  if (enabled && sigmaos_widget_pressed (w))
    sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (0, 0, W, H), MIN (4, p->radius), &p->pressed);
  else if (hot)
    sigmaos_draw_fill (s, &GRAPHENE_RECT_INIT (0, 0, W, H), MIN (4, p->radius), &p->menu_selected_background);

  GdkRGBA ink = !enabled ? p->text_faint : self->destructive ? p->urgent : hot ? p->menu_selected_text : p->menu.text;
  float pad = p->control_padding_x, box = p->icon, gap = p->control_gap;
  gboolean reserve_icon = item_reserve_icon (self), reserve_mark = item_reserve_mark (self);

  if (self->icon && *self->icon)
    sigmaos_nav_draw_glyph (w, s, self->icon, p->icon, MX (pad, box), 0, box, H, &ink);

  int line = sigmaos_line_height (p->body);
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->body, FALSE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  float lx = pad + (reserve_icon ? box + gap : 0);
  sigmaos_draw_layout (s, l, MX (lx, tw), sigmaos_nav_center (H, line), &ink);

  if (self->shortcut && *self->shortcut) {
    int hline = sigmaos_line_height (p->body_small);
    g_autoptr (PangoLayout) h = sigmaos_layout (w, self->shortcut, p->body_small, FALSE);
    /* Anchored right: at its fractional advance, as Qt places it. */
    float hw = (float) sigmaos_nav_text_advance (w, self->shortcut, p->body_small, FALSE);
    float hx = W - pad - (reserve_mark ? box + gap : 0) - hw;
    sigmaos_draw_layout (s, h, MX (hx, hw), sigmaos_nav_center (H, hline), enabled ? &p->text_dim : &p->text_faint);
  }

  gboolean mark = self->checkable && self->checked;
  if (mark || sigmaos_menu_item_get_has_submenu (self)) {
    const char *glyph = mark ? (self->exclusive ? "●" : "✓") : "\xef\x81\x94"; /* U+F054 */
    int px = mark ? (self->exclusive ? p->caption : p->body) : p->icon_small;
    const GdkRGBA *c = !enabled ? &p->text_faint : mark ? &p->accent : &p->text_dim;
    sigmaos_nav_draw_glyph (w, s, glyph, px, MX (W - pad - box, box), 0, box, H, c);
  }
#undef MX
}

static void
item_clicked (GtkWidget *w, guint button, double x, double y)
{
  if (button == GDK_BUTTON_PRIMARY)
    sigmaos_menu_item_activate (SIGMAOS_MENU_ITEM (w));
}

static void
item_enter (GtkEventControllerMotion *c, double x, double y, SigmaOSMenuItem *self)
{
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  if (m && gtk_widget_is_sensitive (GTK_WIDGET (self)))
    sigmaos_menu_set_current_index (m, menu_row_index (m, self));
}

static void
sigmaos_menu_item_init (SigmaOSMenuItem *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  self->text = g_strdup ("");
  self->icon = g_strdup ("");
  self->shortcut = g_strdup ("");
  sigmaos_widget_follow (w);
  sigmaos_widget_add_click (w, item_clicked);
  GtkEventController *motion = gtk_event_controller_motion_new ();
  g_signal_connect (motion, "enter", G_CALLBACK (item_enter), self);
  gtk_widget_add_controller (w, motion);
}

static void
item_dispose (GObject *o)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (o);
  if (self->submenu) {
    SigmaOSMenuPrivate *sp = MENU_PRIV (self->submenu);
    if (sp->popover && gtk_widget_get_parent (GTK_WIDGET (sp->popover)) == GTK_WIDGET (self)) {
      menu_drop_popover (self->submenu);
      g_object_unref (self->submenu);
    }
    g_clear_object (&self->submenu);
  }
  sigmaos_widget_dispose_children (GTK_WIDGET (o));
  G_OBJECT_CLASS (sigmaos_menu_item_parent_class)->dispose (o);
}

static void
item_finalize (GObject *o)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (o);
  g_free (self->text);
  g_free (self->icon);
  g_free (self->shortcut);
  G_OBJECT_CLASS (sigmaos_menu_item_parent_class)->finalize (o);
}

static void
item_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (o);
  switch (id) {
  case MI_PROP_TEXT: sigmaos_menu_item_set_text (self, g_value_get_string (v)); break;
  case MI_PROP_ICON: sigmaos_menu_item_set_icon (self, g_value_get_string (v)); break;
  case MI_PROP_SHORTCUT: sigmaos_menu_item_set_shortcut (self, g_value_get_string (v)); break;
  case MI_PROP_CHECKABLE: sigmaos_menu_item_set_checkable (self, g_value_get_boolean (v)); break;
  case MI_PROP_CHECKED: sigmaos_menu_item_set_checked (self, g_value_get_boolean (v)); break;
  case MI_PROP_EXCLUSIVE: sigmaos_menu_item_set_exclusive (self, g_value_get_boolean (v)); break;
  case MI_PROP_DESTRUCTIVE: sigmaos_menu_item_set_destructive (self, g_value_get_boolean (v)); break;
  case MI_PROP_CURSOR: sigmaos_menu_item_set_cursor (self, g_value_get_boolean (v)); break;
  case MI_PROP_HAS_SUBMENU: sigmaos_menu_item_set_has_submenu (self, g_value_get_boolean (v)); break;
  case MI_PROP_SUBMENU: sigmaos_menu_item_set_submenu (self, g_value_get_object (v)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static void
item_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  SigmaOSMenuItem *self = SIGMAOS_MENU_ITEM (o);
  switch (id) {
  case MI_PROP_TEXT: g_value_set_string (v, self->text); break;
  case MI_PROP_ICON: g_value_set_string (v, self->icon); break;
  case MI_PROP_SHORTCUT: g_value_set_string (v, self->shortcut); break;
  case MI_PROP_CHECKABLE: g_value_set_boolean (v, self->checkable); break;
  case MI_PROP_CHECKED: g_value_set_boolean (v, self->checked); break;
  case MI_PROP_EXCLUSIVE: g_value_set_boolean (v, self->exclusive); break;
  case MI_PROP_DESTRUCTIVE: g_value_set_boolean (v, self->destructive); break;
  case MI_PROP_CURSOR: g_value_set_boolean (v, self->cursor); break;
  case MI_PROP_HAS_SUBMENU: g_value_set_boolean (v, sigmaos_menu_item_get_has_submenu (self)); break;
  case MI_PROP_SUBMENU: g_value_set_object (v, self->submenu); break;
  case MI_PROP_HIGHLIGHTED: g_value_set_boolean (v, sigmaos_menu_item_get_highlighted (self)); break;
  case MI_PROP_HOT: g_value_set_boolean (v, sigmaos_menu_item_get_hot (self)); break;
  default: G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
  }
}

static GtkBuildableIface *item_parent_buildable;

static void
item_add_child (GtkBuildable *b, GtkBuilder *builder, GObject *child, const char *type)
{
  if (SIGMAOS_IS_MENU (child))
    sigmaos_menu_item_set_submenu (SIGMAOS_MENU_ITEM (b), SIGMAOS_MENU (child));
  else
    item_parent_buildable->add_child (b, builder, child, type);
}

static void
item_buildable_init (GtkBuildableIface *iface)
{
  item_parent_buildable = g_type_interface_peek_parent (iface);
  iface->add_child = item_add_child;
}

static void
sigmaos_menu_item_class_init (SigmaOSMenuItemClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = item_dispose;
  oc->finalize = item_finalize;
  oc->set_property = item_set_property;
  oc->get_property = item_get_property;
  wc->measure = item_measure;
  wc->size_allocate = item_allocate;
  wc->snapshot = item_snapshot;
  const GParamFlags f = G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  const GParamFlags ro = G_PARAM_READABLE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY;
  mi_props[MI_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", f);
  /**
   * SigmaOSMenuItem:icon:
   *
   * A leading glyph (Nerd Font codepoint), centered by its ink in an `icon`-wide column.
   */
  mi_props[MI_PROP_ICON] = g_param_spec_string ("icon", NULL, NULL, "", f);
  /**
   * SigmaOSMenuItem:shortcut:
   *
   * A hint at the right ("Ctrl+S"), as plain dim text.
   */
  mi_props[MI_PROP_SHORTCUT] = g_param_spec_string ("shortcut", NULL, NULL, "", f);
  mi_props[MI_PROP_CHECKABLE] = g_param_spec_boolean ("checkable", NULL, NULL, FALSE, f);
  mi_props[MI_PROP_CHECKED] = g_param_spec_boolean ("checked", NULL, NULL, FALSE, f);
  /**
   * SigmaOSMenuItem:exclusive:
   *
   * A radio mark: one of a set of exclusive choices (the exclusive rows next to each other).
   */
  mi_props[MI_PROP_EXCLUSIVE] = g_param_spec_boolean ("exclusive", NULL, NULL, FALSE, f);
  mi_props[MI_PROP_DESTRUCTIVE] = g_param_spec_boolean ("destructive", NULL, NULL, FALSE, f);
  /**
   * SigmaOSMenuItem:cursor:
   *
   * Force the cursor look, for stills and panels with their own cursor model (Qt's hasCursor).
   */
  mi_props[MI_PROP_CURSOR] = g_param_spec_boolean ("cursor", NULL, NULL, FALSE, f);
  /**
   * SigmaOSMenuItem:has-submenu:
   *
   * Draws the submenu chevron; set by #SigmaOSMenuItem:submenu.
   */
  mi_props[MI_PROP_HAS_SUBMENU] = g_param_spec_boolean ("has-submenu", NULL, NULL, FALSE, f);
  /**
   * SigmaOSMenuItem:submenu:
   *
   * The menu Right, l or a click opens beside the row. The row owns it.
   */
  mi_props[MI_PROP_SUBMENU] = g_param_spec_object ("submenu", NULL, NULL, SIGMAOS_TYPE_MENU, f);
  /**
   * SigmaOSMenuItem:highlighted:
   *
   * The menu's keyboard cursor is on the row.
   */
  mi_props[MI_PROP_HIGHLIGHTED] = g_param_spec_boolean ("highlighted", NULL, NULL, FALSE, ro);
  /**
   * SigmaOSMenuItem:hot:
   *
   * Drawn with the cursor look: sensitive, and hovered, highlighted or #SigmaOSMenuItem:cursor.
   */
  mi_props[MI_PROP_HOT] = g_param_spec_boolean ("hot", NULL, NULL, FALSE, ro);
  g_object_class_install_properties (oc, MI_N_PROPS, mi_props);
  /**
   * SigmaOSMenuItem::triggered:
   *
   * The row ran (a click, or Return/Space on the menu's cursor). Not for submenu rows.
   */
  mi_signals[MI_TRIGGERED] = g_signal_new ("triggered", G_TYPE_FROM_CLASS (klass), G_SIGNAL_RUN_LAST, 0, NULL, NULL,
                                           NULL, G_TYPE_NONE, 0);
  gtk_widget_class_set_css_name (wc, "sigmaos-menu-item");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_MENU_ITEM);
}

/**
 * sigmaos_menu_item_new:
 * @text: (nullable): the label
 *
 * Returns: (transfer floating): a menu row
 */
GtkWidget *
sigmaos_menu_item_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_MENU_ITEM, "text", text ? text : "", NULL);
}

static void
item_set_string (SigmaOSMenuItem *self, char **field, const char *v, int prop, gboolean reflow)
{
  if (!g_strcmp0 (*field, v))
    return;
  g_free (*field);
  *field = g_strdup (v ? v : "");
  if (reflow)
    item_menu_reflow (self);
  else
    gtk_widget_queue_resize (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), mi_props[prop]);
}

const char *
sigmaos_menu_item_get_text (SigmaOSMenuItem *self)
{
  return self->text;
}

void
sigmaos_menu_item_set_text (SigmaOSMenuItem *self, const char *text)
{
  item_set_string (self, &self->text, text, MI_PROP_TEXT, FALSE);
  gtk_accessible_update_property (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_PROPERTY_LABEL, self->text, -1);
}

const char *
sigmaos_menu_item_get_icon (SigmaOSMenuItem *self)
{
  return self->icon;
}

void
sigmaos_menu_item_set_icon (SigmaOSMenuItem *self, const char *glyph)
{
  item_set_string (self, &self->icon, glyph, MI_PROP_ICON, TRUE);
}

const char *
sigmaos_menu_item_get_shortcut (SigmaOSMenuItem *self)
{
  return self->shortcut;
}

void
sigmaos_menu_item_set_shortcut (SigmaOSMenuItem *self, const char *shortcut)
{
  item_set_string (self, &self->shortcut, shortcut, MI_PROP_SHORTCUT, FALSE);
  gtk_accessible_update_property (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_PROPERTY_KEY_SHORTCUTS, self->shortcut, -1);
}

static void
item_set_flag (SigmaOSMenuItem *self, gboolean *field, gboolean v, int prop, gboolean reflow)
{
  if (*field == !!v)
    return;
  *field = !!v;
  if (reflow)
    item_menu_reflow (self);
  else
    gtk_widget_queue_draw (GTK_WIDGET (self));
  g_object_notify_by_pspec (G_OBJECT (self), mi_props[prop]);
}

gboolean
sigmaos_menu_item_get_checkable (SigmaOSMenuItem *self)
{
  return self->checkable;
}

void
sigmaos_menu_item_set_checkable (SigmaOSMenuItem *self, gboolean checkable)
{
  item_set_flag (self, &self->checkable, checkable, MI_PROP_CHECKABLE, TRUE);
}

gboolean
sigmaos_menu_item_get_checked (SigmaOSMenuItem *self)
{
  return self->checked;
}

void
sigmaos_menu_item_set_checked (SigmaOSMenuItem *self, gboolean checked)
{
  item_set_flag (self, &self->checked, checked, MI_PROP_CHECKED, FALSE);
  gtk_accessible_update_state (GTK_ACCESSIBLE (self), GTK_ACCESSIBLE_STATE_CHECKED,
                               self->checkable ? (self->checked ? GTK_ACCESSIBLE_TRISTATE_TRUE : GTK_ACCESSIBLE_TRISTATE_FALSE)
                                               : GTK_ACCESSIBLE_TRISTATE_FALSE,
                               -1);
}

gboolean
sigmaos_menu_item_get_exclusive (SigmaOSMenuItem *self)
{
  return self->exclusive;
}

void
sigmaos_menu_item_set_exclusive (SigmaOSMenuItem *self, gboolean exclusive)
{
  item_set_flag (self, &self->exclusive, exclusive, MI_PROP_EXCLUSIVE, FALSE);
}

gboolean
sigmaos_menu_item_get_destructive (SigmaOSMenuItem *self)
{
  return self->destructive;
}

void
sigmaos_menu_item_set_destructive (SigmaOSMenuItem *self, gboolean destructive)
{
  item_set_flag (self, &self->destructive, destructive, MI_PROP_DESTRUCTIVE, FALSE);
}

gboolean
sigmaos_menu_item_get_cursor (SigmaOSMenuItem *self)
{
  return self->cursor;
}

void
sigmaos_menu_item_set_cursor (SigmaOSMenuItem *self, gboolean cursor)
{
  item_set_flag (self, &self->cursor, cursor, MI_PROP_CURSOR, FALSE);
}

gboolean
sigmaos_menu_item_get_has_submenu (SigmaOSMenuItem *self)
{
  return self->has_submenu || self->submenu;
}

void
sigmaos_menu_item_set_has_submenu (SigmaOSMenuItem *self, gboolean has_submenu)
{
  item_set_flag (self, &self->has_submenu, has_submenu, MI_PROP_HAS_SUBMENU, TRUE);
}

/**
 * sigmaos_menu_item_get_submenu:
 * @self: the row
 *
 * Returns: (transfer none) (nullable): the menu it opens
 */
SigmaOSMenu *
sigmaos_menu_item_get_submenu (SigmaOSMenuItem *self)
{
  return self->submenu;
}

/**
 * sigmaos_menu_item_set_submenu:
 * @self: the row
 * @submenu: (nullable) (transfer floating): the menu it opens beside itself
 */
void
sigmaos_menu_item_set_submenu (SigmaOSMenuItem *self, SigmaOSMenu *submenu)
{
  if (self->submenu == submenu)
    return;
  if (self->submenu) {
    SigmaOSMenuPrivate *sp = MENU_PRIV (self->submenu);
    sigmaos_menu_close (self->submenu);
    if (sp->popover && gtk_widget_get_parent (GTK_WIDGET (sp->popover)) == GTK_WIDGET (self)) {
      menu_drop_popover (self->submenu);
      g_object_unref (self->submenu);
    }
    sp->parent_menu = NULL;
    g_clear_object (&self->submenu);
  }
  if (submenu)
    self->submenu = g_object_ref_sink (submenu);
  item_menu_reflow (self);
  g_object_notify_by_pspec (G_OBJECT (self), mi_props[MI_PROP_SUBMENU]);
}

gboolean
sigmaos_menu_item_get_highlighted (SigmaOSMenuItem *self)
{
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  return m && sigmaos_menu_get_current_item (m) == self;
}

gboolean
sigmaos_menu_item_get_hot (SigmaOSMenuItem *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  return gtk_widget_is_sensitive (w)
         && (sigmaos_widget_hovered (w) || self->cursor || sigmaos_menu_item_get_highlighted (self));
}

/* Check one row of a set: the run of exclusive rows around it. */
static void
item_choose_exclusive (SigmaOSMenuItem *self)
{
  GtkWidget *w = GTK_WIDGET (self);
  GtkWidget *first = w;
  for (GtkWidget *c = gtk_widget_get_prev_sibling (w); c && SIGMAOS_IS_MENU_ITEM (c) && SIGMAOS_MENU_ITEM (c)->exclusive;
       c = gtk_widget_get_prev_sibling (c))
    first = c;
  for (GtkWidget *c = first; c && SIGMAOS_IS_MENU_ITEM (c) && SIGMAOS_MENU_ITEM (c)->exclusive; c = gtk_widget_get_next_sibling (c))
    if (SIGMAOS_MENU_ITEM (c)->checkable)
      sigmaos_menu_item_set_checked (SIGMAOS_MENU_ITEM (c), c == w);
}

/**
 * sigmaos_menu_item_activate:
 * @self: the row
 *
 * Runs the row: opens its submenu, or (flipping a checkable row first) emits ::triggered and the
 * menu's ::triggered, and lets the menu close. Nothing when insensitive.
 */
void
sigmaos_menu_item_activate (SigmaOSMenuItem *self)
{
  if (!gtk_widget_is_sensitive (GTK_WIDGET (self)))
    return;
  SigmaOSMenu *m = sigmaos_menu_item_get_menu (self);
  if (sigmaos_menu_item_get_has_submenu (self)) {
    if (m)
      menu_open_submenu (m, self);
    return;
  }
  if (self->checkable) {
    if (self->exclusive)
      item_choose_exclusive (self);
    else
      sigmaos_menu_item_set_checked (self, !self->checked);
  }
  g_object_ref (self);
  g_signal_emit (self, mi_signals[MI_TRIGGERED], 0);
  if (m)
    menu_item_triggered (m, self);
  g_object_unref (self);
}

/* ========================================================================= MenuSeparator === */

/**
 * SigmaOSMenuSeparator:
 *
 * A rule between groups of menu rows: 1 px in `track`, `sm` above and below.
 */
struct _SigmaOSMenuSeparator {
  GtkWidget parent_instance;
};

G_DEFINE_FINAL_TYPE (SigmaOSMenuSeparator, sigmaos_menu_separator, GTK_TYPE_WIDGET)

static void
msep_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  *min = *nat = o == GTK_ORIENTATION_HORIZONTAL ? 0 : sigmaos_tokens ()->sm * 2 + 1;
}

static void
msep_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  const SigmaOSTokens *p = sigmaos_paint ();
  gtk_snapshot_append_color (s, &p->track, &GRAPHENE_RECT_INIT (0, p->sm, gtk_widget_get_width (w), 1));
}

static void
sigmaos_menu_separator_init (SigmaOSMenuSeparator *self)
{
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
sigmaos_menu_separator_class_init (SigmaOSMenuSeparatorClass *klass)
{
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  wc->measure = msep_measure;
  wc->snapshot = msep_snapshot;
  gtk_widget_class_set_css_name (wc, "sigmaos-menu-separator");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_SEPARATOR);
}

/**
 * sigmaos_menu_separator_new:
 *
 * Returns: (transfer floating): a menu rule
 */
GtkWidget *
sigmaos_menu_separator_new (void)
{
  return g_object_new (SIGMAOS_TYPE_MENU_SEPARATOR, NULL);
}

/* =========================================================================== MenuSection === */

/**
 * SigmaOSMenuSection:
 *
 * A label heading a group of menu rows: the section header style (`caption`, bold, `textDim`,
 * its 15% top pad), inset `controlPaddingX` like the rows' labels, `sm` above and `xxs` below.
 */
struct _SigmaOSMenuSection {
  GtkWidget parent_instance;
  char *text;
};

enum { MS_PROP_0, MS_PROP_TEXT, MS_N_PROPS };
static GParamSpec *ms_props[MS_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSMenuSection, sigmaos_menu_section, GTK_TYPE_WIDGET)

static int
msec_pad (void)
{
  return (int) ceil (sigmaos_tokens ()->caption * 0.15);
}

static void
msec_measure (GtkWidget *w, GtkOrientation o, int for_size, int *min, int *nat, int *mb, int *nb)
{
  SigmaOSMenuSection *self = SIGMAOS_MENU_SECTION (w);
  const SigmaOSTokens *t = sigmaos_tokens ();
  if (o == GTK_ORIENTATION_HORIZONTAL)
    *min = *nat = sigmaos_nav_text_width (w, self->text, t->caption, TRUE) + t->control_padding_x * 2;
  else
    *min = *nat = t->sm + sigmaos_line_height (t->caption) + msec_pad () + t->xxs;
}

static void
msec_snapshot (GtkWidget *w, GtkSnapshot *s)
{
  SigmaOSMenuSection *self = SIGMAOS_MENU_SECTION (w);
  const SigmaOSTokens *p = sigmaos_paint ();
  g_autoptr (PangoLayout) l = sigmaos_layout (w, self->text, p->caption, TRUE);
  int tw;
  sigmaos_layout_size (l, &tw, NULL);
  float x = gtk_widget_get_direction (w) == GTK_TEXT_DIR_RTL ? gtk_widget_get_width (w) - p->control_padding_x - tw
                                                              : p->control_padding_x;
  sigmaos_draw_layout (s, l, x, p->sm + msec_pad (), &p->text_dim);
}

static void
sigmaos_menu_section_init (SigmaOSMenuSection *self)
{
  self->text = g_strdup ("");
  sigmaos_widget_follow (GTK_WIDGET (self));
}

static void
msec_finalize (GObject *o)
{
  g_free (SIGMAOS_MENU_SECTION (o)->text);
  G_OBJECT_CLASS (sigmaos_menu_section_parent_class)->finalize (o);
}

static void
msec_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == MS_PROP_TEXT)
    sigmaos_menu_section_set_text (SIGMAOS_MENU_SECTION (o), g_value_get_string (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
msec_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == MS_PROP_TEXT)
    g_value_set_string (v, SIGMAOS_MENU_SECTION (o)->text);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_menu_section_class_init (SigmaOSMenuSectionClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->finalize = msec_finalize;
  oc->set_property = msec_set_property;
  oc->get_property = msec_get_property;
  wc->measure = msec_measure;
  wc->snapshot = msec_snapshot;
  ms_props[MS_PROP_TEXT] = g_param_spec_string ("text", NULL, NULL, "", G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, MS_N_PROPS, ms_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-menu-section");
  gtk_widget_class_set_accessible_role (wc, GTK_ACCESSIBLE_ROLE_HEADING);
}

/**
 * sigmaos_menu_section_new:
 * @text: (nullable): the label
 *
 * Returns: (transfer floating): a menu section label
 */
GtkWidget *
sigmaos_menu_section_new (const char *text)
{
  return g_object_new (SIGMAOS_TYPE_MENU_SECTION, "text", text ? text : "", NULL);
}

SIGMAOS_STRING_ACCESSORS (SigmaOSMenuSection, menu_section, text, ms_props, MS_PROP_TEXT, TRUE)

/* =========================================================================== ContextMenu === */

/**
 * SigmaOSContextMenu:
 *
 * An #SigmaOSMenu that opens at a point (the pointer) instead of under a trigger: give it a
 * #SigmaOSContextMenu:target and a secondary press there opens it at the pointer (the Menu key
 * or Shift+F10 while the target has the focus opens it at the target's bottom-left).
 * sigmaos_menu_popup() opens it anywhere.
 */
struct _SigmaOSContextMenu {
  SigmaOSMenu parent_instance;
  GtkWidget *target; /* weak */
  GtkEventController *click, *keys;
};

enum { CM_PROP_0, CM_PROP_TARGET, CM_N_PROPS };
static GParamSpec *cm_props[CM_N_PROPS];

G_DEFINE_FINAL_TYPE (SigmaOSContextMenu, sigmaos_context_menu, SIGMAOS_TYPE_MENU)

static void
context_pressed (GtkGestureClick *g, int n, double x, double y, SigmaOSContextMenu *self)
{
  if (!self->target)
    return;
  gtk_gesture_set_state (GTK_GESTURE (g), GTK_EVENT_SEQUENCE_CLAIMED);
  sigmaos_menu_popup (SIGMAOS_MENU (self), self->target, x, y);
}

static gboolean
context_key (GtkEventControllerKey *c, guint keyval, guint keycode, GdkModifierType state, SigmaOSContextMenu *self)
{
  if (!self->target)
    return FALSE;
  if (keyval == GDK_KEY_Menu || (keyval == GDK_KEY_F10 && (state & GDK_SHIFT_MASK))) {
    sigmaos_menu_popup (SIGMAOS_MENU (self), self->target, 0, gtk_widget_get_height (self->target));
    return TRUE;
  }
  return FALSE;
}

static void
context_unhook (SigmaOSContextMenu *self)
{
  if (!self->target)
    return;
  gtk_widget_remove_controller (self->target, self->click);
  gtk_widget_remove_controller (self->target, self->keys);
  self->click = self->keys = NULL;
  g_object_remove_weak_pointer (G_OBJECT (self->target), (gpointer *) &self->target);
  self->target = NULL;
}

static void
sigmaos_context_menu_init (SigmaOSContextMenu *self)
{
}

static void
context_dispose (GObject *o)
{
  context_unhook (SIGMAOS_CONTEXT_MENU (o));
  G_OBJECT_CLASS (sigmaos_context_menu_parent_class)->dispose (o);
}

static void
context_set_property (GObject *o, guint id, const GValue *v, GParamSpec *pspec)
{
  if (id == CM_PROP_TARGET)
    sigmaos_context_menu_set_target (SIGMAOS_CONTEXT_MENU (o), g_value_get_object (v));
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
context_get_property (GObject *o, guint id, GValue *v, GParamSpec *pspec)
{
  if (id == CM_PROP_TARGET)
    g_value_set_object (v, SIGMAOS_CONTEXT_MENU (o)->target);
  else
    G_OBJECT_WARN_INVALID_PROPERTY_ID (o, id, pspec);
}

static void
sigmaos_context_menu_class_init (SigmaOSContextMenuClass *klass)
{
  GObjectClass *oc = G_OBJECT_CLASS (klass);
  GtkWidgetClass *wc = GTK_WIDGET_CLASS (klass);
  oc->dispose = context_dispose;
  oc->set_property = context_set_property;
  oc->get_property = context_get_property;
  /**
   * SigmaOSContextMenu:target:
   *
   * Where secondary presses open the menu at the pointer. It owns the menu from then on.
   */
  cm_props[CM_PROP_TARGET] = g_param_spec_object ("target", NULL, NULL, GTK_TYPE_WIDGET,
                                                  G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);
  g_object_class_install_properties (oc, CM_N_PROPS, cm_props);
  gtk_widget_class_set_css_name (wc, "sigmaos-context-menu");
}

/**
 * sigmaos_context_menu_new:
 *
 * Returns: (transfer floating): an empty context menu
 */
GtkWidget *
sigmaos_context_menu_new (void)
{
  return g_object_new (SIGMAOS_TYPE_CONTEXT_MENU, NULL);
}

/**
 * sigmaos_context_menu_get_target:
 * @self: the menu
 *
 * Returns: (transfer none) (nullable): where secondary presses open it
 */
GtkWidget *
sigmaos_context_menu_get_target (SigmaOSContextMenu *self)
{
  return self->target;
}

/**
 * sigmaos_context_menu_set_target:
 * @self: the menu
 * @target: (nullable): where secondary presses open it at the pointer
 */
void
sigmaos_context_menu_set_target (SigmaOSContextMenu *self, GtkWidget *target)
{
  if (self->target == target)
    return;
  context_unhook (self);
  if (target) {
    self->target = target;
    g_object_add_weak_pointer (G_OBJECT (target), (gpointer *) &self->target);
    GtkGesture *g = gtk_gesture_click_new ();
    gtk_gesture_single_set_button (GTK_GESTURE_SINGLE (g), GDK_BUTTON_SECONDARY);
    g_signal_connect (g, "pressed", G_CALLBACK (context_pressed), self);
    self->click = GTK_EVENT_CONTROLLER (g);
    gtk_widget_add_controller (target, self->click);
    self->keys = gtk_event_controller_key_new ();
    g_signal_connect (self->keys, "key-pressed", G_CALLBACK (context_key), self);
    gtk_widget_add_controller (target, self->keys);
    if (!sigmaos_menu_get_held (SIGMAOS_MENU (self)))
      menu_popover_on (SIGMAOS_MENU (self), target);
  }
  g_object_notify_by_pspec (G_OBJECT (self), cm_props[CM_PROP_TARGET]);
}
