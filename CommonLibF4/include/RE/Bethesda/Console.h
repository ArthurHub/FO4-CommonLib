#pragma once

#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class ConsoleLog :
		public BSTSingletonSDM<ConsoleLog>  // 00
	{
	public:
		[[nodiscard]] static ConsoleLog* GetSingleton()
		{
			static REL::Relocation<ConsoleLog**> singleton{ REL::RelocationID(689441, 2690148, 689441, 4797437) };  // VR: checked
			return *singleton;
		}

		void AddString(char const* a_string)
		{
			using func_t = decltype(&ConsoleLog::AddString);
			static REL::Relocation<func_t> func{ REL::RelocationID(764, 2248593) };  // VR: tested
			return func(this, a_string);
		}

		/**
		 * Adds a printf-style line and a newline to the console, as the game's print does: formatted into 4 KB, then
		 * AddString.
		 */
		void Print(const char* a_fmt, std::va_list a_args)
		{
			using func_t = decltype(&ConsoleLog::Print);
			static REL::Relocation<func_t> func{ REL::RelocationID(799546, 2248592) };  // VR: checked
			func(this, a_fmt, a_args);
		}

		void PrintLine(const char* a_fmt, ...)
		{
			std::va_list args;
			va_start(args, a_fmt);
			Print(a_fmt, args);
			va_end(args);
		}

		// Adds a line made by std::format's rules (checked at compile time) to the console.
		template <class... Args>
		void Log(const std::format_string<Args...> a_fmt, Args&&... a_args)
		{
			auto str = std::vformat(a_fmt.get(), std::make_format_args(a_args...));
			str += '\n';
			AddString(str.c_str());
		}

		void SetUseConsoleOverlay(bool a_value) noexcept { useConsoleOverlay = a_value; }

		/**
		 * Whether what the calling thread runs now came from the console: its commands print then. Each thread has a flag of its own.
		 */
		[[nodiscard]] static bool& GetConsoleMode()
		{
			static REL::Relocation<std::uint32_t*> tlsIndex{ REL::RelocationID(842564, 2787938) };  // VR: checked
			const auto                             slots = reinterpret_cast<const std::uintptr_t*>(__readgsqword(0x58));
			return *reinterpret_cast<bool*>(slots[*tlsIndex] + 0x830);
		}

		// members
		BSStringT<char> buffer;             // 08 - the lines the Console menu has not taken yet, which it empties as it takes them; AddString drops a line past 0xFFFE bytes
		bool            useConsoleOverlay;  // 18
	};
	static_assert(sizeof(ConsoleLog) == 0x20);
}
