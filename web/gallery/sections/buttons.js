export default {
  title: "Buttons",
  html: `
<div class="row" style="gap: var(--sigmaos-space-control-gap)">
  <sigmaos-button text="Plain"></sigmaos-button>
  <sigmaos-button text="Bordered" bordered></sigmaos-button>
  <sigmaos-button text="Hover" bordered cursor></sigmaos-button>
  <sigmaos-button text="Selected" bordered selected></sigmaos-button>
  <sigmaos-button text="Icon" icon="\u{F013}" bordered></sigmaos-button>
  <sigmaos-icon-button icon="\u{F011}" bordered></sigmaos-icon-button>
  <sigmaos-icon-button icon="\u{F021}" bordered cursor></sigmaos-icon-button>
</div>
<sigmaos-button-group value="center" options='[{"value":"left","label":"Left"},{"value":"center","label":"Center"},{"value":"right","label":"Right"}]'></sigmaos-button-group>`,
};
