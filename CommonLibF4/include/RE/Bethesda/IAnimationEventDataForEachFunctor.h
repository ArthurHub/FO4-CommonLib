#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAnimationEventDataForEachFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationEventDataForEachFunctor };
		static constexpr auto VTABLE{ VTABLE::IAnimationEventDataForEachFunctor };

		// add
		virtual ~IAnimationEventDataForEachFunctor();  // 00
		virtual void AnimationEventDataOperator();     // 01 - PDB: InteractionCombatDataCollectFunctor::AnimationEventDataOperator(ImportantEventData&)
	};
	static_assert(sizeof(IAnimationEventDataForEachFunctor) == 0x8);

	/**
	 * A IAnimationEventDataForEachFunctor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) InteractionCombatDataCollectFunctor :
		public IAnimationEventDataForEachFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::InteractionCombatDataCollectFunctor };
		static constexpr auto VTABLE{ VTABLE::InteractionCombatDataCollectFunctor };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(InteractionCombatDataCollectFunctor) == 0x20);
}
