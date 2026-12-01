import type { SigmaOSState, SigmaOSTokens } from "./tokens.js";
export type { SigmaOSBorder, SigmaOSState, SigmaOSTokens } from "./tokens.js";
export { tokensToCss, tokensToCssText, borderGradient } from "./tokens.js";
export * from "./elements/index.js";

/** The renderer's view of the theme (also `window.sigmaos`). */
export interface SigmaOS {
  /** The whole state, or null before the first arrives (a page with no transport yet). */
  readonly state: SigmaOSState | null;
  /** The canonical tokens: `sigmaos.tokens.palette.background` is "#1a1b26ff". */
  readonly tokens: SigmaOSTokens | null;
  /** 0 for the tokens the page started with, plus one per change since. */
  readonly revision: number;
  readonly theme: string;
  readonly iconTheme: string;
  readonly language: string;
  /** Every color in the theme's colors.toml by its key (`red`, `bright_blue`, …), as `#rrggbbaa`. */
  readonly colors: Record<string, string>;
  readonly strings: Record<string, string>;
  /** One of the kit's strings in the display language, %1… filled in. */
  string(key: string, fallback?: string, ...args: unknown[]): string;
  /** The changed hook: once per real change, after the new CSS variables are in effect, never for
   *  the initial load. Returns an unsubscribe. */
  onChange(cb: (tokens: SigmaOSTokens, state: SigmaOSState) => void): () => void;
  /** Icon names to URLs (data: or served) by the core's lookup, null when none. */
  icons(size: number, names: string[]): Promise<Record<string, string | null>>;
  icon(name: string, size?: number): Promise<string | null>;
}

export const sigmaos: SigmaOS;

/** Feed a state yourself (a snapshot, or each state of your own transport). True when it was a change. */
export function setSigmaOSState(state: SigmaOSState | string): boolean;
/** Follow the dev helper's Server-Sent Events (web/dev/serve.js). Returns a function that stops. */
export function connectSigmaOS(url?: string): () => void;
/** Apply a state to the page's CSS yourself (what the transports do). */
export function applyState(state: SigmaOSState, isChange: boolean): void;
/** Whether a theme-switch fade is running. */
export function fading(): boolean;
/** Define every <sigmaos-*> element (importing the package does it). */
export function defineElements(): void;

declare global {
  interface Window {
    sigmaos: SigmaOS;
  }
}
