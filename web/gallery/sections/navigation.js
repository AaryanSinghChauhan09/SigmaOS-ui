// qt/gallery/sections/navigation.qml: a toolbar, tabs, and an icon rail beside its page.
const rail = [
  { icon: "\u{F07B}", label: "Files" },
  { icon: "\u{F002}", label: "Search" },
  { icon: "\u{F126}", label: "Source control" },
  { icon: "\u{F188}", label: "Debug" },
  { icon: "\u{F013}", label: "Settings" },
];

export default {
  title: "Navigation",
  html: `
<sigmaos-toolbar class="fill" overflow>
  <sigmaos-icon-button icon="\u{F032}"></sigmaos-icon-button>
  <sigmaos-icon-button icon="\u{F033}" cursor></sigmaos-icon-button>
  <sigmaos-icon-button icon="\u{F0CD}"></sigmaos-icon-button>
  <sigmaos-toolbar-separator></sigmaos-toolbar-separator>
  <sigmaos-icon-button icon="\u{F0CA}"></sigmaos-icon-button>
  <sigmaos-icon-button icon="\u{F0CB}"></sigmaos-icon-button>
  <sigmaos-toolbar-separator></sigmaos-toolbar-separator>
  <sigmaos-icon-button icon="\u{F03E}"></sigmaos-icon-button>
  <sigmaos-icon-button icon="\u{F0C1}"></sigmaos-icon-button>
  <sigmaos-heading slot="center" text="notes.md" centered></sigmaos-heading>
  <sigmaos-button slot="trailing" text="Share" bordered></sigmaos-button>
</sigmaos-toolbar>
<sigmaos-tabs class="fill" current-index="1" cursor-index="2" model='["General","Display","Audio","Network"]'></sigmaos-tabs>
<div class="row" style="gap: 0">
  <sigmaos-icon-rail id="nav-rail" current-index="1" model='${JSON.stringify(rail)}'></sigmaos-icon-rail>
  <div class="nav-page"><span class="text">Search</span></div>
</div>
<style>
  .nav-page { width: round(calc(320px * var(--sigmaos-space-scale)), 1px); align-self: stretch; position: relative; }
  .nav-page > span { position: absolute; left: 50%; top: 50%; transform: translate(-50%, -50%); color: var(--sigmaos-text-dim); }
</style>`,
};
