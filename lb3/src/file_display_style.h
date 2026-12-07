#ifndef FILE_DISPLAY_STYLE_H_
#define FILE_DISPLAY_STYLE_H_

#include "display_style.h"

class FileDisplayStyle : public DisplayStyle {
public:
	FileDisplayStyle() { Load("display.txt"); }
};

#endif
