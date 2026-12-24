#pragma once

#include "RE/Havok/hkReferencedObject.h"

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
	 * A hkMeshTexture of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshTexture :
		public hkMeshTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshTexture };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshTexture };

		class Sampler;

		// members
		std::uint8_t unk10[0x20];  // 10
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
