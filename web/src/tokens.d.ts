/** A border token: a color, four widths (top, right, bottom, left) and an optional gradient. */
export interface SigmaOSBorder {
  color: string;
  widths: [number, number, number, number];
  gradient: { colors: string[]; angle: number } | null;
}

export interface SigmaOSControlState {
  fill: string;
  border?: SigmaOSBorder;
  text?: string;
}

export interface SigmaOSSurface {
  background: string;
  text: string;
  border: SigmaOSBorder;
  [extra: string]: string | SigmaOSBorder;
}

/** The canonical token JSON of spec/tokens.md, as the core resolves it. Colors are "#rrggbbaa". */
export interface SigmaOSTokens {
  schema: number;
  mode: "dark" | "light";
  palette: { foreground: string; background: string; accent: string; urgent: string; muted: string; success: string; warning: string };
  roles: { textDim: string; textFaint: string; track: string; scrim: string };
  radius: number;
  gapsOut: number;
  reduceMotion: boolean;
  font: {
    family: string; resolvedFamily?: string; baseSize: number;
    caption: number; bodySmall: number; body: number; subtitle: number; title: number; heading: number;
    display: number; displayLarge: number; iconSmall: number; icon: number; iconLarge: number;
  };
  spacing: { scale: number } & Record<string, number>;
  controls: { normal: SigmaOSControlState; hover: SigmaOSControlState; focus: SigmaOSControlState; selected: SigmaOSControlState; pressed: SigmaOSControlState; selection: SigmaOSControlState };
  surfaces: { popups: SigmaOSSurface; tooltip: SigmaOSSurface; menu: SigmaOSSurface; notifications: SigmaOSSurface; polkit: SigmaOSSurface };
  motion: { fast: number; press: number; theme: number; easeOut: [number, number, number, number]; ease: [number, number, number, number] };
}

/** What `sigmaos-theme --state` prints: one line now, one per change with --watch. */
export interface SigmaOSState {
  schema: number;
  revision: number;
  theme: string;
  iconTheme: string;
  language: string;
  tokens: SigmaOSTokens;
  strings: Record<string, string>;
}

/** Every --sigmaos-* custom property for a token set, and the names that hold colors (they fade). */
export function tokensToCss(tokens: SigmaOSTokens): { props: Record<string, string>; colors: string[] };
/** The same as a rule: `:root { color-scheme: dark; --sigmaos-…: …; }`. */
export function tokensToCssText(tokens: SigmaOSTokens, selector?: string): string;
/** A border token's gradient as CSS, or "none". */
export function borderGradient(border: SigmaOSBorder): string;
