#include "REL/Module.h"

#include <crtdbg.h>

namespace REL
{
	// No game in the test process: an address resolves, and a test that reads or calls one fails with an access violation.
	const bool NO_GAME = true;
}

namespace
{
	/**
	 * Has a failed assert or an abort end the test with its message in the output, not wait on a dialog.
	 */
	const struct NoDialogs
	{
		NoDialogs()
		{
			_set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
			for ([[maybe_unused]] const int kind : { _CRT_WARN, _CRT_ERROR, _CRT_ASSERT }) {
				_CrtSetReportMode(kind, _CRTDBG_MODE_FILE);
				_CrtSetReportFile(kind, _CRTDBG_FILE_STDERR);
			}
		}
	} NO_DIALOGS;
}
