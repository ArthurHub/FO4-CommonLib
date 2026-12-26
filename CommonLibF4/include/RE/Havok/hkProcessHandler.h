#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class hkProcess;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkProcessHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::hkProcessHandler };
		static constexpr auto VTABLE{ VTABLE::hkProcessHandler };

		// add
		virtual ~hkProcessHandler();                                                                     // 00
		virtual hkResult     RegisterProcess(const char* a_name, std::int32_t a_id);                     // 01
		virtual std::int32_t GetProcessId(const char* a_name);                                           // 02
		virtual const char*  GetProcessName(std::int32_t a_id);                                          // 03
		virtual hkProcess*   GetProcessByName(const char* a_name);                                       // 04
		virtual void         GetProcessesByType(std::int32_t a_type, hkArray<hkProcess*>& a_processes);  // 05
		virtual hkResult     SelectProcess(std::int32_t a_id);                                           // 06
		virtual hkResult     CreateById(std::int32_t a_id);                                              // 07 - createProcess, which Windows has a macro for
		virtual hkResult     DeleteById(std::int32_t a_id);                                              // 08
	};
	static_assert(sizeof(hkProcessHandler) == 0x8);
}
