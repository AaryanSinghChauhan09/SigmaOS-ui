# SigmaOS UI for Qt Quick. In an app's .pro:
#
#   include(path/to/sigmaos-ui/qt/sigmaos-ui.pri)
#
# and before loading QML:
#
#   #include "sigmaosui.h"
#   SigmaOSUi::registerTypes();
#
# Then `import SigmaOS.Theme` (Color, Style, Border, Util, I18n, Tokens) and `import SigmaOS.Ui`
# (Button, Toggle, TextField, Dropdown, Card, ...) work from any QML file.

QT += quick quickcontrols2 network
CONFIG += c++17

include($$PWD/src/native.pri)

sigmaos_ui_qml.files = \
  $$files($$PWD/qml/SigmaOS/Theme/*.qml) $$files($$PWD/qml/SigmaOS/Theme/*.js) $$PWD/qml/SigmaOS/Theme/qmldir \
  $$files($$PWD/qml/SigmaOS/Ui/*.qml) $$PWD/qml/SigmaOS/Ui/qmldir
sigmaos_ui_qml.prefix = /qt/qml
sigmaos_ui_qml.base = $$PWD/qml
# SigmaOS.Theme.Native's qmldir without the plugin line: registerTypes() provides the types, and
# an installed copy of the kit (qt/module) is never loaded behind this one.
sigmaos_ui_native.files = $$PWD/src/Native/qmldir
sigmaos_ui_native.prefix = /qt/qml/SigmaOS/Theme
sigmaos_ui_native.base = $$PWD/src
RESOURCES += sigmaos_ui_qml sigmaos_ui_native
