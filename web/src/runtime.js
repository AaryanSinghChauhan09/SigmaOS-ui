// Puts the core's tokens into the page: the custom properties of tokens.js on :root (in a
// stylesheet layer of their own, so the page's own CSS can still override them), their colors
// registered with @property so a theme switch fades them (spec/following.md), and the transport
// that delivers them (the Electron preload, a harness, Server-Sent Events, or a snapshot).

import { createSigmaOS } from "./api.js";
import { tokensToCss } from "./tokens.js";

const registered = new Set();
const sheets = { tokens: null };
let api = null;
let lastColors = [];

const reducedByMedia = () =>
  typeof matchMedia === "function" && matchMedia("(prefers-reduced-motion: reduce)").matches;

function register(colors) {
  if (typeof CSS === "undefined" || !CSS.registerProperty) return;
  for (const name of colors) {
    if (registered.has(name)) continue;
    registered.add(name);
    try {
      CSS.registerProperty({ name, syntax: "<color>", inherits: true, initialValue: "transparent" });
    } catch {
      // Registered already (another copy of the kit): the transition still works.
    }
  }
}

function adopt(sheet) {
  if (!document.adoptedStyleSheets.includes(sheet)) {
    document.adoptedStyleSheets = [...document.adoptedStyleSheets, sheet];
  }
}

// Line heights as Qt lays text out (a Text's height is ceil(size × (ascent + descent)), where
// Chromium's line-height: normal rounds ascent and descent apart, a pixel short at most sizes), from
// the resolved font's own metrics. Measured once per family; the sizes are the core's.
const metrics = new Map();
function fontRatio(family) {
  if (metrics.has(family)) return metrics.get(family);
  let ratio = 0;
  try {
    const c = document.createElement("canvas").getContext("2d");
    c.font = `1000px ${family}`;
    const m = c.measureText("Ag");
    ratio = (m.fontBoundingBoxAscent + m.fontBoundingBoxDescent) / 1000;
  } catch {
    ratio = 0;
  }
  if (ratio > 0) metrics.set(family, ratio);
  return ratio;
}

function lineHeights(props) {
  const ratio = fontRatio(props["--sigmaos-font-family"]);
  if (!ratio) return [];
  const out = [];
  for (const [k, v] of Object.entries(props)) {
    const m = /^--sigmaos-font-(.+)$/.exec(k);
    if (!m || m[1] === "family" || m[1] === "base-size" || !v.endsWith("px")) continue;
    out.push(`--sigmaos-line-${m[1]}: ${Math.ceil(parseFloat(v) * ratio - 1e-6)}px;`);
  }
  return out;
}

/** The tokens' rule: every custom property on :root, and the theme-switch fade on its colors. */
function tokenRule(tokens) {
  const { props, colors } = tokensToCss(tokens);
  register(colors);
  lastColors = colors;
  const decls = [...Object.entries(props).map(([k, v]) => `${k}: ${v};`), ...lineHeights(props)].join("\n    ");
  return `@layer sigmaos.tokens {
  :root {
    color-scheme: ${tokens.mode === "light" ? "light" : "dark"};
    ${decls}
  }
  :root[data-sigmaos-fade] {
    transition-property: ${colors.join(", ")};
    transition-duration: var(--sigmaos-motion-theme);
    transition-timing-function: var(--sigmaos-ease);
  }
}`;
}

/** Apply one state: the first one (and any with reduced motion) lands at once; a change fades. */
export function applyState(state, isChange) {
  const tokens = state.tokens;
  const root = document.documentElement;
  if (!sheets.tokens) sheets.tokens = new CSSStyleSheet();
  const fade = !!isChange && !tokens.reduceMotion && !reducedByMedia();
  // The attribute and the new values land in the same style update, so the transition (or its
  // absence, which also stops a fade in progress) applies to exactly this change.
  root.toggleAttribute("data-sigmaos-fade", fade);
  root.toggleAttribute("data-sigmaos-reduce-motion", !!tokens.reduceMotion);
  root.dataset.sigmaosMode = tokens.mode === "light" ? "light" : "dark";
  sheets.tokens.replaceSync(tokenRule(tokens));
  adopt(sheets.tokens);
}

/** Whether a theme-switch fade is running now. */
export function fading() {
  const set = new Set(lastColors);
  return document.documentElement
    .getAnimations()
    .some((a) => typeof CSSTransition !== "undefined" && a instanceof CSSTransition && set.has(a.transitionProperty));
}

function fromBridge(bridge) {
  const o = createSigmaOS();
  if (bridge.icons) o._setIcons((size, names) => bridge.icons(size, names));
  o._push(bridge.initial || (bridge.state && bridge.state()));
  if (bridge.subscribe) bridge.subscribe((s) => o._push(s));
  return o;
}

/** The page's `sigmaos`, connected to whatever delivers the state, and applying it. */
export function sigmaosApi() {
  if (api) return api;
  const g = globalThis;
  if (g.sigmaos && typeof g.sigmaos._onBeforeChange === "function") {
    api = g.sigmaos; // the Electron preload's, or tauri-plugin-sigmaos's initialization script
  } else if (g.sigmaosBridge) {
    api = fromBridge(g.sigmaosBridge); // a harness (the gallery, tests) or another shell
  } else {
    api = createSigmaOS();
  }
  api._onBeforeChange((state, isChange) => applyState(state, isChange));
  if (api.state) applyState(api.state, false);
  if (!g.sigmaos) {
    try {
      Object.defineProperty(g, "sigmaos", { value: api, configurable: true });
    } catch {
      // A page that defined its own `sigmaos`: import { sigmaos } instead.
    }
  }
  if (!api.state) autoConnect(api);
  return api;
}

/** Feed a state yourself: a snapshot (`sigmaos-theme --state`), or each state of a transport of
 *  your own. The first is the initial load; each later one that differs is a change. */
export function setSigmaOSState(state) {
  return sigmaosApi()._push(typeof state === "string" ? JSON.parse(state) : state);
}

/** Follow the dev helper's Server-Sent Events (web/dev/serve.js): the plain-browser fallback. */
export function connectSigmaOS(url = "/sigmaos/events") {
  const o = sigmaosApi();
  const base = new URL(url, location.href);
  o._setIcons(async (size, names) => {
    const u = new URL("icons", base.href.replace(/[^/]*$/, ""));
    u.searchParams.set("size", String(size));
    u.searchParams.set("names", names.join(","));
    const r = await fetch(u);
    return r.ok ? r.json() : {};
  });
  const events = new EventSource(base.href);
  events.onmessage = (e) => o._push(JSON.parse(e.data));
  return () => events.close();
}

function autoConnect(o) {
  if (typeof document === "undefined") return;
  // A snapshot in the page: <script type="application/json" id="sigmaos-state">{…}</script>
  const snap = document.getElementById("sigmaos-state");
  if (snap && snap.textContent.trim()) {
    o._push(JSON.parse(snap.textContent));
    return;
  }
  // The dev helper: <meta name="sigmaos-events" content="/sigmaos/events">
  const meta = document.querySelector('meta[name="sigmaos-events"]');
  if (meta) connectSigmaOS(meta.content || "/sigmaos/events");
}
