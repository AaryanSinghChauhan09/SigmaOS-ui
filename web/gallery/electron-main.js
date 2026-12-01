// The gallery as an Electron app following the desktop: sigmaos-web-gallery with no arguments
// (bin/review --live). It is also the smallest complete Electron adoption: one call in main, the
// preload, and `import "@sigmaos/ui"` in the page.

import { app, BrowserWindow } from "electron";
import { followSigmaOS, sigmaosPreload } from "../electron/main.js";

followSigmaOS();

app.whenReady().then(() => {
  const win = new BrowserWindow({
    title: "SigmaOS UI · Web",
    width: 760,
    height: 900,
    webPreferences: { preload: sigmaosPreload, contextIsolation: true, sandbox: true, nodeIntegration: false },
  });
  win.setMenuBarVisibility(false);
  win.loadFile(new URL("./index.html", import.meta.url).pathname);
});

app.on("window-all-closed", () => app.quit());
