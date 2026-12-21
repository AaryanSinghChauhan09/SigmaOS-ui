# Changelog

## Unreleased

### Added

- Add CONTRIBUTING.md (2026-12-02, `b2498d1`)
- Add SECURITY.md (2026-12-02, `e85fb95`)
- Add docs directory (2026-12-02, `2975f2c`)
- Add CHANGELOG.md (2026-12-02, `d54f9dc`)
- Add Wiki documentation links to README (2026-11-24, `a5ca9db`)
- Add AGENTS.md and COMPONENT.tomL (2026-11-23, `8d13ad8`)
- Add DialogScreen: the kit's Dialog as a Textual modal, its scrim composited on the screen under it (2026-11-09, `513cbda`)
- Add the Textual example, built and snapped by bin/test-examples (2026-11-09, `e230bc6`)
- Add the Textual live-switch test (2026-11-09, `ef6a873`)
- Add the composed section to the Textual gallery (2026-11-09, `012a23d`)
- Add data and editing to the Textual binding: tables, trees, split views, calendars, the timeline, the color picker (2026-11-09, `3075024`)
- Add lists and search to the Textual binding: list rows, scroll areas, avatars, tiles, the search list (2026-11-09, `397ec98`)
- Add the rest of the controls and forms to the Textual binding: fields, dropdowns, sliders, checks, setting rows, multiselect (2026-11-09, `88fe104`)
- Add feedback to the Textual binding: meters, progress, spinners, empty states, banners, toasts (2026-11-09, `630f504`)
- Add surfaces and navigation to the Textual binding: cards, panes, menus, tabs, toolbars (2026-11-09, `5b633f5`)

### Changed

- Align Cargo.toml license with GPL-3.0-or-later LICENSE (2026-12-02, `e2c4b60`)
- tools-sigmaos v2.1: dual manifest dep parsing + check command (2026-11-24, `f4733a4`)
- Upgrade tools-sigmaos.sh to v2 with interconnect commands (2026-11-24, `b8b6e1d`)
- SigmaOS fork branding (2026-11-23, `3c1776a`)
- Zoom a review screenshot on click: fit to 8×, drag to pan, step with the arrow keys (2026-11-09, `35bf95c`)
- Let Textual's modal DialogScreen move its selection with Tab, as Ratatui's and Bubble Tea's Dialog keys do (2026-11-09, `c3297e8`)
- Let a click on the PasswordField's eye reveal it in Ratatui and Bubble Tea, as Textual does (2026-11-09, `42d7218`)
- Walk the composed section's networks before its search list, as Qt does, and let Tab always walk the terminal galleries' controls (2026-11-09, `8bbb8ee`)
- Record a ListRow's own hit before its parts, so a click on the action reaches it, in all three terminal bindings (2026-11-09, `e8b8f69`)
- Draw the PasswordField's caret while focused in Ratatui and Bubble Tea, as Textual does, and test it in all three (2026-11-09, `2320de2`)
- Draw the Scrubber's knob plain under the cursor in all three terminal bindings, as the Slider's (2026-11-09, `56f741d`)
- Put a Dialog's body a blank row under what precedes it, spec it, and test it in all three terminal bindings (2026-11-09, `feb616a`)
- Spec the MultiSelect search row's focus fill as open with no row highlighted, as Ratatui draws it (2026-11-09, `747c728`)
- Say two columns before the SearchList pane in the Go and Python docs (2026-11-09, `8a3c272`)
- Spec the SearchList detail pane two blank columns after its rule, as Ratatui draws it (2026-11-09, `b379352`)
