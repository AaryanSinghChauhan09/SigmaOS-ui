/* sigmaos-init.c: the one call. */
#include "sigmaos-private.h"

#include <adwaita.h>

/**
 * sigmaos_gtk_init:
 *
 * Adopt SigmaOS's look and follow the theme live, in one call. After gtk_init() (it calls it
 * when GTK isn't initialized yet), before the first window shows:
 *
 * - initializes libadwaita and sets its color scheme from the theme's mode;
 * - installs CSS on the default display that restyles stock GTK and libadwaita widgets the
 *   SigmaOS way (foreground glass, Hyprland's rounding, the fontconfig monospace font at the
 *   token sizes, flat, focus like hover, accent only for what's chosen), libadwaita's color
 *   variables (accent included) among them;
 * - follows the desktop through libsigmaos-theme's watch on the main loop, fading colors over
 *   `motion.theme` on a theme switch;
 * - registers the kit's widget types, so GtkBuilder files can name them;
 * - with `SIGMAOS_GTK_SNAP=out.png` in the environment, renders the app's first window to that
 *   PNG (at `SIGMAOS_GTK_SNAP_SCALE`, default 2) and exits: stills of any app, no app code.
 *
 * Calling it again does nothing more.
 *
 * Returns: (transfer none): the theme, [func@SigmaOS.Theme.get_default]
 */
SigmaOSTheme *
sigmaos_gtk_init (void)
{
  static gboolean done;
  if (!gtk_is_initialized ())
    gtk_init ();
  SigmaOSTheme *theme = sigmaos_theme_get_default ();
  if (done)
    return theme;
  done = TRUE;
  adw_init ();
  GdkDisplay *display = gdk_display_get_default ();
  if (display)
    sigmaos_css_install (display);
  else
    g_warning ("sigmaos-gtk: no display; the stock widgets keep their look");
  sigmaos_ensure_types ();
  sigmaos_snap_watch ();
  return theme;
}

/**
 * sigmaos_get_version:
 *
 * Returns: (transfer none): the library's version
 */
const char *
sigmaos_get_version (void)
{
  return SIGMAOS_GTK_VERSION;
}

/**
 * sigmaos_init:
 *
 * [func@SigmaOS.gtk_init] under the name bindings call it by: `SigmaOS.init()` in Python and
 * GJS, `SigmaOS.init ()` in Vala.
 *
 * Returns: (transfer none): the theme
 */
SigmaOSTheme *
sigmaos_init (void)
{
  return sigmaos_gtk_init ();
}
