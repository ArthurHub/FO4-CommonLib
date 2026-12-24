#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/ICachedErrorMessage.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		class Stack;

		class ICachedErrorMessage;

		struct LogEvent;

		class __declspec(novtable) ErrorLogger :
			public BSTEventSource<LogEvent>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__ErrorLogger };
			static constexpr auto VTABLE{ VTABLE::BSScript__ErrorLogger };

			enum class Severity
			{
				kInfo,
				kWarning,
				kError,
				kFatal
			};

			struct PerThreadErrorCounts
			{
			public:
				// members
				std::uint32_t fatalCount;    // 0
				std::uint32_t errorCount;    // 4
				std::uint32_t warningCount;  // 8
			};
			static_assert(sizeof(PerThreadErrorCounts) == 0xC);

			virtual ~ErrorLogger();  // 00

			// add
			virtual void PostErrorImpl(const ICachedErrorMessage* a_errMsg, Severity a_severity) = 0;  // 01
			virtual void ResetImpl() { return; }                                                       // 02

			/**
			 * Posts a_message at a_severity: counts warnings and worse for this thread, writes the message through
			 * PostErrorImpl and sends a LogEvent (the message, a_severity, logName) to the logger's sinks.
			 */
			void PostCachedError(const ICachedErrorMessage& a_message, Severity a_severity)
			{
				using func_t = decltype(&ErrorLogger::PostCachedError);
				static REL::Relocation<func_t> func{ REL::RelocationID(761984, 2314739) };  // VR: tested
				return func(this, a_message, a_severity);
			}

			/**
			 * The fatal errors posted on this thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetThreadFatalCount()
			{
				using func_t = decltype(&ErrorLogger::GetThreadFatalCount);
				static REL::Relocation<func_t> func{ REL::RelocationID(578444, 2314732) };  // VR: tested
				return func(this);
			}

			/**
			 * The errors posted on this thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetThreadErrorCount()
			{
				using func_t = decltype(&ErrorLogger::GetThreadErrorCount);
				static REL::Relocation<func_t> func{ REL::RelocationID(391734, 2314733) };  // VR: tested
				return func(this);
			}

			/**
			 * The warnings posted on this thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetThreadWarningCount()
			{
				using func_t = decltype(&ErrorLogger::GetThreadWarningCount);
				static REL::Relocation<func_t> func{ REL::VariantID(644276, 2314734, 0x26D8B20) };  // VR: tested
				return func(this);
			}

			/**
			 * The fatal errors posted on every thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetGlobalFatalCount()
			{
				using func_t = decltype(&ErrorLogger::GetGlobalFatalCount);
				static REL::Relocation<func_t> func{ REL::VariantID(457265, 2314735, 0x26D8C00) };  // VR: tested
				return func(this);
			}

			/**
			 * The errors posted on every thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetGlobalErrorCount()
			{
				using func_t = decltype(&ErrorLogger::GetGlobalErrorCount);
				static REL::Relocation<func_t> func{ REL::VariantID(1414351, 2314736, 0x26D8CD0) };  // VR: tested
				return func(this);
			}

			/**
			 * The warnings posted on every thread since the last Reset.
			 */
			[[nodiscard]] std::uint32_t GetGlobalWarningCount()
			{
				using func_t = decltype(&ErrorLogger::GetGlobalWarningCount);
				static REL::Relocation<func_t> func{ REL::VariantID(789549, 2314737, 0x26D8DA0) };  // VR: tested
				return func(this);
			}

			/**
			 * Drops every thread's counts (threadErrors), then calls ResetImpl.
			 */
			void Reset()
			{
				using func_t = decltype(&ErrorLogger::Reset);
				static REL::Relocation<func_t> func{ REL::VariantID(164151, 2314738, 0x26D8E70) };  // VR: tested
				return func(this);
			}

			// members
			const BSFixedString                                          logName;       // 60
			BSSpinLock                                                   dataLock;      // 68
			BSTHashMap<std::uint32_t, ErrorLogger::PerThreadErrorCounts> threadErrors;  // 70
		};
		static_assert(sizeof(ErrorLogger) == 0xA0);

		/**
		* Writes a Papyrus error as the log prints it: the text, then the stack's call trace. a_stack may be null (one
		* placeholder frame line).
		*/
		inline void FormatError(Stack* a_stack, const char* a_text, ErrorLogger::Severity a_severity, char* a_out, std::uint32_t a_outSize)
		{
			using func_t = decltype(&FormatError);
			static REL::Relocation<func_t> func{ REL::RelocationID(986321, 2314742) };  // VR: checked
			return func(a_stack, a_text, a_severity, a_out, a_outSize);
		}
	}
}
