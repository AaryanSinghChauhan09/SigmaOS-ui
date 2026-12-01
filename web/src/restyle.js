// The plain-HTML restyle: existing pages' own controls (button, input, textarea, select, checkbox,
// radio, range, progress, meter, dialog, scrollbars, links, selection) drawn with the --sigmaos-*
// tokens the way the kit draws its own: foreground glass, the [controls] states, focus like hover,
// Hyprland's corners, one font. `import "@sigmaos/ui"` adopts it; web/build writes it to
// src/restyle.css too, for a <link>. Everything sits in @layer sigmaos.restyle and inside :where(),
// so any rule of the page's own wins. Opt out with <meta name="sigmaos-ui" content="no-restyle">.

const sp = (n) => `max(1px, round(calc(${n}px * var(--sigmaos-space-scale, 1)), 1px))`;
const line = (t) => `var(--sigmaos-line-${t}, normal)`;

export const restyleCss = `@layer sigmaos.restyle {
:where(html) {
  background: var(--sigmaos-background);
  color: var(--sigmaos-foreground);
  font-family: var(--sigmaos-font-family);
  font-size: var(--sigmaos-font-body);
  line-height: ${line("body")};
  accent-color: var(--sigmaos-accent);
  caret-color: var(--sigmaos-foreground);
}
:where(body) { margin: 0; }
::selection { background: var(--sigmaos-control-selection-fill); color: var(--sigmaos-foreground); }
:where(a) { color: var(--sigmaos-accent); text-decoration-color: color-mix(in srgb, var(--sigmaos-accent) 50%, transparent); }
:where(a:hover) { text-decoration-color: currentColor; }
:where(hr) { border: 0; height: 1px; background: var(--sigmaos-track); margin: var(--sigmaos-space-lg) 0; }
:where(h1, h2, h3, h4) { font-weight: bold; margin: 0 0 var(--sigmaos-space-sm); }
:where(h1) { font-size: var(--sigmaos-font-display); line-height: ${line("display")}; }
:where(h2) { font-size: var(--sigmaos-font-heading); line-height: ${line("heading")}; }
:where(h3) { font-size: var(--sigmaos-font-title); line-height: ${line("title")}; }
:where(h4) { font-size: var(--sigmaos-font-subtitle); line-height: ${line("subtitle")}; }
:where(small) { font-size: var(--sigmaos-font-caption); color: var(--sigmaos-text-dim); }
:where(code, kbd, pre, samp) { font-family: var(--sigmaos-font-family); font-size: 1em; }
:where(kbd) {
  display: inline-block; padding: 0 var(--sigmaos-space-xs); border-radius: var(--sigmaos-radius-small);
  border: 1px solid var(--sigmaos-control-normal-border); background: var(--sigmaos-control-normal-fill);
  font-size: var(--sigmaos-font-caption); line-height: ${line("caption")};
}
:where(fieldset) { border: 1px solid var(--sigmaos-track); border-radius: var(--sigmaos-radius); padding: var(--sigmaos-space-panel-padding); margin: 0; }
:where(legend) { padding: 0 var(--sigmaos-space-sm); color: var(--sigmaos-text-dim); font-size: var(--sigmaos-font-caption); font-weight: bold; }
:where(label) { cursor: default; }

/* Buttons: the kit's bordered Button. */
:where(button, input:is([type="button"], [type="submit"], [type="reset"]), ::file-selector-button) {
  appearance: none; box-sizing: border-box; margin: 0;
  font: inherit; font-size: var(--sigmaos-font-body); line-height: ${line("body")};
  color: var(--sigmaos-foreground);
  background: transparent;
  border-style: solid; border-width: var(--sigmaos-control-normal-border-width); border-color: var(--sigmaos-control-normal-border);
  border-radius: var(--sigmaos-radius);
  padding: var(--sigmaos-space-control-padding-y) var(--sigmaos-space-control-padding-x);
  cursor: pointer; outline: none;
  transition: background-color var(--sigmaos-motion-fast), border-color var(--sigmaos-motion-fast), transform var(--sigmaos-motion-press) var(--sigmaos-ease-out);
}
:where(button, input:is([type="button"], [type="submit"], [type="reset"])):where(:hover, [aria-expanded="true"]),
::file-selector-button:hover {
  background: var(--sigmaos-control-hover-fill); border-color: var(--sigmaos-control-hover-border);
}
:where(button, input:is([type="button"], [type="submit"], [type="reset"])):focus-visible {
  background: var(--sigmaos-control-focus-fill); border-color: var(--sigmaos-control-focus-border);
}
:where(button, input:is([type="button"], [type="submit"], [type="reset"])):active:not(:disabled),
::file-selector-button:active {
  background: var(--sigmaos-control-pressed-fill); transform: scale(0.97);
}
:where(button[aria-pressed="true"], button[aria-selected="true"]) {
  background: var(--sigmaos-control-selected-fill); color: var(--sigmaos-control-selected-text); font-weight: bold;
}
:where(input[type="file"]) { font: inherit; color: var(--sigmaos-text-dim); }
::file-selector-button { margin-right: var(--sigmaos-space-control-gap); }

/* Text inputs, textarea, select: the kit's TextField. */
:where(input:not([type]), input:is([type="text"], [type="search"], [type="email"], [type="password"], [type="url"], [type="tel"], [type="number"], [type="date"], [type="time"], [type="datetime-local"], [type="month"], [type="week"]), textarea, select) {
  appearance: none; box-sizing: border-box; margin: 0;
  font: inherit; font-size: var(--sigmaos-font-body); line-height: ${line("body")};
  color: var(--sigmaos-foreground);
  background: var(--sigmaos-control-normal-fill);
  border-style: solid; border-width: var(--sigmaos-control-normal-border-width); border-color: var(--sigmaos-control-normal-border);
  border-radius: var(--sigmaos-radius);
  padding: var(--sigmaos-space-input-padding-y) var(--sigmaos-space-control-padding-x);
  outline: none;
  transition: background-color var(--sigmaos-motion-fast), border-color var(--sigmaos-motion-fast);
}
:where(input, textarea, select):where(:not([type="checkbox"], [type="radio"], [type="range"], [type="button"], [type="submit"], [type="reset"], [type="file"], [type="color"])):hover {
  background: var(--sigmaos-control-hover-fill); border-color: var(--sigmaos-control-hover-border);
}
:where(input, textarea, select):where(:not([type="checkbox"], [type="radio"], [type="range"], [type="button"], [type="submit"], [type="reset"], [type="file"], [type="color"])):focus {
  background: var(--sigmaos-control-focus-fill); border-color: var(--sigmaos-control-focus-border);
}
:where(input, textarea)::placeholder { color: var(--sigmaos-text-faint); opacity: 1; }
:where(textarea) { resize: vertical; min-height: calc(3 * ${line("body")} + 2 * var(--sigmaos-space-input-padding-y)); }
:where(input[type="search"])::-webkit-search-cancel-button { appearance: none; }
:where(input[type="number"])::-webkit-inner-spin-button { opacity: 0.6; }
:where(input)::-webkit-calendar-picker-indicator { filter: invert(var(--sigmaos-invert, 0)); opacity: 0.6; }
:root[data-sigmaos-mode="dark"] { --sigmaos-invert: 1; }

/* select: the kit's Dropdown, with its list on the popups surface where Chromium can draw it. */
:where(select) {
  padding-right: calc(var(--sigmaos-space-control-gap) + var(--sigmaos-font-body) + var(--sigmaos-space-md));
  background-image: linear-gradient(45deg, transparent 50%, var(--sigmaos-text-dim) 50%), linear-gradient(135deg, var(--sigmaos-text-dim) 50%, transparent 50%);
  background-size: 4px 4px, 4px 4px;
  background-position: right calc(var(--sigmaos-space-control-gap) + 4px) center, right var(--sigmaos-space-control-gap) center;
  background-repeat: no-repeat;
  cursor: pointer;
}
@supports (appearance: base-select) {
  :where(select) { appearance: base-select; background-image: none; padding-right: var(--sigmaos-space-control-gap); }
  :where(select)::picker-icon { content: "\\F0140"; font-family: var(--sigmaos-font-family); color: ${"var(--sigmaos-text-dim)"}; }
  :where(select)::picker(select) {
    appearance: base-select;
    background: var(--sigmaos-popups-background); color: var(--sigmaos-popups-text);
    border-style: solid; border-width: var(--sigmaos-control-normal-border-width); border-color: var(--sigmaos-popups-border-solid);
    border-radius: var(--sigmaos-radius); padding: var(--sigmaos-space-hairline);
    margin-top: var(--sigmaos-space-xxs); box-shadow: none;
  }
  :where(select) :where(option) {
    min-height: var(--sigmaos-space-popup-row-height); padding: 0 var(--sigmaos-space-control-padding-x);
    display: flex; align-items: center; outline: none;
  }
  :where(select) :where(option):is(:hover, :focus-visible) { background: var(--sigmaos-control-hover-fill); }
  :where(select) :where(option):checked { color: var(--sigmaos-accent); }
  :where(select) :where(option)::checkmark { display: none; }
}
:where(option) { background: var(--sigmaos-popups-background); color: var(--sigmaos-popups-text); }

/* Checkbox and radio: the kit's Checkbox and Radio box. */
:where(input:is([type="checkbox"], [type="radio"])) {
  appearance: none; box-sizing: border-box; margin: 0 var(--sigmaos-space-sm) 0 0;
  width: ${sp(16)}; height: ${sp(16)}; flex: none; vertical-align: -0.2em;
  display: inline-grid; place-content: center;
  background: var(--sigmaos-control-normal-fill);
  border-style: solid; border-width: var(--sigmaos-control-normal-border-width); border-color: var(--sigmaos-control-normal-border);
  border-radius: var(--sigmaos-radius-small); cursor: pointer; outline: none;
  transition: background-color var(--sigmaos-motion-fast), border-color var(--sigmaos-motion-fast);
}
:where(input[type="radio"]) { border-radius: 50%; }
:where(input:is([type="checkbox"], [type="radio"])):checked {
  background: var(--sigmaos-control-selected-fill); border-color: var(--sigmaos-control-selected-border);
}
:where(input:is([type="checkbox"], [type="radio"])):is(:hover, :focus-visible) {
  background: var(--sigmaos-control-hover-fill); border-color: var(--sigmaos-control-hover-border);
}
:where(input[type="checkbox"])::before {
  content: ""; font-family: var(--sigmaos-font-family); font-weight: bold; color: var(--sigmaos-accent);
  font-size: round(calc(${sp(16)} * 0.85), 1px); line-height: 1;
}
:where(input[type="checkbox"]):checked::before { content: "\\2713"; }
:where(input[type="checkbox"]):indeterminate::before { content: "\\2212"; }
:where(input[type="radio"])::before {
  content: ""; width: round(calc(${sp(16)} / 2), 1px); height: round(calc(${sp(16)} / 2), 1px); border-radius: 50%; background: transparent;
}
:where(input[type="radio"]):checked::before { background: var(--sigmaos-accent); }

/* Range: the kit's Slider. */
:where(input[type="range"]) {
  appearance: none; background: transparent; margin: 0; cursor: pointer; outline: none;
  height: max(${sp(22)}, calc(max(14px, round(calc(var(--sigmaos-space-control-height) * 0.38), 1px)) + var(--sigmaos-space-md)));
  --knob: max(14px, round(calc(var(--sigmaos-space-control-height) * 0.38), 1px));
  --track: max(4px, round(calc(var(--sigmaos-space-control-height) * 0.11), 1px));
}
:where(input[type="range"])::-webkit-slider-runnable-track {
  height: var(--track); border-radius: calc(var(--track) / 2); background: var(--sigmaos-control-selected-fill);
}
:where(input[type="range"])::-webkit-slider-thumb {
  appearance: none; box-sizing: border-box; width: var(--knob); height: var(--knob); border-radius: 50%;
  margin-top: calc((var(--track) - var(--knob)) / 2);
  background: var(--sigmaos-foreground); border: ${sp(2)} solid var(--sigmaos-popups-background);
  transition: transform 110ms;
}
:where(input[type="range"]):is(:hover, :focus-visible, :active)::-webkit-slider-thumb { transform: scale(1.15); }

/* Progress and meter: the kit's ProgressBar and Meter. */
:where(progress, meter) {
  appearance: none; box-sizing: border-box; vertical-align: middle;
  width: ${sp(160)}; height: var(--sigmaos-space-meter-thickness);
  border: 0; border-radius: var(--sigmaos-radius-small); background: var(--sigmaos-track); overflow: hidden;
}
:where(progress)::-webkit-progress-bar { background: var(--sigmaos-track); border-radius: var(--sigmaos-radius-small); }
:where(progress)::-webkit-progress-value { background: var(--sigmaos-accent); border-radius: var(--sigmaos-radius-small); }
:where(meter)::-webkit-meter-bar { background: var(--sigmaos-track); border: 0; border-radius: var(--sigmaos-radius-small); height: 100%; }
:where(meter)::-webkit-meter-optimum-value { background: var(--sigmaos-foreground); }
:where(meter)::-webkit-meter-suboptimum-value { background: var(--sigmaos-warning); }
:where(meter)::-webkit-meter-even-less-good-value { background: var(--sigmaos-urgent); }

/* Dialog: the kit's Dialog card on the scrim. */
:where(dialog) {
  box-sizing: border-box; max-width: min(calc(100vw - ${sp(32)}), ${sp(370)});
  padding: ${sp(18)};
  background: var(--sigmaos-background); color: var(--sigmaos-foreground);
  border: var(--sigmaos-control-normal-border-top) solid var(--sigmaos-menu-selected-text);
  border-radius: var(--sigmaos-radius); box-shadow: none;
}
:where(dialog)::backdrop { background: var(--sigmaos-scrim); }

/* Popovers: the popups surface. */
:where([popover]:not([class*="sigmaos"])) {
  background: var(--sigmaos-popups-background); color: var(--sigmaos-popups-text);
  border-style: solid; border-width: var(--sigmaos-control-normal-border-width); border-color: var(--sigmaos-popups-border-solid);
  border-radius: var(--sigmaos-radius); padding: var(--sigmaos-space-popup-padding);
}

/* Scrollbars: the kit's ScrollArea bar. */
:where(html) { scrollbar-color: var(--sigmaos-control-normal-border) transparent; scrollbar-width: thin; }
@supports not (scrollbar-color: red blue) {
  ::-webkit-scrollbar { width: var(--sigmaos-space-scrollbar-thickness); height: var(--sigmaos-space-scrollbar-thickness); }
  ::-webkit-scrollbar-track { background: var(--sigmaos-track); }
  ::-webkit-scrollbar-thumb { background: var(--sigmaos-control-normal-border); border-radius: var(--sigmaos-radius-small); }
}

:where(:disabled) { opacity: 0.5; cursor: default; }
:where(:focus-visible) { outline: none; }
}
`;

let sheet = null;

/** The restyle as a constructable stylesheet (created once). */
export function restyleSheet() {
  if (!sheet) {
    sheet = new CSSStyleSheet();
    sheet.replaceSync(restyleCss);
  }
  return sheet;
}
