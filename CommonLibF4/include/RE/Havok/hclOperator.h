#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclOperator :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclOperator };
		static constexpr auto VTABLE{ VTABLE::hclOperator };

		// add
		virtual void SpuSupported();                // 04 - PDB: hclBoneSpaceMeshMeshDeformOperator::spuSupported(hclClothInstance*)
		virtual void Unk_05();                      // 05
		virtual void NotifyPreExecution();          // 06 - PDB: hclSimulateOperator::notifyPreExecution(hclOperatorExecutionData&)
		virtual void GetBufferUsage();              // 07 - PDB: hclBlendSomeVerticesOperator::getBufferUsage(hclBufferUsageTracker&)
		virtual void GetTransformSetUsage();        // 08 - PDB: hclBoneSpaceSkinOperator::getTransformSetUsage(hclTransformSetUsageTracker&)
		virtual void Unk_09();                      // 09
		virtual void Unk_0A();                      // 0A
		virtual void _getOperatorTempMemorySize();  // 0B - PDB: hclSimulateOperator::_getOperatorTempMemorySize(hclClothInstance*)
		virtual void _prepareOperatorTempMemory();  // 0C - PDB: hclSimulateOperator::_prepareOperatorTempMemory(hclClothInstance*,void*)

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hclOperator) == 0x20);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBlendSomeVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBlendSomeVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclBlendSomeVerticesOperator };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclBlendSomeVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformOperator };

		// members
		std::uint8_t unk20[0x78];  // 20
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformOperator) == 0x98);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNOperator };

		// members
		std::uint8_t unk98[0x20];  // 98
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNTBOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNTBOperator };

		// members
		std::uint8_t unk98[0x20];  // 98
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNTBOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNTOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNTOperator };

		// members
		std::uint8_t unk98[0x20];  // 98
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNTOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPOperator };

		// members
		std::uint8_t unk98[0x20];  // 98
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPOperator) == 0xB8);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinOperator };

		// members
		std::uint8_t unk20[0x70];  // 20
	};
	static_assert(sizeof(hclBoneSpaceSkinOperator) == 0x90);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNOperator };

		// members
		std::uint8_t unk90[0x20];  // 90
	};
	static_assert(sizeof(hclBoneSpaceSkinPNOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNTBOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNTBOperator };

		// members
		std::uint8_t unk90[0x20];  // 90
	};
	static_assert(sizeof(hclBoneSpaceSkinPNTBOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNTOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNTOperator };

		// members
		std::uint8_t unk90[0x20];  // 90
	};
	static_assert(sizeof(hclBoneSpaceSkinPNTOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPOperator };

		// members
		std::uint8_t unk90[0x20];  // 90
	};
	static_assert(sizeof(hclBoneSpaceSkinPOperator) == 0xB0);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclCopyVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCopyVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclCopyVerticesOperator };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(hclCopyVerticesOperator) == 0x38);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclGatherAllVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclGatherAllVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclGatherAllVerticesOperator };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclGatherAllVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclGatherSomeVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclGatherSomeVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclGatherSomeVerticesOperator };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclGatherSomeVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclInputConvertOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclInputConvertOperator };
		static constexpr auto VTABLE{ VTABLE::hclInputConvertOperator };

		// members
		std::uint8_t unk20[0x38];  // 20
	};
	static_assert(sizeof(hclInputConvertOperator) == 0x58);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclMeshBoneDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMeshBoneDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclMeshBoneDeformOperator };

		// members
		std::uint8_t unk20[0x28];  // 20
	};
	static_assert(sizeof(hclMeshBoneDeformOperator) == 0x48);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclMeshMeshDeformOperator };

		// members
		std::uint8_t unk20[0x48];  // 20
	};
	static_assert(sizeof(hclMeshMeshDeformOperator) == 0x68);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclMoveParticlesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMoveParticlesOperator };
		static constexpr auto VTABLE{ VTABLE::hclMoveParticlesOperator };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(hclMoveParticlesOperator) == 0x38);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformOperator };

		// members
		std::uint8_t unk20[0x88];  // 20
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformOperator) == 0xA8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNOperator };

		// members
		std::uint8_t unkA8[0x20];  // A8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNTBOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNTBOperator };

		// members
		std::uint8_t unkA8[0x20];  // A8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNTBOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNTOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNTOperator };

		// members
		std::uint8_t unkA8[0x20];  // A8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNTOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPOperator };

		// members
		std::uint8_t unkA8[0x20];  // A8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPOperator) == 0xC8);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinOperator };

		// members
		std::uint8_t unk20[0x80];  // 20
	};
	static_assert(sizeof(hclObjectSpaceSkinOperator) == 0xA0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNOperator };

		// members
		std::uint8_t unkA0[0x20];  // A0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNTBOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNTBOperator };

		// members
		std::uint8_t unkA0[0x20];  // A0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNTBOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNTOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNTOperator };

		// members
		std::uint8_t unkA0[0x20];  // A0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNTOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPOperator };

		// members
		std::uint8_t unkA0[0x20];  // A0
	};
	static_assert(sizeof(hclObjectSpaceSkinPOperator) == 0xC0);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclOutputConvertOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclOutputConvertOperator };
		static constexpr auto VTABLE{ VTABLE::hclOutputConvertOperator };

		// members
		std::uint8_t unk20[0x38];  // 20
	};
	static_assert(sizeof(hclOutputConvertOperator) == 0x58);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSimpleMeshBoneDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimpleMeshBoneDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclSimpleMeshBoneDeformOperator };

		// members
		std::uint8_t unk20[0x28];  // 20
	};
	static_assert(sizeof(hclSimpleMeshBoneDeformOperator) == 0x48);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSimulateOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimulateOperator };
		static constexpr auto VTABLE{ VTABLE::hclSimulateOperator };

		// members
		std::uint8_t unk20[0x28];  // 20
	};
	static_assert(sizeof(hclSimulateOperator) == 0x48);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclSkinOperator };

		// members
		std::uint8_t unk20[0x58];  // 20
	};
	static_assert(sizeof(hclSkinOperator) == 0x78);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclUpdateAllVertexFramesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclUpdateAllVertexFramesOperator };
		static constexpr auto VTABLE{ VTABLE::hclUpdateAllVertexFramesOperator };

		// members
		std::uint8_t unk20[0x70];  // 20
	};
	static_assert(sizeof(hclUpdateAllVertexFramesOperator) == 0x90);

	/**
	 * A hclOperator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclUpdateSomeVertexFramesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclUpdateSomeVertexFramesOperator };
		static constexpr auto VTABLE{ VTABLE::hclUpdateSomeVertexFramesOperator };

		// members
		std::uint8_t unk20[0xA0];  // 20
	};
	static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xC0);
}
