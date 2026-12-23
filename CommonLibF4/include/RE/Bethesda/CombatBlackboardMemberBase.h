#pragma once

namespace RE
{
	/**
	 * A class of the engine's. 0x8 on 1.10.163 and VR; 0x10 on 1.10.984 and later (its sized delete), so a class a mod
	 * derives from it must not put its own fields at 08 there.
	 */
	class __declspec(novtable) CombatBlackboardMemberBase
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBlackboardMemberBase };
		static constexpr auto VTABLE{ VTABLE::CombatBlackboardMemberBase };

		// add
		virtual ~CombatBlackboardMemberBase();  // 00
		virtual void Unk_01();                  // 01
		virtual void Unk_02();                  // 02
		virtual void Unk_03();                  // 03
		virtual void Unk_04();                  // 04
		virtual void Unk_05();                  // 05
		virtual void Unk_06();                  // 06
		virtual void Unk_07();                  // 07
	};
	static_assert(sizeof(CombatBlackboardMemberBase) == 0x8);
}
