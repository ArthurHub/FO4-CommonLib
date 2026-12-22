#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IGamebryoSequenceGeneratorHolderSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IGamebryoSequenceGeneratorHolderSingleton };
		static constexpr auto VTABLE{ VTABLE::IGamebryoSequenceGeneratorHolderSingleton };

		// add
		virtual ~IGamebryoSequenceGeneratorHolderSingleton();  // 00
		virtual void Unk_01();                                 // 01
		virtual void Unk_02();                                 // 02
		virtual void Unk_03();                                 // 03
	};
	static_assert(sizeof(IGamebryoSequenceGeneratorHolderSingleton) == 0x8);
}
