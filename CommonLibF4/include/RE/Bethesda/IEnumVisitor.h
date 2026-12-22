#pragma once

namespace RE
{
	namespace MovementLargeDelta
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) IEnumVisitor
		{
		public:
			static constexpr auto RTTI{ RTTI::MovementLargeDelta__IEnumVisitor };
			static constexpr auto VTABLE{ VTABLE::MovementLargeDelta__IEnumVisitor };

			// add
			virtual ~IEnumVisitor();  // 00
			virtual void Unk_01();    // 01
			virtual void Unk_02();    // 02
		};
		static_assert(sizeof(IEnumVisitor) == 0x8);
	}
}
