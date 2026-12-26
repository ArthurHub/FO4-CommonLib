#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkIndexedTransformSet;
	class hkMeshShape;
	class hkMeshVertexBuffer;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshBody :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshBody };
		static constexpr auto VTABLE{ VTABLE::hkMeshBody };

		enum class PickDataIdentifier : std::int32_t
		{
			kRigidBodyWithBreakableBody = 1,
			kUser = 4096
		};

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_12();  // 12
		virtual void Unk_11();  // 11
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14
	};
	static_assert(sizeof(hkMeshBody) == 0x10);

	/**
	 * A hkMeshBody of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshBody :
		public hkMeshBody  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshBody };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshBody };

		// members
		hkMatrix4f                      transform;      // 10
		hkRefPtr<hkIndexedTransformSet> transformSet;   // 50
		hkRefPtr<hkMeshShape>           shape;          // 58
		hkArray<hkMeshVertexBuffer*>    vertexBuffers;  // 60
		hkStringPtr                     name;           // 70
	};
	static_assert(sizeof(hkMemoryMeshBody) == 0x80);
}
