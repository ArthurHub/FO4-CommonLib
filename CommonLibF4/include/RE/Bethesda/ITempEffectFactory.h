#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ITempEffectFactory
	{
	public:
		static constexpr auto RTTI{ RTTI::ITempEffectFactory };
		static constexpr auto VTABLE{ VTABLE::ITempEffectFactory };

		// add
		virtual ~ITempEffectFactory();  // 00
		virtual void Create();          // 01 - PDB: ConcreteTempEffectFactory<BSTempEffect,7>::Create(void)
	};
	static_assert(sizeof(ITempEffectFactory) == 0x8);
}
