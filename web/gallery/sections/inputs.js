export default {
  title: "Inputs",
  html: `
<div class="row" style="gap: var(--sigmaos-space-control-gap)">
  <sigmaos-text-field style="width: 220px" placeholder="Search…"></sigmaos-text-field>
  <sigmaos-text-field style="width: 220px" value="SigmaOS"></sigmaos-text-field>
  <sigmaos-text-field style="width: 220px" value="Hovered" cursor></sigmaos-text-field>
</div>
<div class="row" style="gap: var(--sigmaos-space-xxl)">
  <sigmaos-number-field label="Gaps" value="10" from="0" to="40"></sigmaos-number-field>
  <sigmaos-dropdown label="Theme" value="tokyo-night" options='[{"value":"tokyo-night","label":"Tokyo Night"},{"value":"nord","label":"Nord"}]'></sigmaos-dropdown>
</div>`,
};
