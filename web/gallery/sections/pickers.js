// qt/gallery/sections/pickers.qml
export default {
  title: "Pickers",
  html: `
<div class="row" style="gap: var(--sigmaos-space-xxl); align-items: flex-start">
  <sigmaos-multi-select label="Bar modules" options='["Clock","Battery","Network","Volume","Bluetooth"]' values='["Clock","Battery","Network","Volume"]'></sigmaos-multi-select>
  <div style="height: 280px">
    <sigmaos-multi-select id="pickers-open" label="Notify for" options='["Calendar","Mail","Messages","Updates","Battery"]' values='["Mail","Updates"]'></sigmaos-multi-select>
  </div>
</div>
<div class="row" style="gap: var(--sigmaos-space-control-gap)">
  <sigmaos-color-well swatch="var(--sigmaos-accent)"></sigmaos-color-well>
  <sigmaos-color-well swatch="var(--sigmaos-success)" cursor></sigmaos-color-well>
  <sigmaos-color-well swatch="var(--sigmaos-urgent)"></sigmaos-color-well>
</div>
<sigmaos-swatch-strip current-index="2" colors='["var(--sigmaos-accent)","var(--sigmaos-urgent)","var(--sigmaos-warning)","var(--sigmaos-success)","var(--sigmaos-foreground)","var(--sigmaos-text-dim)","var(--sigmaos-text-faint)","var(--sigmaos-muted)"]'></sigmaos-swatch-strip>
<div style="position: relative; width: 420px; height: 200px">
  <sigmaos-card title="Displays" style="position: absolute; inset: 0">
    <div class="col fill">
      <sigmaos-menu-row text="Built-in display" checked></sigmaos-menu-row>
      <sigmaos-menu-row text="External monitor"></sigmaos-menu-row>
      <sigmaos-menu-row text="Projector"></sigmaos-menu-row>
    </div>
  </sigmaos-card>
  <sigmaos-dialog open data-no-autofocus title="Discard changes?" message="Your edits to Tokyo Night will be lost." secondary-text="Keep editing" primary-text="Discard" destructive></sigmaos-dialog>
</div>`,
  async setup(body) {
    // Held open, as Qt's gallery holds it: once the page is laid out, which the popup clamps to.
    await new Promise((r) => requestAnimationFrame(() => requestAnimationFrame(r)));
    body.querySelector("#pickers-open").open();
  },
};
