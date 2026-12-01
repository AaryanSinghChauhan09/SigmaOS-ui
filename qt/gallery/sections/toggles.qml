import QtQuick
import QtQuick.Layouts
import SigmaOS.Theme
import SigmaOS.Theme as Commons
import SigmaOS.Ui
import ".."

Section {
  name: "toggles"
  title: "Toggles"

  RowLayout {
    spacing: Style.spacing.xxl
    ToggleSwitch { checked: false }
    ToggleSwitch { checked: true }
    ToggleSwitch { checked: false; hasCursor: true }
    ToggleSwitch { checked: true; hasCursor: true }
  }

  Toggle {
    Layout.preferredWidth: 360
    label: "Wi-Fi"
    description: "Connected to Basecamp"
    checked: true
  }
  Toggle {
    Layout.preferredWidth: 360
    label: "Bluetooth"
    description: "Off"
    checked: false
    hasCursor: true
  }
}
