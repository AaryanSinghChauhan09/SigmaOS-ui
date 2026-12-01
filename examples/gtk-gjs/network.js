#!/usr/bin/env -S gjs -m
// A tiny SigmaOS panel in GJS, following the live theme.
//
//   gjs -m network.js                         a window; switch themes while it runs
//   SIGMAOS_GTK_SNAP=out.png gjs -m network.js     render it once and exit
//
// Needs the SigmaOS-1 typelib (GI_TYPELIB_PATH when it isn't installed).
import Gtk from "gi://Gtk?version=4.0";
import SigmaOS from "gi://SigmaOS?version=1";

const app = new Gtk.Application({ application_id: "org.sigmaos.examples.NetworkGjs" });
app.connect("activate", () => {
  const theme = SigmaOS.init(); // the one call: SigmaOS's look on GTK and libadwaita, following the desktop
  theme.connect("changed", (t, tokens) =>
    printerr(`theme changed: ${tokens.recursiveUnpack().palette.background}, revision ${t.revision}`));
  const pad = theme.get_spacing("panelPadding");

  const pane = new SigmaOS.Pane({ bordered: true });
  pane.append(new SigmaOS.Heading({ text: "Network", subtitle: "Wi-Fi and saved networks", level: "heading" }));
  const wifi = new SigmaOS.Toggle({ label: "Wi-Fi", description: "On", checked: true });
  wifi.connect("toggled", (t) => { t.description = t.checked ? "On" : "Off"; });
  pane.append(wifi);
  const row = new SigmaOS.ListRow({ title: "Basecamp", glyph: "\u{F0928}", value: "5 GHz", current: true });
  row.set_status("Connected", "success");
  pane.append(row);
  pane.append(new SigmaOS.Button({ label: "Forget network", bordered: true, halign: Gtk.Align.START }));
  pane.set_margin_start(pad);
  pane.set_margin_end(pad);
  pane.set_margin_top(pad);
  pane.set_valign(Gtk.Align.START);

  const window = new Gtk.ApplicationWindow({ application: app, title: "Network", default_width: 400, default_height: 340 });
  window.set_child(pane);
  window.present();
});
app.run([]);
