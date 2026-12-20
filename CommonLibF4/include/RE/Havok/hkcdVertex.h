#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A vertex of a convex shape. Its w holds the vertex's number in the bits of 0.5.
	 */
	class hkcdVertex :
		public hkVector4f  // 00
	{
	public:
		[[nodiscard]] std::uint32_t GetId() const noexcept { return std::bit_cast<std::uint32_t>(w) & 0x00FFFFFF; }
	};
	static_assert(sizeof(hkcdVertex) == 0x10);
}
