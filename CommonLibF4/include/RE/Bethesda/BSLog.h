#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSSystemFile.h"

namespace RE
{
	// A log file of the engine's (Papyrus's among them): lines go into a ring buffer, which is written to the file
	// under the folder logPath names.
	class BSLog
	{
	public:
		// members
		BSFixedString logName;        // 00
		BSFixedString logPath;        // 08
		bool          addTimestamps;  // 10
		std::uint32_t logsToKeep;     // 14 - at least 1
		BSSpinLock    bufferLock;     // 18
		char*         buffer;         // 20
		std::uint32_t bufferSize;     // 28
		char*         writePos;       // 30
		char*         readPos;        // 38
		bool          folderExists;   // 40
		bool          fileOpen;       // 41
		BSSystemFile  log;            // 48
	};
	static_assert(sizeof(BSLog) == 0x58);
}
