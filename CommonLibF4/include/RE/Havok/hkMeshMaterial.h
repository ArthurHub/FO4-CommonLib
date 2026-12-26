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
		virtual void CreateCompatibleVertexFormat();          // 04 - PDB: hkMemoryMeshMaterial::createCompatibleVertexFormat(hkVertexFormat&,hkVertexFormat&)
		virtual void Unk_05();                                // 05
		virtual void IsCompatible();                          // 06 - PDB: hkMemoryMeshMaterial::isCompatible(hkMeshVertexBuffer*)
		virtual bool Equals(hkMeshMaterial* a_meshMaterial);  // 07
		virtual void Unk_08();                                // 08
		virtual void Unk_09();                                // 09
		virtual void Unk_0A();                                // 0A
		virtual void Unk_0B();                                // 0B
		virtual void AddTexture();                            // 0C - PDB: hkMemoryMeshMaterial::addTexture(hkMeshTexture*)
		virtual void SetTexture();                            // 0D - PDB: hkMemoryMeshMaterial::setTexture(int,hkMeshTexture*)
		virtual void Unk_0E();                                // 0E
		virtual void Unk_0F();                                // 0F
		virtual void Unk_10();                                // 10
		virtual void Unk_11();                                // 11
		virtual void Unk_12();                                // 12
		virtual void Unk_13();                                // 13
		virtual void Unk_14();                                // 14
		virtual void Unk_15();                                // 15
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
