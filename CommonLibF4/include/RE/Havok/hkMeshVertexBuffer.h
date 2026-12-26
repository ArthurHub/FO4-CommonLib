#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMeshSection.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkMemoryMeshVertexBuffer;
	class hkMeshVertexBuffer;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshVertexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMeshVertexBuffer };

		struct LockedVertices;

		/**
		 * Which vertices Lock is asked for, and what for.
		 */
		struct LockInput
		{
		public:
			// members
			std::int32_t  startVertex{ 0 };           // 00
			std::int32_t  numVertices{ -1 };          // 04 - -1: all from the start on
			hkBool        noWait{ false };            // 08 - fail instead of waiting for the one who has the lock
			hkBool        contiguousAccess{ false };  // 09
			std::uint32_t lockFlags{ 0 };             // 0C - of Flags
		};
		static_assert(sizeof(LockInput) == 0x10);

		/**
		 * The elements PartialLock is asked for.
		 */
		struct PartialLockInput
		{
		public:
			// members
			std::int32_t numLockFlags;        // 00
			std::int32_t elementIndices[32];  // 04
			std::uint8_t lockFlags[32];       // 84
		};
		static_assert(sizeof(PartialLockInput) == 0xA4);

		enum class Flags : std::uint32_t
		{
			kRead = 1u << 0,
			kWrite = 1u << 1,
			kReadWrite = 3,
			kWriteDiscard = 1u << 2,
			kElementArray = 1u << 3
		};

		enum class LockResult : std::int32_t
		{
			kFailure = 0,
			kSuccess = 1,
			kInUse = 2
		};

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
	 * A hkMeshVertexBuffer of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshVertexBuffer };

		// members
		hkVertexFormat        format;              // 10
		std::int32_t          elementOffsets[32];  // 114
		hkArray<std::uint8_t> memory;              // 198
		std::int32_t          vertexStride;        // 1A8
		hkBool                locked;              // 1AC
		std::int32_t          numVertices;         // 1B0
		hkBool                isBigEndian;         // 1B4
		hkBool                isSharable;          // 1B5
	};
	static_assert(sizeof(hkMemoryMeshVertexBuffer) == 0x1B8);

	/**
	 * A hkMeshVertexBuffer of the engine's.
	 */
	class __declspec(novtable) hkMultipleVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMultipleVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMultipleVertexBuffer };

		struct ElementInfo
		{
		public:
			// members
			std::uint8_t vertexBufferIndex;  // 00
			std::uint8_t elementIndex;       // 01
		};
		static_assert(sizeof(ElementInfo) == 0x2);

		struct LockedElement
		{
		public:
			// members
			std::uint8_t vertexBufferIndex;  // 00
			std::uint8_t elementIndex;       // 01
			std::uint8_t lockedBufferIndex;  // 02
			std::uint8_t vertexFormatIndex;  // 03
			std::uint8_t lockFlags;          // 04
			std::uint8_t outputBufferIndex;  // 05
			std::int8_t  emulatedIndex;      // 06
		};
		static_assert(sizeof(LockedElement) == 0x7);

		struct VertexBufferInfo
		{
		public:
			// members
			hkMeshVertexBuffer* vertexBuffer;    // 00
			void*               lockedVertices;  // 08
			hkBool              isLocked;        // 10
		};
		static_assert(sizeof(VertexBufferInfo) == 0x18);

		// members
		hkVertexFormat                     vertexFormat;          // 10
		hkArray<LockedElement>             lockedElements;        // 118
		hkRefPtr<hkMemoryMeshVertexBuffer> lockedBuffer;          // 128
		hkArray<ElementInfo>               elementInfos;          // 130
		hkArray<VertexBufferInfo>          vertexBufferInfos;     // 140
		std::int32_t                       numVertices;           // 150
		hkBool                             isLocked;              // 154
		std::uint32_t                      updateCount;           // 158
		hkBool                             writeLock;             // 15C
		hkBool                             isSharable;            // 15D
		hkBool                             constructionComplete;  // 15E
	};
	static_assert(sizeof(hkMultipleVertexBuffer) == 0x160);
}
