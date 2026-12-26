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
		virtual void             GetData(std::uint8_t*& a_data, std::int32_t& a_size, Format& a_format);  // 04
		virtual void             SetData(std::uint8_t* a_data, std::int32_t a_size, Format a_format);     // 05
		virtual Sampler*         CreateSampler() const;                                                   // 06
		virtual Format           GetFormat() const;                                                       // 07
		virtual const char*      GetFilename() const;                                                     // 08
		virtual void             SetFilename(const char* a_filename);                                     // 09
		virtual bool             GetHasMipMaps() const;                                                   // 0A
		virtual void             SetHasMipMaps(bool a_hasMipMaps);                                        // 0B
		virtual FilterMode       GetFilterMode() const;                                                   // 0C
		virtual void             SetFilterMode(FilterMode a_filterMode);                                  // 0D
		virtual TextureUsageType GetUsageHint() const;                                                    // 0E
		virtual void             SetUsageHint(TextureUsageType a_hint);                                   // 0F
		virtual std::int32_t     GetTextureCoordChannel() const;                                          // 10
		virtual void             SetTextureCoordChannel(std::int32_t a_channelIndex);                     // 11
		virtual bool             IsReadOnly() const;                                                      // 12
		virtual bool             Equals(hkMeshTexture* a_meshTexture);                                    // 13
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
		virtual void     Sample(const hkVector4f& a_uvIn, hkVector4f& a_texelOut) const;  // 04
		virtual hkImage* GetImage(std::int32_t a_mipLevel) const;                         // 05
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
