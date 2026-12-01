// Swatches, state chips and the type scale (qt/gallery/sections/tokens.qml).
const swatches = ["foreground", "background", "accent", "urgent", "muted"];
const states = [
  ["normal", "normal"],
  ["hover-cursor", "hover"],
  ["focus", "focus"],
  ["selected", "selected"],
];
const sizes = ["displayLarge", "display", "heading", "title", "subtitle", "body", "bodySmall", "caption"];
const kebab = (s) => s.replace(/[A-Z]/g, (c) => "-" + c.toLowerCase());

export default {
  title: "Tokens",
  html: (sigmaos) => `
<style>
  .tk-flow { display: flex; flex-wrap: wrap; align-items: flex-start; gap: var(--sigmaos-space-lg); }
  .tk-swatch { display: flex; flex-direction: column; align-items: flex-start; gap: var(--sigmaos-space-xs); }
  .tk-swatch > div { width: 64px; height: 32px; box-sizing: border-box; border: 1px solid var(--sigmaos-control-normal-border); border-radius: var(--sigmaos-radius-small); }
  .tk-swatch > span { font-size: var(--sigmaos-font-caption); line-height: var(--sigmaos-line-caption, normal); }
  .tk-chip { width: 120px; height: var(--sigmaos-space-control-height); box-sizing: border-box; display: flex; align-items: center; justify-content: center;
    border-style: solid; border-radius: var(--sigmaos-radius); font-size: var(--sigmaos-font-body); }
  .tk-scale { display: flex; flex-direction: column; align-items: flex-start; gap: var(--sigmaos-space-xs); }
</style>
<div class="tk-flow fill">
  ${swatches.map((s) => `<div class="tk-swatch"><div style="background: var(--sigmaos-${s})"></div><span class="text">${s}</span></div>`).join("")}
</div>
<div class="tk-flow fill">
  ${states
    .map(
      ([label, s]) =>
        `<div class="tk-chip text" style="background: var(--sigmaos-control-${s}-fill); border-color: var(--sigmaos-control-${s}-border); border-width: var(--sigmaos-control-${s}-border-width);${s === "selected" ? " font-weight: bold; color: var(--sigmaos-control-selected-text);" : ""}">${label}</div>`,
    )
    .join("")}
</div>
<div class="tk-scale">
  ${sizes.map((s) => `<span class="text" style="font-size: var(--sigmaos-font-${kebab(s)}); line-height: var(--sigmaos-line-${kebab(s)}, normal)">${s} ${sigmaos.tokens ? sigmaos.tokens.font[s] : ""}</span>`).join("")}
</div>`,
};
