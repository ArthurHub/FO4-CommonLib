#pragma once

namespace RE
{
	/**
	 * A class of the engine's. 0x8 on 1.10.163 and VR; 0x18 on 1.10.984 and later (its sized delete), so a class a mod
	 * derives from it must not put its own fields at 08 there.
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
