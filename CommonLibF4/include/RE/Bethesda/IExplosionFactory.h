#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IExplosionFactory
	{
	public:
		static constexpr auto RTTI{ RTTI::IExplosionFactory };
		static constexpr auto VTABLE{ VTABLE::IExplosionFactory };

		// add
		virtual ~IExplosionFactory();  // 00
		virtual void Create();         // 01 - PDB: ConcreteExplosionFactory<ChainExplosion,1>::Create(SpawnExplosionData&)
	};
	static_assert(sizeof(IExplosionFactory) == 0x8);
}
