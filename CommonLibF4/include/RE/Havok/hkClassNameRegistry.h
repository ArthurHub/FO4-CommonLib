#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkClassNameRegistry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkClassNameRegistry };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(hkClassNameRegistry) == 0x10);

	/**
	 * A hkClassNameRegistry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDynamicClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDynamicClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkDynamicClassNameRegistry };

		// add
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08 - hkDynamicClassNameRegistry::registerClass
		virtual void Unk_09();  // 09 - hkDynamicClassNameRegistry::registerList
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B - hkDynamicClassNameRegistry::merge

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDynamicClassNameRegistry) == 0x30);

	/**
	 * A hkClassNameRegistry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkStaticClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStaticClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkStaticClassNameRegistry };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkStaticClassNameRegistry) == 0x28);
}
