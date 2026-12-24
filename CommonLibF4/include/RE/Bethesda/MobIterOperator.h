#pragma once

namespace RE
{
	/**
	 * A class of the engine's. 0x8 on 1.10.163 and VR; 0x10 on 1.10.984 and later (its sized delete), so a class a mod
	 * derives from it must not put its own fields at 08 there.
	 */
	class __declspec(novtable) MobIterOperator
	{
	public:
		static constexpr auto RTTI{ RTTI::MobIterOperator };
		static constexpr auto VTABLE{ VTABLE::MobIterOperator };

		// add
		virtual ~MobIterOperator();  // 00
		virtual void Operate();      // 01 - PDB: _Script::ResetDialogueFlags_::_2_::MobDialogueFlagResetter::Operate
	};
	static_assert(sizeof(MobIterOperator) == 0x8);

	/**
	 * A MobIterOperator of the engine's, 0x148 with the same offsets and size on all four runtimes. Its fields are not mapped.
	 */
	class __declspec(novtable) HighActorCuller :
		public MobIterOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HighActorCuller };
		static constexpr auto VTABLE{ VTABLE::HighActorCuller };

		// members
		std::uint8_t unk08[0x140];  // 08
	};
	static_assert(sizeof(HighActorCuller) == 0x148);
}
