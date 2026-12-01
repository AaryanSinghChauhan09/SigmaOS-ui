"""SigmaOS UI for Textual: the live SigmaOS theme on a Textual app, followed without a restart,
and the kit's components as Textual widgets drawn on the cell grid the way spec/terminal.md maps
them.

    from sigmaos_textual import SigmaOSApp, SigmaOSThemeChanged
    from sigmaos_textual.widgets import Card, Toggle

    class Settings(SigmaOSApp):
        def compose(self):
            with Card("Network"):
                yield Toggle("Wi-Fi", "Connected to Basecamp", True)

        def on_sigmaos_theme_changed(self, event: SigmaOSThemeChanged) -> None:
            ...  # the changed hook: event.tokens, event.revision
"""

from .app import Kit, SigmaOSApp, SigmaOSThemeChanged, follow, kit_of
from .cells.base import Tone
from .color import Rgba
from .depth import Depth
from .theme import Theme
from .tokens import Tokens

__all__ = ["Depth", "Kit", "SigmaOSApp", "SigmaOSThemeChanged", "Rgba", "Theme", "Tokens", "Tone", "follow", "kit_of"]
