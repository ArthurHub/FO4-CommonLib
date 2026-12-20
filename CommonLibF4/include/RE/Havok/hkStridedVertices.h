#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A view of points that lie a fixed number of bytes apart, each starting with x, y and z as floats.
	 */
	class hkStridedVertices
	{
	public:
		constexpr hkStridedVertices() = default;

		template <class T>
		hkStridedVertices(const T* a_vertices, std::int32_t a_numVertices) noexcept :
			vertices(reinterpret_cast<const float*>(a_vertices)), numVertices(a_numVertices), striding(static_cast<std::int32_t>(sizeof(T)))
		{
			static_assert(sizeof(T) >= sizeof(float) * 3 && sizeof(T) % sizeof(float) == 0);
		}

		hkStridedVertices(const hkArrayBase<hkVector4f>& a_vertices) noexcept :
			hkStridedVertices(a_vertices.data(), a_vertices.size())
		{}

		[[nodiscard]] constexpr std::int32_t size() const noexcept { return numVertices; }

		// members
		const float* vertices{ nullptr };  // 00
		std::int32_t numVertices{ 0 };     // 08
		std::int32_t striding{ 0 };        // 0C - in bytes
	};
	static_assert(sizeof(hkStridedVertices) == 0x10);
}
