// The tiles section (spec/components/lists.md, Gallery; qt/gallery/sections/tiles.qml).
const g = (cp) => String.fromCodePoint(cp);
// The sample picture, shared with the Qt and Rune galleries.
const photo = new URL("../assets/avatar.png", import.meta.url).href;
const missing = new URL("../assets/missing.png", import.meta.url).href;
const ground = `ground="var(--sigmaos-background)"`;

export default {
  title: "Tiles",
  html: `
<div class="row" style="gap: var(--sigmaos-space-control-gap)">
  <sigmaos-badge text="New"></sigmaos-badge>
  <sigmaos-badge text="3" tone="accent" filled></sigmaos-badge>
  <sigmaos-badge text="12" tone="urgent" filled></sigmaos-badge>
  <sigmaos-badge text="Online" tone="success"></sigmaos-badge>
  <sigmaos-badge text="Low" tone="warning"></sigmaos-badge>
  <sigmaos-badge text="Offline" tone="urgent"></sigmaos-badge>
</div>
<div class="row" style="gap: var(--sigmaos-space-xxl)">
  <sigmaos-status-dot tone="success"></sigmaos-status-dot>
  <sigmaos-status-dot tone="warning"></sigmaos-status-dot>
  <sigmaos-status-dot tone="urgent"></sigmaos-status-dot>
  <sigmaos-status-dot tone="muted"></sigmaos-status-dot>
  <sigmaos-status-dot tone="accent"></sigmaos-status-dot>
  <sigmaos-avatar name="Ryan" round status="success" ${ground}></sigmaos-avatar>
  <sigmaos-avatar name="Photo" source="${photo}" status="warning" ${ground}></sigmaos-avatar>
  <sigmaos-avatar name="Server" glyph="${g(0xf048b)}" status="urgent" ${ground}></sigmaos-avatar>
</div>
<div class="row" style="gap: var(--sigmaos-space-xxl)">
  <sigmaos-avatar name="ada" size="small"></sigmaos-avatar>
  <sigmaos-avatar name="Basecamp"></sigmaos-avatar>
  <sigmaos-avatar name="SigmaOS" size="large" round></sigmaos-avatar>
  <sigmaos-avatar name="Robot" glyph="${g(0xf06a9)}"></sigmaos-avatar>
  <sigmaos-avatar name="Photo" source="${photo}" size="small"></sigmaos-avatar>
  <sigmaos-avatar name="Photo" source="${photo}" round></sigmaos-avatar>
  <sigmaos-avatar name="Photo" source="${photo}" size="large"></sigmaos-avatar>
  <sigmaos-avatar name="Missing" source="${missing}"></sigmaos-avatar>
</div>
<div class="row" style="gap: var(--sigmaos-space-xxl)">
  <sigmaos-avatar name="Files" icon-name="org.gnome.Nautilus"></sigmaos-avatar>
  <sigmaos-avatar name="Terminal" icon-name="utilities-terminal"></sigmaos-avatar>
  <sigmaos-avatar name="Firefox" icon-name="firefox"></sigmaos-avatar>
  <sigmaos-avatar name="Chromium" icon-name="chromium" size="small"></sigmaos-avatar>
  <sigmaos-avatar name="Steam" icon-name="steam" size="large"></sigmaos-avatar>
  <sigmaos-avatar name="Btop" icon-name="btop" size="small"></sigmaos-avatar>
  <sigmaos-avatar name="Nothing" icon-name="no-such-app" glyph="${g(0xf120)}"></sigmaos-avatar>
</div>
<sigmaos-tile-grid columns="4" cursor-index="2"></sigmaos-tile-grid>`,

  setup(body) {
    body.querySelector("sigmaos-tile-grid").tiles = [
      { glyph: g(0xf120), label: "Terminal" },
      { glyph: g(0xf07b), label: "Files" },
      { glyph: g(0xf0ac), label: "Browser" },
      { glyph: g(0xf001), label: "Music" },
      { glyph: g(0xf013), label: "Settings" },
      { glyph: g(0xf073), label: "Calendar" },
      { glyph: g(0xf03d), label: "Screen Recorder" },
      { name: "Photos", source: photo, label: "Photos" },
    ];
  },
};
