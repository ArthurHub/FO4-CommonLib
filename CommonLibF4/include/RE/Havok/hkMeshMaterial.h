#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkMeshTexture;
	struct hkVertexFormat;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshMaterial :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshMaterial };
		static constexpr auto VTABLE{ VTABLE::hkMeshMaterial };

		// add
		virtual hkResult            CreateCompatibleVertexFormat(const hkVertexFormat& a_format, hkVertexFormat& a_compatibleFormat);                                 // 04
		virtual hkMeshVertexBuffer* CreateCompatibleVertexBuffer(hkMeshVertexBuffer* a_buffer);                                                                       // 05
		virtual bool                IsCompatible(const hkMeshVertexBuffer* a_buffer);                                                                                 // 06
		virtual bool                Equals(hkMeshMaterial* a_meshMaterial);                                                                                           // 07
		virtual void                SetName(const char* a_name);                                                                                                      // 08
		virtual const char*         GetName() const;                                                                                                                  // 09
		virtual std::int32_t        GetNumTextures() const;                                                                                                           // 0A
		virtual hkMeshTexture*      GetTexture(std::int32_t a_index) const;                                                                                           // 0B
		virtual void                AddTexture(hkMeshTexture* a_texture);                                                                                             // 0C
		virtual void                SetTexture(std::int32_t a_index, hkMeshTexture* a_texture);                                                                       // 0D
		virtual void                GetColors(hkVector4f& a_diffuse, hkVector4f& a_ambient, hkVector4f& a_specular, hkVector4f& a_emissive) const;                    // 0E
		virtual void                SetColors(const hkVector4f& a_diffuse, const hkVector4f& a_ambient, const hkVector4f& a_specular, const hkVector4f& a_emissive);  // 0F
		virtual std::uint64_t       GetUserData() const;                                                                                                              // 10
		virtual void                SetUserData(std::uint64_t a_userData);                                                                                            // 11
		virtual float               GetTesselationFactor() const;                                                                                                     // 12
		virtual void                SetTesselationFactor(float a_factor);                                                                                             // 13
		virtual float               GetDisplacementAmount() const;                                                                                                    // 14
		virtual void                SetDisplacementAmount(float a_amount);                                                                                            // 15
	};
	static_assert(sizeof(hkMeshMaterial) == 0x10);

	/**
	 * A hkMeshMaterial of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshMaterial :
		public hkMeshMaterial  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshMaterial };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshMaterial };

		// members
		hkStringPtr             materialName;        // 10
		hkArray<hkMeshTexture*> textures;            // 18
		hkVector4f              diffuseColor;        // 30
		hkVector4f              ambientColor;        // 40
		hkVector4f              specularColor;       // 50
		hkVector4f              emissiveColor;       // 60
		std::uint64_t           userData;            // 70
		float                   tesselationFactor;   // 78
		float                   displacementAmount;  // 7C
	};
	static_assert(sizeof(hkMemoryMeshMaterial) == 0x80);
}
