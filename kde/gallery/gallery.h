#pragma once

// The gallery's sections (spec/gallery.md): each builds its specimens into `body`, a Column
// xxl apart, under the section header the gallery draws. One file per section in sections/.

#include <SigmaOS/Widgets.h>
#include <QPainter>
#include <functional>

namespace Gallery {

using Build = void (*)(SigmaOS::Column *body, QWidget *parent);

struct Section {
  const char *name;
  const char *title;
  Build build;
};

// Every registered section, in spec/gallery.md's order (main.cpp has the order). A section file
// registers itself: `static Gallery::Register reg("buttons", "Buttons", build);`
QList<Section> sections();

struct Register {
  Register(const char *name, const char *title, Build build);
};

// A row of specimens `spacing` apart, added to `into`.
SigmaOS::Row *row(SigmaOS::BoxLayout *into, QWidget *parent, int spacing, Qt::Alignment align = {});
// A nested column.
SigmaOS::Column *column(SigmaOS::BoxLayout *into, QWidget *parent, int spacing, Qt::Alignment align = {});
// A Nerd Font glyph by codepoint.
QString glyph(uint cp);
// A widget of a fixed size drawn by `paint` (with the colors on screen), for specimens that
// aren't components (token swatches).
QWidget *painted(QSize size, std::function<void(QPainter &, const QRect &)> paint, QWidget *parent = nullptr);
// Spacing and font tokens now.
int sp(const char *name);

}  // namespace Gallery
