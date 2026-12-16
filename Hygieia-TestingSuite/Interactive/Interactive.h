#pragma once
#include <vector>
#include "../Suite/Suite.h"

// Interactive terminal viewer for the test results. Renders every suite's cases
// in a scrollable list; selecting a case (arrow keys or a mouse click) shows its
// Steps and Expected in a detail pane. Keyboard: Up/Down (or j/k) to move,
// PgUp/PgDn/Home/End, q or Esc to quit.
namespace Interactive
{
	// True only when stdin and stdout are a real console (not redirected/piped),
	// so the caller can fall back to the static report otherwise.
	bool Available();

	// Runs the viewer loop until the user quits. Suites must already have run.
	void Browse(const std::vector<Suite*>& suites);
}
