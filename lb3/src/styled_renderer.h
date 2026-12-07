#ifndef STYLED_RENDERER_H_
#define STYLED_RENDERER_H_

#include "console_renderer.h"

template <class Style>
class StyledRenderer : public ConsoleRenderer {
public:
	StyledRenderer() : ConsoleRenderer(Style()) {}
};

#endif
