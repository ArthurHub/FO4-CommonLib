#pragma once

namespace RE
{
	namespace hkGeometryUtils
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) IVertices
		{
		public:
			static constexpr auto RTTI{ RTTI::hkGeometryUtils__IVertices };
			static constexpr auto VTABLE{ VTABLE::hkGeometryUtils__IVertices };

			// add
			virtual ~IVertices();   // 00
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
		};
		static_assert(sizeof(IVertices) == 0x8);
	}
}
