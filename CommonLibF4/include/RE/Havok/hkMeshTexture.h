#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshTexture :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshTexture };
		static constexpr auto VTABLE{ VTABLE::hkMeshTexture };

		enum class Format : std::int32_t
		{
			kUnknown = 0,
			kPNG = 1,
			kTGA = 2,
			kBMP = 3,
			kDDS = 4,
			kRAW = 5
		};

		enum class FilterMode : std::int32_t
		{
			kPoint = 0,
			kLinear = 1,
			kAnisotropic = 2
		};

		enum class TextureUsageType : std::int32_t
		{
			kUnknown = 0,
			kDiffuse = 1,
			kReflection = 2,
			kBump = 3,
			kNormal = 4,
			kDisplacement = 5,
			kSpecular = 6,
			kSpecularandgloss = 7,
			kOpacity = 8,
			kEmissive = 9,
			kRefraction = 10,
			kGloss = 11,
			kDominants = 12,
			kNotexported = 13
		};

		struct RawBufferDescriptor
		{
		public:
			// members
			std::int64_t  offset;       // 00
			std::uint32_t stride;       // 08
			std::uint32_t numElements;  // 0C
		};
		static_assert(sizeof(RawBufferDescriptor) == 0x10);

		class Sampler;

		// add
		virtual void Unk_04();                              // 04
		virtual void SetData();                             // 05 - PDB: hkMemoryMeshTexture::setData(uchar*,int,hkMeshTexture::Format)
		virtual void CreateSampler();                       // 06 - PDB: hkMemoryMeshTexture::createSampler(void)
		virtual void Unk_07();                              // 07
		virtual void Unk_08();                              // 08
		virtual void Unk_09();                              // 09
		virtual void Unk_0A();                              // 0A
		virtual void Unk_0B();                              // 0B
		virtual void Unk_0C();                              // 0C
		virtual void Unk_0D();                              // 0D
		virtual void Unk_0E();                              // 0E
		virtual void Unk_0F();                              // 0F
		virtual void Unk_10();                              // 10
		virtual void Unk_11();                              // 11
		virtual void Unk_12();                              // 12
		virtual bool Equals(hkMeshTexture* a_meshTexture);  // 13
	};
	static_assert(sizeof(hkMeshTexture) == 0x10);

	/**
	 * A hkMeshTexture of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshTexture :
		public hkMeshTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshTexture };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshTexture };

		class Sampler;

		// members
		hkStringPtr                                          filename;             // 10
		hkArray<std::uint8_t>                                data;                 // 18
		hkEnum<hkMeshTexture::Format, std::int8_t>           format;               // 28
		hkBool                                               hasMipMaps;           // 29
		hkEnum<hkMeshTexture::FilterMode, std::int8_t>       filterMode;           // 2A
		hkEnum<hkMeshTexture::TextureUsageType, std::int8_t> usageHint;            // 2B
		std::int32_t                                         textureCoordChannel;  // 2C
	};
	static_assert(sizeof(hkMemoryMeshTexture) == 0x30);

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshTexture::Sampler :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshTexture__Sampler };
		static constexpr auto VTABLE{ VTABLE::hkMeshTexture__Sampler };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
	};
	static_assert(sizeof(hkMeshTexture::Sampler) == 0x10);

	/**
	 * A hkMeshTexture::Sampler of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshTexture::Sampler :
		public hkMeshTexture::Sampler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshTexture__Sampler };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshTexture__Sampler };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkMemoryMeshTexture::Sampler) == 0x18);
}
