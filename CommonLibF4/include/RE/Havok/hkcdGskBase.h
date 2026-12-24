#pragma once

namespace RE
{
	namespace hkcdGskBase
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) ShapeInterface
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdGskBase__ShapeInterface };
			static constexpr auto VTABLE{ VTABLE::hkcdGskBase__ShapeInterface };

			// add
			virtual void Unk_00();  // 00
			virtual void Unk_01();  // 01
		};
		static_assert(sizeof(ShapeInterface) == 0x8);
	}
}
