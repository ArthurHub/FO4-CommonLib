#include "REL/Module.h"

namespace REL
{
	// No game in the test process: an address resolves, and a test that reads or calls one fails with an access violation.
	const bool NO_GAME = true;
}
