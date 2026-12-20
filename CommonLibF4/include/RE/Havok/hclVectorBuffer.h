#pragma once

namespace RE
{
	/**
	 * Where a hclBuffer has its positions, normals, tangents or bitangents.
	 */
	class hclVectorBuffer
	{
	public:
		// members
		void*         bufferStart;  // 00
		std::uint32_t numElements;  // 08
		std::uint8_t  stride;       // 0C
		std::uint32_t flags;        // 10
	};
	static_assert(sizeof(hclVectorBuffer) == 0x18);
}
