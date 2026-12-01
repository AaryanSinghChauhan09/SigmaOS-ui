# Using SigmaOS UI in an app

SigmaOS UI is meant to be used from your own app, not copied into it. Pick your toolkit:

| You're building with | Read | Ways in |
|---|---|---|
| Qt Quick: C++, the `qml` tool, PySide6, Quickshell, Kirigami | [using-qt.md](using-qt.md) | the installed QML modules (Arch package or `make install`), or vendoring `qt/sigmaos-ui.pri` |
| GTK 4 / libadwaita: C, Python, GJS, Vala, Rust | [using-gtk.md](using-gtk.md) | `libsigmaos-gtk-1` (`pkg-config sigmaos-gtk-1`, GI namespace `SigmaOS`), one `sigmaos_gtk_init()` / `SigmaOS.init()`; Rust through `gtk/rust/sigmaos-gtk` |
| Qt Widgets, KDE Frameworks, Kirigami | [using-kde.md](using-kde.md) | `SigmaOSWidgets` (CMake `find_package` or `pkg-config sigmaos-widgets`), one `SigmaOS::Widgets::apply(app)` |
| Rune | [using-rust.md](using-rust.md) | `sigmaos-rune` as a Cargo path or git dependency, one `sigmaos_rune::run(spec)` |
| GPUI, with or without gpui-component | [using-gpui.md](using-gpui.md) | `sigmaos-gpui` as a Cargo path dependency, one `sigmaos_gpui::init(cx)` |
| Electron, or a web UI in any Chromium shell | [using-web.md](using-web.md) | `@sigmaos/ui` (by path; not on npm), `followSigmaOS()` in main plus the preload; `<sigmaos-*>` elements for React, Vue, Svelte or plain HTML |
| Tauri v2 (WebKitGTK on Linux) | [using-tauri.md](using-tauri.md) | `tauri-plugin-sigmaos` as a Cargo path or git dependency, one `.plugin(tauri_plugin_sigmaos::init())`; `import "@sigmaos/ui"` in the page |
| Ratatui, or any terminal UI | [using-ratatui.md](using-ratatui.md), [using-terminal.md](using-terminal.md) | `sigmaos-ratatui` as a Cargo path dependency, one `sigmaos_ratatui::run(app)`; the cell-grid contract every terminal binding follows |
| Bubble Tea + Lip Gloss (Go) | [using-bubbletea.md](using-bubbletea.md) | `sigmaos-ui/tui/bubbletea` through a `go.mod` `replace`, one `sigmaos.Run(theme, model)`; `sigmaos.ThemeChangedMsg` in your `Update` |
| Textual (Python, terminal) | [using-textual.md](using-textual.md), [using-terminal.md](using-terminal.md) | `sigmaos-textual` as a uv path or git dependency, `SigmaOSApp` instead of `App` (or one `follow(app)`); the kit as Textual widgets, stock widgets restyled |
| Any other Rust UI (iced, egui) | [using-rust.md](using-rust.md#any-other-rust-framework-sigmaos-theme) | `sigmaos-theme`: tokens, live watch, icons, strings |
| C, C++, anything with a C FFI | [using-c.md](using-c.md) | `libsigmaos-theme` (`pkg-config sigmaos-theme`): tokens, a main-loop watch, icons, strings |
| Node, scripts, anything that spawns a process | [using-c.md](using-c.md#the-cli-stream) | `sigmaos-theme --watch --state`: one JSON line per change |

Each route has a working example under [`examples/`](../examples), which `bin/test` builds and renders on every run:

- [`examples/qt-installed`](../examples/qt-installed): one QML file run with the `qml` tool against the installed modules.
- [`examples/qt-vendored`](../examples/qt-vendored): a qmake app that includes `qt/sigmaos-ui.pri`.
- [`examples/rune`](../examples/rune): a Rune app outside this workspace with a path dependency on `sigmaos-rune`.
- [`examples/gtk-c`](../examples/gtk-c), [`gtk-python`](../examples/gtk-python), [`gtk-gjs`](../examples/gtk-gjs), [`gtk-vala`](../examples/gtk-vala), [`gtk-rust`](../examples/gtk-rust): the same GTK panel from each language (Python, GJS and Vala need `gobject-introspection` and `vala` installed; they skip otherwise).
- [`examples/kde-widgets`](../examples/kde-widgets), [`kde-kirigami`](../examples/kde-kirigami): a Qt Widgets app through CMake, and a Kirigami app following the theme.
- [`examples/gpui`](../examples/gpui): a GPUI app with a path dependency on `sigmaos-gpui`.
- [`examples/ratatui`](../examples/ratatui): a Ratatui app with a path dependency on `sigmaos-ratatui`, snapshotted as ANSI text.
- [`examples/bubbletea`](../examples/bubbletea): a Bubble Tea app with a `replace` on `sigmaos-ui/tui/bubbletea`, snapshotted as ANSI text.
- [`examples/textual`](../examples/textual): a Textual app with a uv path dependency on `sigmaos-textual`, in an environment of its own, snapshotted as ANSI text.
- [`examples/web-electron`](../examples/web-electron), [`web-plain`](../examples/web-plain): an Electron app and a plain HTML page on `@sigmaos/ui`.
- [`examples/tauri`](../examples/tauri): a Tauri v2 app on `tauri-plugin-sigmaos` and `@sigmaos/ui`.

What the kit contains, and the numbers behind it:

- [`spec/components.md`](../spec/components.md) and [`spec/components/`](../spec/components): every component, its name in each binding, its states and metrics.
- [`spec/terminal.md`](../spec/terminal.md): the same tokens and components on a terminal's cell grid (colors at 24-bit, 256 and 16, metrics in cells, every section's size, the snapshot format).
- [`spec/tokens.md`](../spec/tokens.md): the token contract (colors, states, borders, rounding, spacing, type, motion) and the `SIGMAOS_UI_*` overrides.
- [`spec/following.md`](../spec/following.md): how every binding follows the theme while an app runs: the changed hook, the revision, the 280 ms color fade on a theme switch.
- [`AGENTS.md`](../AGENTS.md#a-new-framework): what a new binding (iced, egui, wxWidgets, Flutter…) needs, and its registry entry.
- [`spec/gallery.md`](../spec/gallery.md): what each gallery section shows. The galleries (`bin/build`, then each binding's `gallery.window` in `tools/bindings.d/`, e.g. `build/qt/sigmaos-qt-gallery`) are the quickest way to browse the components in your own theme.
- [`AGENTS.md`](../AGENTS.md): the rules that make an app read as SigmaOS (sharp corners from Hyprland, foreground glass, one font, flat, keyboard-first, live theme).
