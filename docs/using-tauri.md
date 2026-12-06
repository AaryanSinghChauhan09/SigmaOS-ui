# Using SigmaOS UI from Tauri

> Paths such as `examples/...` are relative to a checkout.

A [Tauri v2](https://v2.tauri.app) app gets SigmaOS's look and live theme following with one call in Rust and one import in the page. The page side is the web kit, `@sigmaos/ui` ([`using-web.md`](using-web.md)): the tokens as `--sigmaos-*` custom properties, the restyle for plain HTML controls, and every `<sigmaos-*>` element. The Rust side is `tauri-plugin-sigmaos` ([`web/tauri/plugin`](../web/tauri/plugin)), which gives each webview the same `sigmaos` object the Electron preload gives. On Linux, Tauri renders with WebKitGTK; the kit is checked against Qt in it on every `bin/review`, beside Chromium.

| Piece | Where | What it does |
|---|---|---|
| Rust | `tauri-plugin-sigmaos` | `.plugin(tauri_plugin_sigmaos::init())`, the one call: the theme before first paint, every change, icons, window backgrounds. |
| Page | `@sigmaos/ui` | `import "@sigmaos/ui"`: finds the plugin's `sigmaos` and applies it. No other code, no `@tauri-apps/api`. |
| Snapshots | the plugin's `snap` feature | `app --snap out.png`, rendered on a private display, never on the desktop. |

## Add the dependencies

```toml
# src-tauri/Cargo.toml
[dependencies]
tauri = { version = "=2.12.5" }
tauri-plugin-sigmaos = { path = "../sigmaos-ui/web/tauri/plugin" }               # or
tauri-plugin-sigmaos = { git = "https://github.com/AaryanSinghChauhan09/SigmaOS-ui", rev = "<commit>" }
```

```json
{ "dependencies": { "@sigmaos/ui": "file:../sigmaos-ui/web" } }
```

The plugin depends on the core (`crates/sigmaos-theme`) directly: no `sigmaos-theme` CLI to install or spawn. It lives in a Cargo workspace of its own (`web/tauri/Cargo.toml`), which Cargo resolves for a path or git dependency alike. If your crate sits inside another workspace's directory without being a member, give it a `[workspace]` of its own, as [`examples/tauri`](../examples/tauri) does.

There's no Arch package for this route, and none is needed: the plugin is a Cargo path or git dependency compiled into your app, and `@sigmaos/ui` is bundled into your frontend.

## The one call, the one import

```rust
// src-tauri/src/main.rs
fn main() {
    tauri::Builder::default()
        .plugin(tauri_plugin_sigmaos::init())
        .run(tauri::generate_context!())
        .expect("tauri");
}
```

```js
// the page's entry (main.js, main.ts), through your bundler
import { sigmaos } from "@sigmaos/ui";
```

```html
<sigmaos-pane bordered>
  <sigmaos-heading level="heading" text="Network" subtitle="Wi-Fi and saved networks"></sigmaos-heading>
  <sigmaos-toggle label="Wi-Fi" description="On" checked></sigmaos-toggle>
  <sigmaos-button bordered text="Forget network"></sigmaos-button>
</sigmaos-pane>
```

That is the whole adoption. No capability entry, no command permissions: the plugin has no commands, so nothing in `capabilities/` changes. Everything in [`using-web.md`](using-web.md) about the elements, the restyle, the tokens in your own CSS and the frameworks (React, Vue, Svelte) applies as written.

If your app sets a Content Security Policy, let the page reach the plugin's protocol for icons and the state:

```json
"security": { "csp": "default-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' sigmaos: http://sigmaos.localhost; connect-src sigmaos: http://sigmaos.localhost" }
```

[`examples/tauri`](../examples/tauri) is the complete app, the Tauri twin of `examples/web-electron`. It has no Node step: its `build.rs` copies `web/src` next to the page, where a real app's bundler would put `@sigmaos/ui`. `cargo run --release` in it opens the window; `web/tauri/test-example` renders it on every test run.

## How the bridge works

- **Before first paint.** The plugin returns an initialization script for every webview it creates, which Tauri runs before the page's own scripts. It installs `window.sigmaos`, built by `createSigmaOS` from `web/src/api.js` (the same source the Electron preload carries, embedded at compile time), holding the state of the moment: `{ theme, iconTheme, language, tokens, colors, strings }`. It reads that state from the plugin's `sigmaos:` protocol, so a reload after a switch starts on the new theme; the state as of the webview's creation is baked in as a fallback. `import "@sigmaos/ui"` then applies it at once, so the first frame shows the theme with no fade.
- **Windows** get the theme's background (no white flash before the page paints) and its light or dark mode (`Window::set_theme`, which GTK's own dialogs and decorations follow), and follow both.
- **Changes.** The plugin runs the core's watch (`sigmaos_theme::watch`: theme switches, `sigmaos font set`, `sigmaos display text size`, Hyprland reloads, the language and the icon theme, coalesced as [`spec/following.md`](../spec/following.md) says). Each real change is evaluated into every webview window, where `createSigmaOS` applies it and then runs `sigmaos.onChange` hooks. So the changed hook fires once per change, after the new tokens are in effect, never on load.
- **Icons.** `sigmaos.icon("firefox", 48)` asks the plugin's protocol, which looks the name up in the active icon theme by the core's lookup and answers `sigmaos://localhost/icon/48/firefox`, a URL `<img>` loads from the same protocol. Only icon names resolve: a path from the page (`/etc/passwd`, `../x`) is never read.

## The changed hook

In the page, as in Electron ([`using-web.md`](using-web.md#the-changed-hook)):

```js
sigmaos.tokens.palette.background;   // "#1a1b26ff"
sigmaos.revision;                    // 0 at load, plus one per change
sigmaos.onChange((tokens, state) => redraw(tokens.palette.accent));
```

Colors fade over `motion.theme` (280 ms) on `motion.ease` through `@property` transitions, which WebKitGTK runs as Chromium does; no fade under reduced motion or on first paint.

In Rust, for anything outside the webviews (a tray icon, a native menu):

```rust
use tauri_plugin_sigmaos::SigmaOSExt;

let o = app.sigmaos();               // on an AppHandle, Window or Webview
o.tokens().palette.accent;           // sigmaos_theme::Tokens
o.revision();
o.on_change(|tokens| { /* once per change, on the main thread */ });
o.icon_path("firefox", 48);
```

`on_change` runs on the main thread, after every webview was sent the new state, so a handler can touch windows.

## Previews and snapshots

`SIGMAOS_UI_*` overrides in the app's environment reach the plugin, so `SIGMAOS_UI_THEME_DIR=…/fixtures/themes/catppuccin-latte SIGMAOS_UI_ROUNDING=8 cargo run` previews another theme and rounding.

The plugin's `snap` feature gives an app `--snap out.png [--size WxH] [--scale N]`:

```rust
fn main() {
    let snap = tauri_plugin_sigmaos::snap::from_args();   // first: it starts a private display
    let mut app = tauri::Builder::default().plugin(tauri_plugin_sigmaos::init());
    if let Some(snap) = snap {
        app = app.plugin(snap.plugin());
    }
    app.run(tauri::generate_context!()).expect("tauri");
}
```

It renders the first window at its configured size (or `--size` points) once the page has loaded and its fonts are in (and `window.sigmaosSnapReady` has settled, when the page defines it), at device scale 2, then exits. No window reaches the desktop: the app runs on a GTK broadway display of its own (`broadwayd`, from GTK 3), WebKit renders in software, and the PNG comes from `webkit_web_view_get_snapshot`. Broadway is always 1×; for 2×, export the GTK function the snap module answers for WebKit's views by adding one line to `build.rs`:

```rust
println!("cargo:rustc-link-arg-bins=-Wl,--export-dynamic-symbol=gtk_widget_get_scale_factor");
```

Without it the snap is 1×.

## The gallery and the tests

```sh
web/tauri/build                                                        # bin/build tauri
web/tauri/target/release/sigmaos-tauri-gallery                         # a window following the desktop
web/tauri/target/release/sigmaos-tauri-gallery --list-sections
web/tauri/target/release/sigmaos-tauri-gallery --snap out.png --section buttons --size 760x400 --scale 2
bin/review --bindings tauri,web                                        # WebKitGTK and Chromium against Qt
```

The gallery is `web/gallery` in a real Tauri app with the plugin, served from `web/` at run time (an edit to the kit shows up without a rebuild). `tools/bindings.py test tauri` runs:

| Test | What it covers |
|---|---|
| `plugin` | The plugin's unit tests: icon names never paths, the initialization script. |
| `node web/test/tauri.mjs` | The bridge on WebKitGTK: `sigmaos` before the page's first script, the core's tokens, strings and colors, the first frame on the theme with no fade, revision 0 and no hook on load, icons by name through the protocol (and a path refused). |
| `tools/live/run node web/test/tauri-live.mjs` | The live switch: one hook with the new tokens, revision 1, the variable changed, a fade (none with `SIGMAOS_UI_REDUCE_MOTION=1`), the Rust `on_change` once, and a reload starting on the new theme. |
| `web/tauri/test-example` | Builds `examples/tauri` and renders it. |

The Node tests drive the gallery app's `--drive PAGE` mode through `web/lib/tauri.js`, headless.

## Pins

`tauri =2.12.5` and `tauri-build =2.7.4` (`web/tauri/Cargo.toml`, `examples/tauri/Cargo.toml`); the `snap` feature pins the WebKitGTK and GTK 3 bindings Tauri's `wry` uses (`webkit2gtk =2.0.2`, `gtk =0.18.2`). An app on another Tauri 2.x builds against them as long as Cargo can unify the versions; move them together. The system needs `webkit2gtk-4.1` (2.54 tested) and, for snapshots, `broadwayd` (`gtk3`).

## Limits

- **Linux only.** The plugin compiles elsewhere (the protocol's URL follows the platform), but SigmaOS is Linux and only WebKitGTK is checked.
- **Text rasterizes differently.** WebKitGTK rounds a font's ascent and descent differently from Chromium and Qt, so baselines sit up to a pixel lower at some sizes; glyph antialiasing differs. Layout, metrics and colors match (`bin/review --bindings tauri`).
- **Webview windows only.** Changes reach every `WebviewWindow`; a second webview inside one window (Tauri's `unstable` multiwebview) gets its state on load but not the changes.
- **Snapshots need the export line for 2×** (above), and `broadwayd` on `PATH`.
