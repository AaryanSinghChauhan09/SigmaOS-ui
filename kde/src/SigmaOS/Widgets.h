#pragma once

// SigmaOS UI for Qt Widgets and KDE Frameworks apps. One call after the application exists:
//
//   QApplication app(argc, argv);
//   SigmaOS::Widgets::apply(app);        // or SigmaOS::init(app)
//
// sets the palette, a QProxyStyle that draws stock widgets the SigmaOS way and the font, keeps
// all three following the live theme (fading colors on a switch), and, with KF6, keeps KDE's
// color scheme (KColorScheme, Kirigami's org.kde.desktop theme) in step. The kit's widgets
// (SigmaOS::Button, SigmaOS::Toggle, ...) are in the headers this one includes.

#include <QApplication>

#include "SigmaOS/Export.h"
#include "SigmaOS/Theme.h"
#include "SigmaOS/Paint.h"
#include "SigmaOS/Control.h"
#include "SigmaOS/Layout.h"
#include "SigmaOS/Style.h"
#include "SigmaOS/Button.h"
#include "SigmaOS/Toggle.h"
#include "SigmaOS/Inputs.h"
#include "SigmaOS/Slider.h"
#include "SigmaOS/Surfaces.h"
#include "SigmaOS/Lists.h"
#include "SigmaOS/Feedback.h"
#include "SigmaOS/Navigation.h"
#include "SigmaOS/Forms.h"
#include "SigmaOS/Data.h"
#include "SigmaOS/Editing.h"
#include "SigmaOS/Composed.h"

namespace SigmaOS {

namespace Widgets {

struct Options {
  // The application palette from the tokens.
  bool palette = true;
  // SigmaOS::Style over Fusion for every stock widget.
  bool style = true;
  // The application font: fontconfig's monospace at the body size.
  bool font = true;
  // With KF6: a generated KDE color scheme applied the way KColorSchemeManager applies one, so
  // KColorScheme users and Kirigami (org.kde.desktop) follow too.
  bool kdeColorScheme = true;
  // Pick the org.kde.desktop Qt Quick Controls style for Kirigami/QML views when it is installed
  // and the app hasn't chosen one (QT_QUICK_CONTROLS_STYLE unset); it draws with this QStyle.
  bool quickControlsStyle = true;
};

// The one call. Safe to call again (it re-applies). Returns the theme it follows.
SIGMAOS_EXPORT Theme *apply(QApplication &app, const Options &options = Options());
SIGMAOS_EXPORT Theme *apply(QApplication *app, const Options &options = Options());

// The QPalette the tokens give (what apply() sets), for a widget tree of its own.
SIGMAOS_EXPORT QPalette palette(const Tokens &tokens);

// The KDE color scheme file the tokens give (an INI in KColorScheme's format).
SIGMAOS_EXPORT QByteArray kdeColorScheme(const Tokens &tokens);
// Where apply() writes it ($XDG_RUNTIME_DIR/sigmaos-ui/SigmaOS-<pid>.colors); empty without KF6.
SIGMAOS_EXPORT QString kdeColorSchemePath();

}  // namespace Widgets

// The same one call.
inline Theme *init(QApplication &app, const Widgets::Options &options = Widgets::Options()) { return Widgets::apply(app, options); }

}  // namespace SigmaOS
