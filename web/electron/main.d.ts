import type { SigmaOSState, SigmaOSTokens } from "../src/tokens.js";

export interface FollowSigmaOSOptions {
  /** The sigmaos-theme CLI (default: $SIGMAOS_THEME_BIN, then PATH, then this checkout's build). */
  bin?: string;
  /** Its environment (default process.env, so SIGMAOS_UI_* overrides apply). */
  env?: NodeJS.ProcessEnv;
  /** How icon lookups answer the renderer: data: URLs (default), file: URLs or plain paths. */
  icons?: "data" | "file" | "path";
  /** Set every window's background to the theme's (default true). */
  windowBackground?: boolean;
  /** Set nativeTheme.themeSource to the theme's mode (default true). */
  nativeTheme?: boolean;
}

export interface SigmaOSFollower {
  readonly state: SigmaOSState;
  readonly tokens: SigmaOSTokens;
  /** 0, plus one per change. */
  readonly revision: number;
  /** The main process's changed hook: once per change. Returns an unsubscribe. */
  onChange(cb: (tokens: SigmaOSTokens, state: SigmaOSState) => void): () => void;
  stop(): void;
}

/** Follow the SigmaOS theme for every window (one call, in main). Idempotent. */
export function followSigmaOS(options?: FollowSigmaOSOptions): SigmaOSFollower;
/** The preload's path, for `webPreferences.preload`. */
export const sigmaosPreload: string;
