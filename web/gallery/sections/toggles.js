export default {
  title: "Toggles",
  html: `
<div class="row" style="gap: var(--sigmaos-space-xxl)">
  <sigmaos-toggle-switch></sigmaos-toggle-switch>
  <sigmaos-toggle-switch checked></sigmaos-toggle-switch>
  <sigmaos-toggle-switch cursor></sigmaos-toggle-switch>
  <sigmaos-toggle-switch checked cursor></sigmaos-toggle-switch>
</div>
<sigmaos-toggle style="width: 360px" label="Wi-Fi" description="Connected to Basecamp" checked></sigmaos-toggle>
<sigmaos-toggle style="width: 360px" label="Bluetooth" description="Off" cursor></sigmaos-toggle>`,
};
