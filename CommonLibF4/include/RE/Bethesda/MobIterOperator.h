#pragma once

namespace RE
{
	/**
	 * What ProcessLists::IterateMobs calls for each actor in one of ProcessLists' four arrays.
	 */
	class __declspec(novtable) MobIterOperator
	{
	public:
		static constexpr auto RTTI{ RTTI::MobIterOperator };
		static constexpr auto VTABLE{ VTABLE::MobIterOperator };

		// add
		virtual ~MobIterOperator();  // 00
		virtual void Operate();      // 01 - PDB: _Script::ResetDialogueFlags_::_2_::MobDialogueFlagResetter::Operate

		// members
		std::int32_t listIndex{ 0 };  // 08 - which of the four arrays, 0 to 3; the actors in high process are in 0
	};
	static_assert(sizeof(MobIterOperator) == 0x10);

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
		std::uint8_t unk10[0x138];  // 10
	};
	static_assert(sizeof(HighActorCuller) == 0x148);
}
