// qt/gallery/sections/messages.qml
export default {
  title: "Messages",
  html: `
<div class="row" style="gap: var(--sigmaos-space-huge)">
  <div class="col" style="width: 350px; height: 150px; justify-content: center; align-items: stretch">
    <sigmaos-empty-state glyph="\u{f05aa}" title="No networks found" hint="Turn on Wi-Fi to scan" action-text="Scan"></sigmaos-empty-state>
  </div>
  <div class="col" style="width: 350px; height: 150px; justify-content: center; align-items: stretch">
    <sigmaos-empty-state size="overlay" glyph="\u{f014c}" title="Clipboard is empty" hint="Copy something to see it here"></sigmaos-empty-state>
  </div>
</div>
<sigmaos-banner class="fill" tone="info" text="SigmaOS 3.2 is available" action-text="Update" dismissible></sigmaos-banner>
<sigmaos-banner class="fill" tone="success" text="Backup finished" dismissible></sigmaos-banner>
<sigmaos-banner class="fill" tone="warning" text="Battery is low (12%)" dismissible></sigmaos-banner>
<sigmaos-banner class="fill" tone="error" text="Could not reach the update server" dismissible></sigmaos-banner>
<sigmaos-toast glyph="\u{f012c}" title="Export finished" text="sigmaos-demo.mp4 · 42 MB" action-text="Open" countdown="0.6"></sigmaos-toast>`,
};
