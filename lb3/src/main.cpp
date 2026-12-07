#include <string>

#include "console_app.h"
#include "file_display_style.h"
#include "styled_renderer.h"

int main(int argc, char* argv[]) {
	if (argc > 1 && std::string(argv[1]) == "--styled") {
		StyledRenderer<FileDisplayStyle> renderer;
		ConsoleApp(renderer).Run();
	} else {
		StyledRenderer<DisplayStyle> renderer;
		ConsoleApp(renderer).Run();
	}
}
