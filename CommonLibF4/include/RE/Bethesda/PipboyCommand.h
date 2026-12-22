#pragma once

#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace Json
	{
		class Value;
	}

	// The answer to a PipboyCommand.
	class __declspec(novtable) PipboyCommandResult
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyCommandResult };
		static constexpr auto VTABLE{ VTABLE::PipboyCommandResult };

		PipboyCommandResult(std::uint32_t a_commandID, bool a_succeeded, bool a_shouldReply) :
			commandID(a_commandID), succeeded(a_succeeded), shouldReply(a_shouldReply)
		{
			stl::emplace_vtable(this);
		}

		virtual ~PipboyCommandResult() = default;  // 00

		// add
		virtual void Serialize(Json::Value& a_json);  // 01

		F4_HEAP_REDEFINE_NEW(PipboyCommandResult);

		// members
		std::uint32_t commandID;    // 08
		bool          succeeded;    // 0C
		bool          shouldReply;  // 0D
	};
	static_assert(sizeof(PipboyCommandResult) == 0x10);

	/**
	 * Something the companion app asks of the game. The game asks DoValidate first (not while the Pip-Boy's data is read
	 * only, unless isReadOnly is set), and runs the command when that succeeded.
	 */
	class __declspec(novtable) PipboyCommand
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyCommand };
		static constexpr auto VTABLE{ VTABLE::PipboyCommand };

		explicit PipboyCommand(std::uint32_t a_id) :
			id(a_id)
		{
			stl::emplace_vtable(this);
		}

		virtual ~PipboyCommand() = default;  // 00

		// add
		virtual void                 Init(Json::Value& a_json);  // 01 - reads the arguments; { return; }
		virtual PipboyCommandResult* DoValidate();               // 02 - { return new PipboyCommandResult(id, true, false); }
		virtual PipboyCommandResult* DoExecute() = 0;            // 03

		F4_HEAP_REDEFINE_NEW(PipboyCommand);

		// members
		std::uint32_t        id;                           // 08
		PipboyCommandResult* validationResult{ nullptr };  // 10
		PipboyCommandResult* executionResult{ nullptr };   // 18
		bool                 isReadOnly{ false };          // 20 - it runs while the Pip-Boy's data is read only too
	};
	static_assert(sizeof(PipboyCommand) == 0x28);

	class __declspec(novtable) FastTravelCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FastTravelCommand };
		static constexpr auto VTABLE{ VTABLE::FastTravelCommand };

		explicit FastTravelCommand(std::uint32_t a_id, std::uint32_t a_markerID = static_cast<std::uint32_t>(-1)) :
			PipboyCommand(a_id), markerID(a_markerID)
		{
			stl::emplace_vtable(this);
		}

		virtual ~FastTravelCommand() = default;  // 00

		// override (PipboyCommand)
		virtual void                 Init(Json::Value& a_json) override;  // 01
		virtual PipboyCommandResult* DoValidate() override;               // 02
		virtual PipboyCommandResult* DoExecute() override;                // 03

		F4_HEAP_REDEFINE_NEW(FastTravelCommand);

		// members
		std::uint32_t markerID;  // 28 - as PipboyMapData::GetTravelLocationRefr takes it
	};
	static_assert(sizeof(FastTravelCommand) == 0x30);

	/**
	 * A PipboyCommandResult of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FastTravelCommandResult :
		public PipboyCommandResult  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FastTravelCommandResult };
		static constexpr auto VTABLE{ VTABLE::FastTravelCommandResult };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(FastTravelCommandResult) == 0x28);
}
