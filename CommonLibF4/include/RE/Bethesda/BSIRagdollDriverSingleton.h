#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIRagdollDriverSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIRagdollDriverSingleton };
		static constexpr auto VTABLE{ VTABLE::BSIRagdollDriverSingleton };

		// add
		virtual ~BSIRagdollDriverSingleton();  // 00
		virtual void Unk_01();                 // 01
		virtual void Unk_02();                 // 02
		virtual void Unk_03();                 // 03
	};
	static_assert(sizeof(BSIRagdollDriverSingleton) == 0x8);
}
