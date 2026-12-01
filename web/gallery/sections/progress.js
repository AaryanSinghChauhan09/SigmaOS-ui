// qt/gallery/sections/progress.qml
export default {
  title: "Progress",
  html: `
<div class="row" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-meter style="width: 220px" value="0.2" markers="[0.5, 0.8]"></sigmaos-meter>
  <sigmaos-meter style="width: 220px" value="0.65" markers="[0.5, 0.8]"></sigmaos-meter>
  <sigmaos-meter style="width: 220px" value="0.92" alarming markers="[0.5, 0.8]"></sigmaos-meter>
</div>
<sigmaos-meter style="width: 360px" value="0.65" label="Battery" value-text="65%"></sigmaos-meter>
<div class="row" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-progress-bar style="width: 340px" value="0.4"></sigmaos-progress-bar>
  <sigmaos-progress-bar style="width: 340px" indeterminate></sigmaos-progress-bar>
</div>
<div class="row" style="gap: var(--sigmaos-space-huge)">
  <sigmaos-spinner></sigmaos-spinner>
  <sigmaos-spinner size="icon-large"></sigmaos-spinner>
  <sigmaos-spinner pulse></sigmaos-spinner>
  <sigmaos-spinner pulse size="icon-large"></sigmaos-spinner>
</div>`,
};
