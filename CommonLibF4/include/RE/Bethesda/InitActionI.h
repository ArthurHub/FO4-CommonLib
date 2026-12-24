#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) InitActionI
	{
	public:
		static constexpr auto RTTI{ RTTI::InitActionI };
		static constexpr auto VTABLE{ VTABLE::InitActionI };

		// add
		virtual ~InitActionI();                              // 00
		virtual void OnInit();                               // 01 - PDB: BGSConveyorBelt::ConveyorBelt::OnInit(TESObjectREFR&)
		virtual void OnDetach();                             // 02 - PDB: BGSConveyorBelt::ConveyorBelt::OnDetach(TESObjectREFR&)
		virtual void SaveGame(BGSSaveFormBuffer* a_buffer);  // 03
		virtual void LoadGame();                             // 04 - PDB: BGSMotorAction::FanMotor::LoadGame(BGSLoadFormBuffer*,ExtraInitActions&)
		virtual void Unk_05();                               // 05
		virtual void Unk_06();                               // 06

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(InitActionI) == 0x10);

	namespace BGSConveyorBelt
	{
		/**
		 * A InitActionI of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) ConveyorBelt :
			public InitActionI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSConveyorBelt__ConveyorBelt };
			static constexpr auto VTABLE{ VTABLE::BGSConveyorBelt__ConveyorBelt };

			// members
			std::uint8_t unk10[0x30];  // 10
		};
		static_assert(sizeof(ConveyorBelt) == 0x40);
	}

	namespace BGSMotorAction
	{
		/**
		 * A InitActionI of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) FanMotor :
			public InitActionI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMotorAction__FanMotor };
			static constexpr auto VTABLE{ VTABLE::BGSMotorAction__FanMotor };

			// members
			std::uint8_t unk10[0x30];  // 10
		};
		static_assert(sizeof(FanMotor) == 0x40);
	}
}
