// Real UIs built only from kit elements and tokens (spec/components/composed.md, Gallery;
// qt/gallery/sections/composed.qml): the gallery adds nothing but layout.
import { SearchList } from "../../src/elements/composed.js";

const g = (cp) => String.fromCodePoint(cp);
const searchItems = [
  { glyph: g(0xf120), title: "Terminal", subtitle: "App", detail: "Open a new terminal window." },
  { glyph: g(0xf031), title: "Terminal font", subtitle: "Style", detail: "Pick the monospace font every terminal uses." },
  { glyph: g(0xf1fc), title: "Terminal theme", subtitle: "Style", detail: "Match the terminal colors to the desktop theme." },
  { glyph: g(0xf0a3), title: "Intermediate CA", subtitle: "Certificate", detail: "Trust a certificate authority for this machine." },
];
const json = (v) => JSON.stringify(v).replace(/'/g, "&#39;");

export default {
  title: "Composed",
  html: `
<div class="row top" style="gap: calc(var(--sigmaos-space-huge) * 2)">
  <sigmaos-card style="width: 360px">
    <sigmaos-hero glyph="${g(0xf0928)}" title="Wi-Fi" status="Connected to Basecamp">
      <sigmaos-toggle-switch slot="trailing" checked></sigmaos-toggle-switch>
    </sigmaos-hero>
    <sigmaos-section-header text="Networks"></sigmaos-section-header>
    <sigmaos-scroll-area max-height="280" spacing="var(--sigmaos-space-xxs)">
      <sigmaos-list-row glyph="${g(0xf0928)}" title="Basecamp" status="Connected" status-tone="success" current></sigmaos-list-row>
      <sigmaos-list-row glyph="${g(0xf0925)}" title="Basecamp Guest" subtitle="Open" action-glyph="${g(0xf0159)}" action-urgent cursor></sigmaos-list-row>
      <sigmaos-list-row glyph="${g(0xf0922)}" title="Coffee Shop" subtitle="WPA2" trailing-glyph="${g(0xf033e)}">
        <div slot="expansion" class="row" style="gap: var(--sigmaos-space-md)">
          <sigmaos-password-field style="flex: 1; width: auto" placeholder="Password"></sigmaos-password-field>
          <sigmaos-button text="Connect" bordered></sigmaos-button>
        </div>
      </sigmaos-list-row>
      <sigmaos-list-row glyph="${g(0xf091f)}" title="Library" subtitle="Saved" trailing-glyph="${g(0xf033e)}" action-glyph="${g(0xf0159)}" action-urgent></sigmaos-list-row>
    </sigmaos-scroll-area>
    <sigmaos-separator></sigmaos-separator>
    <sigmaos-key-value pairs='[{"label":"IP","value":"192.168.1.24"},{"label":"Gateway","value":"192.168.1.1"},{"label":"DNS","value":"1.1.1.1"}]'></sigmaos-key-value>
  </sigmaos-card>

  <sigmaos-pane style="width: 300px" title="Recording 1" subtitle="1920 × 1080 · 0:42" divider="left">
    <sigmaos-icon-button slot="actions" icon="${g(0xf0e2)}"></sigmaos-icon-button>
    <sigmaos-icon-button slot="actions" icon="${g(0xf01e)}"></sigmaos-icon-button>
    <sigmaos-button slot="actions" text="Export" bordered></sigmaos-button>
    <sigmaos-tabs model='["Shape","Cursor","Zoom"]' current-index="0"></sigmaos-tabs>
    <sigmaos-section-header text="Frame"></sigmaos-section-header>
    <div class="col fill" style="align-items: stretch">
      <sigmaos-setting-row style="width: auto" label="Radius"><sigmaos-slider style="width: 110px" value="0.4"></sigmaos-slider></sigmaos-setting-row>
      <sigmaos-setting-row style="width: auto" label="Border"><sigmaos-dropdown style="width: 110px" hide-label value="solid" options='[{"value":"solid","label":"Solid"},{"value":"none","label":"None"}]'></sigmaos-dropdown></sigmaos-setting-row>
      <sigmaos-setting-row style="width: auto" label="Shadow" cursor><sigmaos-toggle-switch checked></sigmaos-toggle-switch></sigmaos-setting-row>
    </div>
    <sigmaos-section-header text="Background"></sigmaos-section-header>
    <div class="col fill" style="align-items: stretch">
      <sigmaos-setting-row style="width: auto" label="Fill"><sigmaos-color-well swatch="var(--sigmaos-accent)"></sigmaos-color-well></sigmaos-setting-row>
      <sigmaos-setting-row style="width: auto" label="Padding"><sigmaos-number-field value="24" from="0" to="96"></sigmaos-number-field></sigmaos-setting-row>
    </div>
  </sigmaos-pane>
</div>

<div class="row top" style="gap: calc(var(--sigmaos-space-huge) * 2)">
  <sigmaos-search-list id="composed-search" style="width: 360px; height: 300px" query="term" show-detail items='${json(searchItems)}'></sigmaos-search-list>
  <sigmaos-search-list style="width: 300px; height: 200px" query="zzz" items='${json(searchItems.filter((i) => SearchList.matches(i.title, "zzz")))}'></sigmaos-search-list>
</div>`,

  setup(body) {
    const s = body.querySelector("#composed-search");
    s.cursor.set("results", 1);
    s.renderCursor();
  },
};
