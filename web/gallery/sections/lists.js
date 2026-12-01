// The lists section (spec/components/lists.md, Gallery; qt/gallery/sections/lists.qml).
import { CursorModel } from "../../src/elements/lists.js";

const g = (cp) => String.fromCodePoint(cp);

export default {
  title: "Lists",
  html: `
<sigmaos-scroll-area id="lists-scroll" tabindex="0" style="width: 420px; outline: none" max-height="340" spacing="var(--sigmaos-space-xxs)">
  <sigmaos-list-row glyph="${g(0xf0928)}" title="Coffee Shop" subtitle="WPA2" value="5 GHz" trailing-glyph="${g(0xf033e)}"></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf0925)}" title="Basecamp Guest" subtitle="Open"></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf0928)}" title="Basecamp" status="Connected" status-tone="success" current></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf091f)}" title="Neighbor 5G" subtitle="Out of range" disabled></sigmaos-list-row>
  <sigmaos-list-row title="Messages" subtitle="From Basecamp">
    <sigmaos-avatar slot="leading" name="Messages" size="small"></sigmaos-avatar>
    <sigmaos-badge slot="trailing" text="3" tone="accent" filled></sigmaos-badge>
  </sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf00af)}" title="Headphones" subtitle="Battery 80%">
    <sigmaos-toggle-switch slot="trailing" checked passive></sigmaos-toggle-switch>
  </sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf0922)}" title="Office" subtitle="Saved" trailing-glyph="${g(0xf033e)}" action-glyph="${g(0xf0159)}" action-urgent action-cursor></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf0922)}" title="Library" subtitle="WPA2" trailing-glyph="${g(0xf033e)}" action-glyph="${g(0xf0159)}" action-urgent></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf091f)}" title="Airport Free WiFi" subtitle="Open"></sigmaos-list-row>
</sigmaos-scroll-area>
<div class="col" style="width: 420px; gap: var(--sigmaos-space-xxs); align-items: stretch">
  <sigmaos-list-row glyph="${g(0xf03d8)}" title="Appearance" subtitle="Theme, font, rounding" trailing-glyph="${g(0xf0142)}"></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf0379)}" title="Display" subtitle="2560 × 1440" trailing-glyph="${g(0xf0142)}"></sigmaos-list-row>
  <sigmaos-list-row glyph="${g(0xf02cb)}" title="Headphones" subtitle="Output" current trailing-glyph="${g(0xf012c)}" trailing-tone="accent"></sigmaos-list-row>
</div>
<sigmaos-hero style="width: 420px" glyph="${g(0xf0928)}" title="Wi-Fi" status="Connected to Basecamp">
  <sigmaos-toggle-switch slot="trailing" checked></sigmaos-toggle-switch>
</sigmaos-hero>
<sigmaos-hero style="width: 420px" glyph="${g(0xf00b2)}" title="Bluetooth" status="No adapter found" error glyph-opacity="0.5"></sigmaos-hero>
<sigmaos-key-value pair-columns="2" pairs='[{"label":"Ping","value":"18 ms"},{"label":"Packet loss","value":"4%","tone":"urgent"},{"label":"Receiving","value":"1.2 MB/s"},{"label":"Sending","value":"240 KB/s"},{"label":"IP address","value":"192.168.1.24"},{"label":"Gateway","value":"192.168.1.1"}]'></sigmaos-key-value>`,

  // The scroll area's rows follow a CursorModel: the keys (focus the list) and the pointer move it.
  setup(body) {
    const scroll = body.querySelector("#lists-scroll");
    const rows = [...scroll.querySelectorAll("sigmaos-list-row")];
    const cursor = new CursorModel({ sections: [{ name: "rows", count: rows.length }] });
    const render = () => rows.forEach((r, i) => (r.cursor = cursor.isAt("rows", i)));
    cursor.addEventListener("change", render);
    cursor.addEventListener("moved", (e) => {
      if (e.detail.byKey) scroll.ensureVisible(rows[e.detail.index]);
    });
    scroll.addEventListener("keydown", (e) => cursor.handleKey(e));
    rows.forEach((r, i) => {
      if (!r.disabled) r.addEventListener("pointermove", (e) => cursor.pointerMoved(e, "rows", i));
    });
    cursor.set("rows", 1);
    scroll.cursorModel = cursor;
  },
};
