import QtQuick
import QtQuick.Layouts
import SigmaOS.Theme
import SigmaOS.Theme as Commons
import SigmaOS.Ui
import ".."

Section {
  name: "color"
  title: "Color"

  // A fixed color, not the theme's accent, so the picker's content is the same in every theme.
  ColorPicker {
    Layout.preferredWidth: 300
    Layout.preferredHeight: 260
    Component.onCompleted: setColor("#7aa2f7")
  }
}
