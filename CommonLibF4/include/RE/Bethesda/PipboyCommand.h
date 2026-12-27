#pragma once

#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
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
	 * A PipboyCommandResult of the engine's.
	 */
	class __declspec(novtable) FastTravelCommandResult :
		public PipboyCommandResult  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FastTravelCommandResult };
		static constexpr auto VTABLE{ VTABLE::FastTravelCommandResult };

		// members
		bool            fastTravelAllowed;  // 10
		BSStringT<char> failureMessage;     // 18
	};
	static_assert(sizeof(FastTravelCommandResult) == 0x28);

	/**
	 * A PipboyCommand of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CheckHardcoreFastTravelCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckHardcoreFastTravelCommand };
		static constexpr auto VTABLE{ VTABLE::CheckHardcoreFastTravelCommand };

		// members
		std::uint8_t unk28[0x8];  // 28
	};
	static_assert(sizeof(CheckHardcoreFastTravelCommand) == 0x30);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) DropItemCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DropItemCommand };
		static constexpr auto VTABLE{ VTABLE::DropItemCommand };

		// members
		std::uint32_t           itemHandleID;      // 28
		std::uint32_t           inventoryVersion;  // 2C - the command is refused when the inventory changed since
		std::uint32_t           count;             // 30
		BSTArray<std::uint32_t> stackIDs;          // 38
	};
	static_assert(sizeof(DropItemCommand) == 0x50);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) SetCustomMapMarkerCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetCustomMapMarkerCommand };
		static constexpr auto VTABLE{ VTABLE::SetCustomMapMarkerCommand };

		// members
		float x;         // 28
		float y;         // 2C
		bool  localMap;  // 30
	};
	static_assert(sizeof(SetCustomMapMarkerCommand) == 0x38);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) SetQuickkeyCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetQuickkeyCommand };
		static constexpr auto VTABLE{ VTABLE::SetQuickkeyCommand };

		// members
		std::uint32_t           itemHandleID;      // 28
		std::uint32_t           inventoryVersion;  // 2C - as DropItemCommand's
		std::int32_t            quickkeySlot;      // 30
		BSTArray<std::uint32_t> stackIDs;          // 38
	};
	static_assert(sizeof(SetQuickkeyCommand) == 0x50);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) SortInventoryCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SortInventoryCommand };
		static constexpr auto VTABLE{ VTABLE::SortInventoryCommand };

		// members
		std::uint32_t sortType;  // 28 - of which list of the Pip-Boy the order changes
	};
	static_assert(sizeof(SortInventoryCommand) == 0x30);

	/**
	 * A PipboyCommand of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ToggleComponentFavoriteCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ToggleComponentFavoriteCommand };
		static constexpr auto VTABLE{ VTABLE::ToggleComponentFavoriteCommand };

		// members
		std::uint32_t inventoryVersion;  // 28 - the command holds only while the Pip-Boy's inventory has this one
		std::uint32_t componentFormID;   // 2C
	};
	static_assert(sizeof(ToggleComponentFavoriteCommand) == 0x30);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) ToggleQuestActiveStatusCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ToggleQuestActiveStatusCommand };
		static constexpr auto VTABLE{ VTABLE::ToggleQuestActiveStatusCommand };

		// members
		std::uint32_t questID;    // 28
		std::uint32_t unk2C;      // 2C
		std::uint32_t valueType;  // 30
	};
	static_assert(sizeof(ToggleQuestActiveStatusCommand) == 0x38);

	/**
	 * A PipboyCommand of the engine's.
	 */
	class __declspec(novtable) ToggleRadioStationCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ToggleRadioStationCommand };
		static constexpr auto VTABLE{ VTABLE::ToggleRadioStationCommand };

		// members
		std::uint32_t radioStationID;  // 28
	};
	static_assert(sizeof(ToggleRadioStationCommand) == 0x30);

	/**
	 * A PipboyCommand of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) UseItemCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UseItemCommand };
		static constexpr auto VTABLE{ VTABLE::UseItemCommand };

		// members
		std::uint8_t unk28[0x10];  // 28
	};
	static_assert(sizeof(UseItemCommand) == 0x38);

	/**
	 * A PipboyCommand of the engine's. It adds no fields to PipboyCommand.
	 */
	class __declspec(novtable) CheckFastTravelCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckFastTravelCommand };
		static constexpr auto VTABLE{ VTABLE::CheckFastTravelCommand };
	};
	static_assert(sizeof(CheckFastTravelCommand) == 0x28);

	/**
	 * A PipboyCommand of the engine's. It adds no fields to PipboyCommand.
	 */
	class __declspec(novtable) ClearIdleCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ClearIdleCommand };
		static constexpr auto VTABLE{ VTABLE::ClearIdleCommand };
	};
	static_assert(sizeof(ClearIdleCommand) == 0x28);

	/**
	 * A PipboyCommand of the engine's. It adds no fields to PipboyCommand.
	 */
	class __declspec(novtable) LocalMapSnapshotCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LocalMapSnapshotCommand };
		static constexpr auto VTABLE{ VTABLE::LocalMapSnapshotCommand };
	};
	static_assert(sizeof(LocalMapSnapshotCommand) == 0x28);

	/**
	 * A PipboyCommand of the engine's. It adds no fields to PipboyCommand.
	 */
	class __declspec(novtable) RemoveCustomMapMarkerCommand :
		public PipboyCommand  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveCustomMapMarkerCommand };
		static constexpr auto VTABLE{ VTABLE::RemoveCustomMapMarkerCommand };
	};
	static_assert(sizeof(RemoveCustomMapMarkerCommand) == 0x28);
}
