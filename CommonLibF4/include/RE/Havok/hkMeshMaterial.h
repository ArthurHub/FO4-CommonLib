#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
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
	 * A hkMeshMaterial of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshMaterial :
		public hkMeshMaterial  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshMaterial };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshMaterial };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hkMemoryMeshMaterial) == 0x80);
}
