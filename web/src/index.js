// @sigmaos/ui: import it in a renderer and the page follows the SigmaOS theme.
//
//   import "@sigmaos/ui";                         // or: import { sigmaos } from "@sigmaos/ui";
//
// On import it connects to whatever delivers the core's state (the Electron preload, or Tauri's
// tauri-plugin-sigmaos; a harness's window.sigmaosBridge; a <script type="application/json"
// id="sigmaos-state"> snapshot; or the dev helper's events, <meta name="sigmaos-events"
// content="/sigmaos/events">), puts the tokens on :root
// as --sigmaos-* custom properties, restyles plain HTML controls (src/restyle.css) and defines every
// <sigmaos-*> element. A theme switch fades the colors and then runs sigmaos.onChange hooks.

import { sigmaosApi, applyState, connectSigmaOS, setSigmaOSState, fading } from "./runtime.js";
import { restyleSheet, restyleCss } from "./restyle.js";
import { defineElements } from "./elements/index.js";

/** The page's sigmaos: tokens, revision, onChange, string, icon(s). Also `window.sigmaos`. */
export const sigmaos = sigmaosApi();

const skipRestyle =
  typeof document !== "undefined" &&
  document.querySelector('meta[name="sigmaos-ui"][content~="no-restyle"]');
if (!skipRestyle) {
  // Before the tokens' sheet, in its own layer: the page's own rules win over both.
  const restyle = restyleSheet();
  if (!document.adoptedStyleSheets.includes(restyle)) document.adoptedStyleSheets = [restyle, ...document.adoptedStyleSheets];
}

defineElements();

export { applyState, connectSigmaOS, setSigmaOSState, fading, defineElements, restyleCss };
export { tokensToCss, tokensToCssText, borderGradient } from "./tokens.js";
export * from "./elements/index.js";
