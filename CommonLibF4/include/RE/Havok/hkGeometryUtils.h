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
			virtual ~IVertices();                                                                 // 00
			virtual std::int32_t GetNumVertices() const;                                          // 01
			virtual void         GetVertex(std::int32_t a_index, hkVector4f& a_vertexOut) const;  // 02
			virtual bool         IsWeldingAllowed() const;                                        // 03 - the exe's versions read no arguments
		};
		static_assert(sizeof(IVertices) == 0x8);
	}
}
