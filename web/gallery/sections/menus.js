// qt/gallery/sections/menus.qml: a menu and a context menu held open, a tooltip with its
// shortcut, keycaps and a combo, and a shortcut sheet.
const keys = ["Super", "Ctrl", "Alt", "Shift", "Tab", "Esc", "Enter", "Backspace", "Up", "Space", "K"];
const groups = [
  { title: "File", keys: [["Ctrl+N", "New file"], ["Ctrl+O", "Open"], ["Ctrl+S", "Save"]] },
  { title: "View", keys: [["Ctrl+B", "Sidebar"], ["Ctrl+Shift+P", "Commands"], ["F11", "Full screen"]] },
];

export default {
  title: "Menus",
  html: `
<div class="row top" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-menu held>
    <sigmaos-menu-section text="File"></sigmaos-menu-section>
    <sigmaos-menu-item text="New" icon="\u{F15B}" shortcut="Ctrl+N"></sigmaos-menu-item>
    <sigmaos-menu-item text="Open…" icon="\u{F07B}" shortcut="Ctrl+O" cursor></sigmaos-menu-item>
    <sigmaos-menu-item text="Save" icon="\u{F0C7}" shortcut="Ctrl+S"></sigmaos-menu-item>
    <sigmaos-menu-item text="Duplicate" icon="\u{F0C5}" disabled></sigmaos-menu-item>
    <sigmaos-menu-separator></sigmaos-menu-separator>
    <sigmaos-menu-section text="View"></sigmaos-menu-section>
    <sigmaos-menu-item text="Sidebar" checkable checked></sigmaos-menu-item>
    <sigmaos-menu-item text="Word wrap" checkable></sigmaos-menu-item>
    <sigmaos-menu-separator></sigmaos-menu-separator>
    <sigmaos-menu-item text="Export" icon="\u{F064}" has-submenu></sigmaos-menu-item>
  </sigmaos-menu>
  <sigmaos-context-menu held>
    <sigmaos-menu-item text="Cut" shortcut="Ctrl+X"></sigmaos-menu-item>
    <sigmaos-menu-item text="Copy" shortcut="Ctrl+C"></sigmaos-menu-item>
    <sigmaos-menu-item text="Paste" shortcut="Ctrl+V"></sigmaos-menu-item>
    <sigmaos-menu-separator></sigmaos-menu-separator>
    <sigmaos-menu-item text="By name" checkable exclusive checked></sigmaos-menu-item>
    <sigmaos-menu-item text="By date" checkable exclusive></sigmaos-menu-item>
    <sigmaos-menu-separator></sigmaos-menu-separator>
    <sigmaos-menu-item text="Delete" shortcut="Del" destructive></sigmaos-menu-item>
  </sigmaos-context-menu>
  <sigmaos-tooltip held text="Save" shortcut="Ctrl+S"></sigmaos-tooltip>
</div>
<div class="row" style="gap: var(--sigmaos-space-lg)">
  ${keys.map((k) => `<sigmaos-keycap key="${k}"></sigmaos-keycap>`).join("\n  ")}
  <sigmaos-key-combo keys="Ctrl+Shift+P"></sigmaos-key-combo>
</div>
<sigmaos-shortcut-sheet groups='${JSON.stringify(groups)}'></sigmaos-shortcut-sheet>`,
};
