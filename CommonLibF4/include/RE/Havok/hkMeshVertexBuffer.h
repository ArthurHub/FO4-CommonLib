#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshVertexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMeshVertexBuffer };

		// add
		virtual void Clone();                  // 04 - PDB: hkMemoryMeshVertexBuffer::clone(void)
		virtual void Unk_05();                 // 05
		virtual void Unk_06();                 // 06
		virtual void Unk_07();                 // 07
		virtual void Lock();                   // 08 - PDB: hkMemoryMeshVertexBuffer::lock(hkMeshVertexBuffer::LockInput&,hkMeshVertexBuffer::LockedVertices&)
		virtual void PartialLock();            // 09 - PDB: hkMemoryMeshVertexBuffer::partialLock(hkMeshVertexBuffer::LockInput&,hkMeshVertexBuffer::PartialLockInput&,hkMeshVertexBuffer::LockedVertices&)
		virtual void GetElementVectorArray();  // 0A - PDB: hkMemoryMeshVertexBuffer::getElementVectorArray(hkMeshVertexBuffer::LockedVertices&,int,float*)
		virtual void SetElementVectorArray();  // 0B - PDB: hkMemoryMeshVertexBuffer::setElementVectorArray(hkMeshVertexBuffer::LockedVertices&,int,float*)
		virtual void GetElementIntArray();     // 0C - PDB: hkMemoryMeshVertexBuffer::getElementIntArray(hkMeshVertexBuffer::LockedVertices&,int,int*)
		virtual void SetElementIntArray();     // 0D - PDB: hkMemoryMeshVertexBuffer::setElementIntArray(hkMeshVertexBuffer::LockedVertices&,int,int*)
		virtual void Unlock();                 // 0E - PDB: hkMultipleVertexBuffer::unlock(hkMeshVertexBuffer::LockedVertices&)
	};
	static_assert(sizeof(hkMeshVertexBuffer) == 0x10);

	/**
	 * A hkMeshVertexBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshVertexBuffer };

		// members
		std::uint8_t unk10[0x1A8];  // 10
	};
	static_assert(sizeof(hkMemoryMeshVertexBuffer) == 0x1B8);

	/**
	 * A hkMeshVertexBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMultipleVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMultipleVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMultipleVertexBuffer };

		// members
		std::uint8_t unk10[0x150];  // 10
	};
	static_assert(sizeof(hkMultipleVertexBuffer) == 0x160);
}
