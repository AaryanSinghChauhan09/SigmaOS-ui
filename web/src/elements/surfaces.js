// Surfaces and the words on them (spec/components.md, spec/components/surfaces.md): Card,
// SectionHeader, Separator, MenuRow, Tooltip, ConfirmDialog, Pane, Heading. As Qt draws them:
// qt/qml/SigmaOS/Ui/{Card,PanelSectionHeader,PanelSeparator,PopupMenuRow,Tooltip,ConfirmDialog,Pane,Heading}.qml.

import { SigmaOSElement, readingKey, surfaceBorder } from "./base.js";
import { LOOK_CSS, alpha, space } from "./looks.js";
import { isOpen, place } from "./popup.js";

// ---------------------------------------------------------------------------------------------
// SectionHeader: a caption, bold, textDim.

export class SectionHeader extends SigmaOSElement {
  static props = { text: ["string", ""] };
  static css = `
:host { display: block; color: var(--sigmaos-text-dim); font-size: var(--sigmaos-font-caption); line-height: var(--sigmaos-line-caption, normal); font-weight: bold;
  padding-top: round(up, calc(var(--sigmaos-font-caption) * 0.15), 1px); white-space: pre; }`;
  setup() {
    this.shadowRoot.innerHTML = `<span id="t"></span><slot></slot>`;
    this.setAttribute("role", "heading");
    this.setAttribute("aria-level", "3");
  }
  update() {
    this.$("#t").textContent = this.text;
  }
}

// ---------------------------------------------------------------------------------------------
// Separator: 1 px of foreground at 12% (the track role).

export class Separator extends SigmaOSElement {
  static props = { vertical: ["bool"] };
  static css = `
:host { display: block; height: 1px; min-height: 1px; background: var(--sigmaos-track); align-self: stretch; flex: none; }
:host([vertical]) { width: 1px; height: auto; min-height: 0; }`;
  setup() {
    this.setAttribute("role", "separator");
  }
}

// ---------------------------------------------------------------------------------------------
// Card: the popups surface panels and flyouts are drawn on.

export class Card extends SigmaOSElement {
  static props = { title: ["string", ""] };
  static css = `
:host {
  display: flex; flex-direction: column; gap: var(--sigmaos-space-panel-gap);
  position: relative; box-sizing: border-box;
  background: var(--sigmaos-popups-background); color: var(--sigmaos-popups-text);
  ${surfaceBorder("popups")}
  border-radius: var(--sigmaos-radius);
  padding: var(--sigmaos-space-panel-padding);
}
sigmaos-section-header:not([text]), sigmaos-section-header[text=""] { display: none; }
.body { display: flex; flex-direction: column; align-items: stretch; gap: var(--sigmaos-space-panel-gap); }
`;
  setup() {
    this.shadowRoot.innerHTML = `<div class="gradient-ring"></div><sigmaos-section-header></sigmaos-section-header><div class="body"><slot></slot></div>`;
  }
  update() {
    this.$("sigmaos-section-header").setAttribute("text", this.title);
  }
}

// ---------------------------------------------------------------------------------------------
// MenuRow (Qt's PopupMenuRow): a list/menu row; accent check when checked, hover fill when highlighted.

export class MenuRow extends SigmaOSElement {
  static props = { text: ["string", ""], checked: ["bool"], highlighted: ["bool"] };
  static css = `
:host {
  display: flex; align-items: center; justify-content: space-between; align-self: stretch;
  height: var(--sigmaos-space-popup-row-height); padding: 0 var(--sigmaos-space-control-padding-x);
  border-radius: var(--sigmaos-radius); cursor: pointer; outline: none;
  color: var(--sigmaos-popups-text); font-size: var(--sigmaos-font-body); line-height: var(--sigmaos-line-body, normal);
}
:host(:hover), :host([highlighted]), :host(:focus-visible) { background: var(--sigmaos-control-hover-fill); }
.t { white-space: pre; overflow: hidden; text-overflow: ellipsis; }
.check { color: var(--sigmaos-accent); }
:host(:not([checked])) .check { display: none; }
`;
  setup() {
    this.shadowRoot.innerHTML = `<span class="t"></span><span class="check">✓</span>`;
    this.setAttribute("role", "menuitemcheckbox");
    if (!this.hasAttribute("tabindex")) this.tabIndex = -1;
    this.addEventListener("click", () => this.emit("trigger"));
    this.addEventListener("keydown", (e) => {
      if (e.key === "Enter" || e.key === " ") {
        e.preventDefault();
        this.click();
      }
    });
  }
  update() {
    this.$(".t").textContent = this.text;
    this.setAttribute("aria-checked", String(this.checked));
  }
}

// ---------------------------------------------------------------------------------------------
// Tooltip: the tooltip surface, bodySmall, with an optional shortcut (a KeyCombo). `held` draws it
// in place (a still, an onboarding hint); otherwise it shows over its parent element on hover or
// keyboard focus, after 400 ms, centered above it.

export class Tooltip extends SigmaOSElement {
  static props = { text: ["string", ""], shortcut: ["string", ""], held: ["bool"] };
  static css = `
:host { display: none; }
:host([held]) { display: inline-flex; }
.tip {
  position: relative; box-sizing: border-box; display: inline-flex; align-items: center; gap: var(--sigmaos-space-control-gap);
  background: var(--sigmaos-tooltip-background); color: var(--sigmaos-tooltip-text);
  ${surfaceBorder("tooltip")}
  border-radius: var(--sigmaos-radius);
  padding: var(--sigmaos-space-control-padding-y) var(--sigmaos-space-control-padding-x);
  font-family: var(--sigmaos-font-family); font-size: var(--sigmaos-font-body-small); line-height: var(--sigmaos-line-body-small, normal); white-space: pre;
}
.tip[popover] { position: fixed; inset: auto; margin: 0; pointer-events: none; opacity: 1; transition: opacity var(--sigmaos-motion-fast); }
.tip[popover]:not(:popover-open) { display: none; }
sigmaos-key-combo:not([keys]), sigmaos-key-combo[keys=""] { display: none; }
`;
  setup() {
    this.shadowRoot.innerHTML = `<div class="tip" role="tooltip"><div class="gradient-ring"></div><span class="t"></span><sigmaos-key-combo></sigmaos-key-combo></div>`;
    this._anchor = null;
    this._timer = 0;
    this._show = () => {
      if (this.held) return;
      clearTimeout(this._timer);
      this._timer = setTimeout(() => this.open(), 400);
    };
    this._hide = () => {
      clearTimeout(this._timer);
      this.close();
    };
  }
  connectedCallback() {
    super.connectedCallback();
    const a = this.parentElement || (this.getRootNode() && this.getRootNode().host);
    if (a && a !== this._anchor) {
      this._anchor = a;
      a.addEventListener("pointerenter", this._show);
      a.addEventListener("pointerleave", this._hide);
      a.addEventListener("focusin", this._show);
      a.addEventListener("focusout", this._hide);
      a.addEventListener("pointerdown", this._hide);
    }
  }
  disconnectedCallback() {
    super.disconnectedCallback();
    const a = this._anchor;
    if (a) {
      a.removeEventListener("pointerenter", this._show);
      a.removeEventListener("pointerleave", this._hide);
      a.removeEventListener("focusin", this._show);
      a.removeEventListener("focusout", this._hide);
      a.removeEventListener("pointerdown", this._hide);
    }
    this._anchor = null;
  }
  open() {
    const tip = this.$(".tip");
    if (this.held || !this._anchor) return;
    this.style.display = "contents";
    tip.popover = "manual";
    tip.showPopover();
    place(tip, this._anchor, { side: "above", align: "center", gap: Number.parseFloat(getComputedStyle(this).getPropertyValue("--sigmaos-space-sm")) || 4 });
  }
  close() {
    const tip = this.$(".tip");
    if (tip.popover && isOpen(tip)) tip.hidePopover();
    this.style.display = "";
  }
  update() {
    this.$(".t").textContent = this.text;
    const kc = this.$("sigmaos-key-combo");
    if (this.shortcut) kc.setAttribute("keys", this.shortcut);
    else kc.removeAttribute("keys");
    if (this.held) {
      const tip = this.$(".tip");
      if (tip.popover) {
        if (isOpen(tip)) tip.hidePopover();
        tip.removeAttribute("popover");
      }
    }
  }
}

// ---------------------------------------------------------------------------------------------
// Dialog and ConfirmDialog: a modal card on the scrim. ConfirmDialog is the Dialog with no title,
// the message at `title` size and a destructive Confirm (Qt's ConfirmDialog draws the same card).

export const DIALOG_CSS = `
:host { position: absolute; inset: 0; display: none; z-index: 10; outline: none; }
:host([open]) { display: block; }
.scrim { position: absolute; inset: 0; background: var(--sigmaos-scrim); }
.card {
  position: absolute; left: 50%; top: 50%; transform: translate(-50%, -50%);
  width: min(calc(100% - ${space(32)}), ${space(370)});
  box-sizing: border-box; padding: ${space(18)};
  background: var(--sigmaos-background); color: var(--sigmaos-foreground);
  border: var(--sigmaos-control-normal-border-top) solid var(--sigmaos-menu-selected-text);
  border-radius: var(--sigmaos-radius);
  display: flex; flex-direction: column;
}
.title { font-size: var(--sigmaos-font-title); line-height: var(--sigmaos-line-title, normal); font-weight: bold; }
.message { font-size: var(--sigmaos-font-body); line-height: var(--sigmaos-line-body, normal); overflow-wrap: anywhere; white-space: pre-wrap; }
.title:empty, .message:empty { display: none; }
.lines { display: flex; flex-direction: column; gap: ${space(10)}; }
.buttons { display: flex; justify-content: flex-end; gap: ${space(10)}; margin-top: ${space(20)}; }
.btn {
  width: ${space(88)}; height: ${space(34)}; box-sizing: border-box; display: flex; align-items: center; justify-content: center;
  border: var(--sigmaos-control-normal-border-top) solid ${alpha("var(--sigmaos-foreground)", 0.38)};
  background: transparent; color: var(--sigmaos-foreground); cursor: pointer;
  font-size: var(--sigmaos-font-caption); line-height: var(--sigmaos-line-caption, normal); white-space: pre; user-select: none; -webkit-user-select: none;
}
.btn.sel { background: var(--sigmaos-menu-selected-background); border-color: var(--sigmaos-menu-selected-text); color: var(--sigmaos-menu-selected-text); }
.btn.destructive { border-color: ${alpha("var(--sigmaos-urgent)", 0.56)}; }
.btn.destructive.sel { background: ${alpha("var(--sigmaos-urgent)", 0.22)}; border-color: var(--sigmaos-urgent); color: var(--sigmaos-urgent); }
`;

export class Dialog extends SigmaOSElement {
  static props = {
    open: ["bool"],
    title: ["string", ""],
    message: ["string", ""],
    secondaryText: ["string", ""],
    primaryText: ["string", ""],
    destructive: ["bool"],
    selectedIndex: ["number", 1],
  };
  static css = DIALOG_CSS;
  setup() {
    this.shadowRoot.innerHTML = `<div class="scrim"></div><div class="card" role="dialog" aria-modal="true"><div class="lines"><div class="title"></div><div class="message"></div><slot></slot></div><div class="buttons"><div class="btn" data-i="0"></div><div class="btn" data-i="1"></div></div></div>`;
    if (!this.hasAttribute("tabindex")) this.tabIndex = -1;
    this.$(".scrim").addEventListener("click", () => this.reject());
    for (const b of this.shadowRoot.querySelectorAll(".btn")) {
      b.addEventListener("pointerenter", () => (this.selectedIndex = Number(b.dataset.i)));
      b.addEventListener("click", () => (b.dataset.i === "0" ? this.reject() : this.accept()));
    }
    this.addEventListener("keydown", (e) => {
      if (this.handleKey(e)) {
        e.preventDefault();
        e.stopPropagation();
      }
    });
  }
  /** The dialog's keys (Qt's handleKey): Escape rejects, Return takes the selected button,
   *  Left/Right/h/l/Tab move the selection. True when it used the key. */
  handleKey(e) {
    if (!this.open) return false;
    const k = readingKey(e, true);
    if (e.key === "Escape") this.reject();
    else if (k === "ArrowLeft" || k === "ArrowRight" || e.key === "Tab") this.selectedIndex = this.selectedIndex === 0 ? 1 : 0;
    else if (e.key === "Enter") this.selectedIndex === 0 ? this.reject() : this.accept();
    else return false;
    return true;
  }
  reject() {
    this.emit("reject");
    this.emit("cancel");
  }
  accept() {
    this.emit("accept");
    this.emit("confirm");
  }
  labels() {
    return [this.secondaryText || this.t("common.cancel", "Cancel"), this.primaryText || this.t("common.confirm", "Confirm")];
  }
  update() {
    this.$(".title").textContent = this.title;
    this.$(".message").textContent = this.message;
    const [a, b] = this.labels();
    const btns = this.shadowRoot.querySelectorAll(".btn");
    btns[0].textContent = a;
    btns[1].textContent = b;
    btns.forEach((el, i) => el.classList.toggle("sel", i === this.selectedIndex));
    btns[1].classList.toggle("destructive", this.destructive);
    if (this.open && !this._wasOpen) queueMicrotask(() => this.isConnected && this.open && !this.hasAttribute("data-no-autofocus") && this.focus({ preventScroll: true }));
    this._wasOpen = this.open;
  }
}

export class ConfirmDialog extends Dialog {
  static props = {
    open: ["bool"],
    message: ["string", ""],
    cancelText: ["string", ""],
    confirmText: ["string", ""],
    selectedIndex: ["number", 1],
  };
  static css = `${DIALOG_CSS}
.scrim { background: ${alpha("var(--sigmaos-background)", 0.7)}; }
.message { font-size: var(--sigmaos-font-title); line-height: var(--sigmaos-line-title, normal); }
.buttons { margin-top: ${space(20)}; }
.btn { border-radius: 0; }
`;
  get destructive() {
    return true;
  }
  get title() {
    return "";
  }
  labels() {
    return [this.cancelText || this.t("common.cancel", "Cancel"), this.confirmText || this.t("common.confirm", "Confirm")];
  }
}

// ---------------------------------------------------------------------------------------------
// Heading: a bold title at a font token's size, an optional textDim subtitle, a trailing slot.

const LEVELS = {
  title: ["title", "body-small"],
  heading: ["heading", "body"],
  display: ["display", "subtitle"],
};

export class Heading extends SigmaOSElement {
  static props = { text: ["string", ""], subtitle: ["string", ""], level: ["string", "title"], centered: ["bool"] };
  static css = `
:host { display: flex; align-items: center; gap: var(--sigmaos-space-control-gap); min-width: 0; }
.lines { flex: 1; min-width: 0; display: flex; flex-direction: column; gap: var(--sigmaos-space-xxs); }
.t { font-size: var(--size-t); line-height: var(--line-t, normal); font-weight: bold; white-space: pre; overflow: hidden; text-overflow: ellipsis; color: var(--sigmaos-foreground); }
.s { font-size: var(--size-s); line-height: var(--line-s, normal); white-space: pre; overflow: hidden; text-overflow: ellipsis; color: var(--sigmaos-text-dim); }
.s:empty { display: none; }
:host([centered]) .t, :host([centered]) .s { text-align: center; }
.trailing { display: flex; align-items: center; gap: var(--sigmaos-space-xxs); }
.trailing.empty { display: none; }
`;
  setup() {
    this.shadowRoot.innerHTML = `<div class="lines"><div class="t" part="title"></div><div class="s" part="subtitle"></div></div><div class="trailing"><slot></slot></div>`;
    this.setAttribute("role", "heading");
    const slot = this.$("slot");
    const sync = () => this.$(".trailing").classList.toggle("empty", !slot.assignedElements().length);
    slot.addEventListener("slotchange", sync);
    sync();
  }
  update() {
    const [t, s] = LEVELS[this.level] || LEVELS.title;
    this.style.setProperty("--size-t", `var(--sigmaos-font-${t})`);
    this.style.setProperty("--size-s", `var(--sigmaos-font-${s})`);
    this.style.setProperty("--line-t", `var(--sigmaos-line-${t}, normal)`);
    this.style.setProperty("--line-s", `var(--sigmaos-line-${s}, normal)`);
    this.$(".t").textContent = this.text;
    this.$(".s").textContent = this.subtitle;
    this.setAttribute("aria-level", this.level === "display" ? "1" : this.level === "heading" ? "2" : "3");
  }
}

// ---------------------------------------------------------------------------------------------
// Pane: a flat surface inside a window: padding, an optional Heading with actions (slot="actions"),
// children in a column; plain, divided (a hairline track rule on one side) or bordered.

export class Pane extends SigmaOSElement {
  static props = { title: ["string", ""], subtitle: ["string", ""], divider: ["string", ""], bordered: ["bool"] };
  static css = `${LOOK_CSS}
:host { display: block; position: relative; box-sizing: border-box; }
.box {
  --rule: var(--sigmaos-space-hairline);
  position: relative; display: flex; flex-direction: column; gap: var(--sigmaos-space-panel-gap);
  padding: calc(var(--sigmaos-space-panel-padding) + var(--rt-x, 0px)) calc(var(--sigmaos-space-panel-padding) + var(--rr-x, 0px))
           calc(var(--sigmaos-space-panel-padding) + var(--rb-x, 0px)) calc(var(--sigmaos-space-panel-padding) + var(--rl-x, 0px));
  border-radius: 0; height: 100%;
}
:host([bordered]) .box { border-radius: var(--sigmaos-radius); }
:host([divider="left"]) .box { --rl-x: var(--rule); }
:host([divider="right"]) .box { --rr-x: var(--rule); }
:host([divider="top"]) .box { --rt-x: var(--rule); }
:host([divider="bottom"]) .box { --rb-x: var(--rule); }
.rule { position: absolute; background: var(--sigmaos-track); display: none; }
:host([divider="left"]) .rule { display: block; left: calc(-1 * var(--bl)); top: calc(-1 * var(--bt)); bottom: calc(-1 * var(--bb)); width: var(--rule); }
:host([divider="right"]) .rule { display: block; right: calc(-1 * var(--br)); top: calc(-1 * var(--bt)); bottom: calc(-1 * var(--bb)); width: var(--rule); }
:host([divider="top"]) .rule { display: block; top: calc(-1 * var(--bt)); left: calc(-1 * var(--bl)); right: calc(-1 * var(--br)); height: var(--rule); }
:host([divider="bottom"]) .rule { display: block; bottom: calc(-1 * var(--bb)); left: calc(-1 * var(--bl)); right: calc(-1 * var(--br)); height: var(--rule); }
sigmaos-heading.none { display: none; }
.body { display: flex; flex-direction: column; align-items: stretch; gap: var(--sigmaos-space-panel-gap); }
`;
  setup() {
    this.shadowRoot.innerHTML = `<div class="box"><div class="rule"></div><sigmaos-heading><slot name="actions"></slot></sigmaos-heading><div class="body"><slot></slot></div></div>`;
  }
  update() {
    const box = this.$(".box");
    box.dataset.fill = this.bordered ? "normal" : "none";
    box.dataset.border = this.bordered ? "normal" : "none";
    const h = this.$("sigmaos-heading");
    h.setAttribute("text", this.title);
    h.setAttribute("subtitle", this.subtitle);
    h.classList.toggle("none", !this.title);
  }
}

export const elements = {
  "sigmaos-section-header": SectionHeader,
  "sigmaos-separator": Separator,
  "sigmaos-card": Card,
  "sigmaos-menu-row": MenuRow,
  "sigmaos-tooltip": Tooltip,
  "sigmaos-dialog": Dialog,
  "sigmaos-confirm-dialog": ConfirmDialog,
  "sigmaos-heading": Heading,
  "sigmaos-pane": Pane,
};
