#pragma once

namespace RE
{
	namespace hkcdSimdTreeUtils::Build
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) IRefit
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdSimdTreeUtils__Build__IRefit };
			static constexpr auto VTABLE{ VTABLE::hkcdSimdTreeUtils__Build__IRefit };

			// add
			virtual void Unk_00();  // 00
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
		};
		static_assert(sizeof(IRefit) == 0x8);
	}
}
