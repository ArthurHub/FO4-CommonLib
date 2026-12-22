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
		virtual void Unk_01();                         // 01
	};
	static_assert(sizeof(IAnimationEventDataForEachFunctor) == 0x8);
}
