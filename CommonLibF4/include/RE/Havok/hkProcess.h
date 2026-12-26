#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkDebugDisplayHandler;
	class hkDisplaySerializeIStream;
	class hkDisplaySerializeOStream;
	class hkProcessHandler;
	class hkVisualDebugger;

	/**
	 * A part of the visual debugger that sends one kind of data to a client. The game has the general ones, such as
	 * statistics and debug display, but none of the physics' viewers.
	 */
	class __declspec(novtable) hkProcess
	{
	public:
		static constexpr auto RTTI{ RTTI::hkProcess };
		static constexpr auto VTABLE{ VTABLE::hkProcess };

		explicit hkProcess(bool a_selectable) :
			selectable(a_selectable)
		{}

		virtual ~hkProcess() = default;  // 00

		// add
		virtual std::int32_t GetProcessTag() = 0;                                                           // 01 - the number hkProcessFactory has for its name
		virtual std::int32_t GetType() const { return -1; }                                                 // 02 - 1 for a behavior viewer
		virtual void         GetConsumableCommands(std::uint8_t*& a_commands, std::int32_t& a_numCommands)  // 03
		{
			a_commands = nullptr;
			a_numCommands = 0;
		}
		virtual void ConsumeCommand([[maybe_unused]] std::uint8_t a_command) {}  // 04
		virtual bool IsOk() { return false; }                                    // 05 - the game's: whether its output stream is
		virtual void Init() {}                                                   // 06
		virtual void Step([[maybe_unused]] float a_frameTimeInMs) {}             // 07

		// members
		hkBool                     selectable;                 // 08
		hkDisplaySerializeIStream* inStream{ nullptr };        // 10
		hkDisplaySerializeOStream* outStream{ nullptr };       // 18
		hkDebugDisplayHandler*     displayHandler{ nullptr };  // 20
		hkProcessHandler*          processHandler{ nullptr };  // 28
	};
	static_assert(sizeof(hkProcess) == 0x30);

	/**
	 * What a hkVisualDebugger hands to its processes. A process looks for the contexts whose type it knows.
	 */
	class hkProcessContext
	{
	public:
		virtual ~hkProcessContext() = default;  // 00

		// add
		virtual const char* GetType() = 0;                                            // 01
		virtual void        SetOwner(hkVisualDebugger* a_owner) { owner = a_owner; }  // 02

		// members
		hkVisualDebugger*              owner{ nullptr };     // 08
		hkInplaceArray<const char*, 6> monitorStreamBegins;  // 10
		hkInplaceArray<const char*, 6> monitorStreamEnds;    // 50
	};
	static_assert(sizeof(hkProcessContext) == 0x90);

	/**
	 * Makes the visual debugger's processes by their names. Nothing is registered until the first hkVisualDebugger is made.
	 */
	class __declspec(novtable) hkProcessFactory :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkProcessFactory };
		static constexpr auto VTABLE{ VTABLE::hkProcessFactory };

		struct Entry
		{
		public:
			using Function = hkProcess*(const hkArray<hkProcessContext*>&);

			// members
			hkStringPtr  name;      // 00
			Function*    function;  // 08
			std::int32_t tag;       // 10
		};
		static_assert(sizeof(Entry) == 0x18);

		[[nodiscard]] static hkProcessFactory* GetSingleton()
		{
			static REL::Relocation<hkProcessFactory**> singleton{ REL::RelocationID(111134, 2702978) };  // VR: tested
			return *singleton;
		}

		/**
		 * The engine's createProcess, which Windows has a macro for.
		 * @return nullptr for a name that isn't registered
		 */
		hkProcess* Create(const char* a_name, const hkArray<hkProcessContext*>& a_contexts)
		{
			using func_t = hkProcess* (*)(hkProcessFactory*, const char*, const hkArray<hkProcessContext*>&);
			static REL::Relocation<func_t> func{ REL::VariantID(1489919, 2263377, 0x1A53A80) };  // VR: tested
			return func(this, a_name, a_contexts);
		}

		// members
		std::int32_t       freeTag;          // 10 - what the next name gets
		hkArray<Entry>     entries;          // 18
		hkCriticalSection* criticalSection;  // 28
	};
	static_assert(sizeof(hkProcessFactory) == 0x30);
}
