#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) SaveLoadMagicCasterVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveLoadMagicCasterVisitor };
		static constexpr auto VTABLE{ VTABLE::SaveLoadMagicCasterVisitor };

		// add
		virtual ~SaveLoadMagicCasterVisitor();  // 00
		virtual void Unk_01();                  // 01
	};
	static_assert(sizeof(SaveLoadMagicCasterVisitor) == 0x8);
}
