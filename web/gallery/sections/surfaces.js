export default {
  title: "Surfaces",
  html: `
<div class="row top" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-card title="Network" style="width: 300px">
    <sigmaos-toggle label="Wi-Fi" description="Basecamp" checked style="width: auto"></sigmaos-toggle>
    <sigmaos-separator></sigmaos-separator>
    <div class="col fill">
      <sigmaos-menu-row text="Basecamp" checked></sigmaos-menu-row>
      <sigmaos-menu-row text="Basecamp Guest" highlighted></sigmaos-menu-row>
      <sigmaos-menu-row text="Coffee Shop"></sigmaos-menu-row>
    </div>
  </sigmaos-card>
  <div class="col" style="gap: var(--sigmaos-space-huge)">
    <sigmaos-tooltip held text="Restart Wi-Fi"></sigmaos-tooltip>
    <div style="position: relative; width: 340px; height: 170px">
      <sigmaos-confirm-dialog open data-no-autofocus message="Remove the Coffee Shop network?"></sigmaos-confirm-dialog>
    </div>
  </div>
</div>
<div class="row top" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-pane title="Layers" subtitle="3 items" divider="left" style="width: 240px">
    <sigmaos-icon-button slot="actions" icon="\u{F067}"></sigmaos-icon-button>
    <div class="col fill">
      <sigmaos-menu-row text="Background"></sigmaos-menu-row>
      <sigmaos-menu-row text="Title" checked></sigmaos-menu-row>
      <sigmaos-menu-row text="Logo"></sigmaos-menu-row>
    </div>
  </sigmaos-pane>
  <sigmaos-pane title="Night light" subtitle="Sunset to sunrise" bordered style="width: 240px">
    <sigmaos-toggle-switch slot="actions" checked></sigmaos-toggle-switch>
    <sigmaos-setting-row label="Strength" style="width: auto">
      <sigmaos-slider style="width: 100px" value="0.6"></sigmaos-slider>
    </sigmaos-setting-row>
  </sigmaos-pane>
</div>
<div class="row top" style="gap: var(--sigmaos-space-huge)">
  <div class="col" style="gap: var(--sigmaos-space-huge); width: 240px">
    <sigmaos-heading class="fill" text="Settings" subtitle="SigmaOS" level="display"></sigmaos-heading>
    <sigmaos-heading class="fill" text="Appearance" subtitle="Theme, font and rounding" level="heading"></sigmaos-heading>
  </div>
  <div class="col" style="gap: var(--sigmaos-space-huge); width: 240px">
    <sigmaos-heading class="fill" text="Frame"><sigmaos-icon-button icon="\u{F141}"></sigmaos-icon-button></sigmaos-heading>
    <sigmaos-heading class="fill" text="notes.md" subtitle="~/Documents" centered></sigmaos-heading>
  </div>
</div>`,
};
