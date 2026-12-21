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
			static REL::Relocation<func_t> func{ REL::RelocationID(764, 2248593) };  // VR: checked
			return func(this, a_string);
		}

		/**
		 * Adds a printf-style line and a newline to the console, as the game's print does: formatted into 4 KB, then
		 * AddString. 1.10.984 and later have no function that takes a va_list (PrintLine formats inline with the CRT),
		 * so there the line is formatted here.
		 */
		void Print(const char* a_fmt, std::va_list a_args)
		{
			if (REL::Module::IsNG()) {
				char       line[0x1000];
				const auto length = std::vsnprintf(line, sizeof(line) - 1, a_fmt, a_args);
				if (length >= 0) {
					const auto end = (std::min)(static_cast<std::size_t>(length), sizeof(line) - 2);
					line[end] = '\n';
					line[end + 1] = '\0';
					AddString(line);
				}
				return;
			}
			using func_t = decltype(&ConsoleLog::Print);
			static REL::Relocation<func_t> func{ REL::RelocationID(799546, 0) };  // VR: tested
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

		// members
		BSStringT<char> buffer;             // 08 - the lines the Console menu has not taken yet, which it empties as it takes them; AddString drops a line past 0xFFFE bytes
		bool            useConsoleOverlay;  // 18
	};
	static_assert(sizeof(ConsoleLog) == 0x20);
}
