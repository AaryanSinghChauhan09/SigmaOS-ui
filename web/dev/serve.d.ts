import type { IncomingMessage, Server, ServerResponse } from "node:http";

/** A handler for /sigmaos/events, /sigmaos/state, /sigmaos/icons and /sigmaos/icon/*; false for any other URL. */
export function sigmaosHandler(options?: { env?: NodeJS.ProcessEnv; bin?: string }): ((req: IncomingMessage, res: ServerResponse) => boolean) & { stop(): void };

/** Serve `root` and the /sigmaos/* routes on 127.0.0.1. */
export function serve(options?: { root?: string; port?: number; host?: string; env?: NodeJS.ProcessEnv }): Promise<{ server: Server; port: number; url: string; stop(): void }>;
