# SigmaOS UI as installed QML modules, so `import SigmaOS.Theme` and `import SigmaOS.Ui` work in
# any QML app (the qml tool, PySide, Quickshell, a C++ app linking nothing extra):
#
#   qmake6 qt/module/module.pro && make && make install INSTALL_ROOT=/tmp/stage
#
# installs into $$[QT_INSTALL_QML]/SigmaOS (pass QML_DIR=... to qmake6 to install elsewhere):
#
#   SigmaOS/Theme/         qmldir, the theme singletons and their .js
#   SigmaOS/Theme/Native/  qmldir + libsigmaosuiplugin.so (ThemeSource, IconLookup)
#   SigmaOS/Ui/            qmldir, the components
#
# The plugin is the same C++ as the vendored route (../sigmaos-ui.pri), registered through the
# same SigmaOSUi::registerTypes().

TEMPLATE = lib
TARGET = sigmaosuiplugin
CONFIG += plugin qt
QT += qml

include($$PWD/../src/native.pri)
SOURCES += $$PWD/../src/sigmaosuiplugin.cpp

isEmpty(QML_DIR): QML_DIR = $$[QT_INSTALL_QML]
SIGMAOS = $$QML_DIR/SigmaOS
SRC = $$PWD/../qml/SigmaOS

target.path = $$SIGMAOS/Theme/Native
native.files = $$PWD/qmldir
native.path = $$SIGMAOS/Theme/Native
theme.files = $$SRC/Theme/qmldir $$files($$SRC/Theme/*.qml) $$files($$SRC/Theme/*.js)
theme.path = $$SIGMAOS/Theme
ui.files = $$SRC/Ui/qmldir $$files($$SRC/Ui/*.qml)
ui.path = $$SIGMAOS/Ui
INSTALLS += target native theme ui
