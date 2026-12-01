// qt/gallery/sections/forms.qml
export default {
  title: "Forms",
  html: `
<div class="col" style="width: 480px">
  <sigmaos-setting-row style="width: 480px" label="Night light" description="Warm the screen after sunset">
    <sigmaos-toggle-switch checked></sigmaos-toggle-switch>
  </sigmaos-setting-row>
  <sigmaos-setting-row style="width: 480px" label="Theme" description="Applies to every app">
    <sigmaos-dropdown hide-label style="width: 180px" value="tokyo-night" options='[{"value":"tokyo-night","label":"Tokyo Night"},{"value":"nord","label":"Nord"}]'></sigmaos-dropdown>
  </sigmaos-setting-row>
  <sigmaos-setting-row style="width: 480px" label="Gaps" description="Space between windows">
    <sigmaos-number-field value="10" from="0" to="40"></sigmaos-number-field>
  </sigmaos-setting-row>
</div>
<div class="row" style="gap: calc(var(--sigmaos-space-huge) * 2); align-items: flex-start">
  <div class="col" style="gap: var(--sigmaos-space-lg)">
    <sigmaos-checkbox label="Show seconds"></sigmaos-checkbox>
    <sigmaos-checkbox label="Show date" checked></sigmaos-checkbox>
    <sigmaos-checkbox label="Show weekday" cursor></sigmaos-checkbox>
    <sigmaos-checkbox label="Show week number" disabled></sigmaos-checkbox>
    <sigmaos-checkbox label="Twelve-hour clock" description="Show AM and PM" checked></sigmaos-checkbox>
  </div>
  <sigmaos-radio-group value="bottom" options='[{"value":"top","label":"Top"},{"value":"bottom","label":"Bottom"},{"value":"hidden","label":"Hidden"}]'></sigmaos-radio-group>
</div>
<div class="row" style="gap: var(--sigmaos-space-control-gap); align-items: flex-start">
  <sigmaos-password-field style="width: 220px" placeholder="Password"></sigmaos-password-field>
  <sigmaos-password-field style="width: 220px" text="hunter22" revealable></sigmaos-password-field>
  <sigmaos-password-field style="width: 220px" text="letmein" error="Wrong password, try again"></sigmaos-password-field>
</div>
<sigmaos-text-area id="forms-notes" style="width: 480px"></sigmaos-text-area>`,
  setup(body) {
    body.querySelector("#forms-notes").text = "Back up your dotfiles\nbefore switching themes,\nthen run sigmaos update.";
  },
};
