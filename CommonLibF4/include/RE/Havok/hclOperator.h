#pragma once

#include "RE/Havok/hclBoneSpaceDeformer.h"
#include "RE/Havok/hclBufferLayout.h"
#include "RE/Havok/hclObjectSpaceDeformer.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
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
		hkStringPtr   name;  // 10
		std::uint32_t type;  // 18
	};
	static_assert(sizeof(hclOperator) == 0x20);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclBlendSomeVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBlendSomeVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclBlendSomeVerticesOperator };

		enum class VectorContext : std::int32_t
		{
			kPosition = 0,
			kDirection = 1
		};

		struct BlendEntry
		{
		public:
			// members
			std::uint16_t vertexIndex;  // 00
			float         blendWeight;  // 04
		};
		static_assert(sizeof(BlendEntry) == 0x8);

		// members
		hkArray<BlendEntry> blendEntries;     // 20
		std::uint32_t       bufferIdx_A;      // 30
		std::uint32_t       bufferIdx_B;      // 34
		std::uint32_t       bufferIdx_C;      // 38
		hkBool              blendNormals;     // 3C
		hkBool              blendTangents;    // 3D
		hkBool              blendBitangents;  // 3E
	};
	static_assert(sizeof(hclBlendSomeVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformOperator };

		enum class ScaleNormalBehaviour : std::uint32_t
		{
			kIgnore = 0,
			kApply = 1,
			kInvert = 2
		};

		// members
		std::uint32_t                               inputBufferIdx;        // 20
		std::uint32_t                               outputBufferIdx;       // 24
		hkEnum<ScaleNormalBehaviour, std::uint32_t> scaleNormalBehaviour;  // 28
		hkArray<std::uint16_t>                      inputTrianglesSubset;  // 30
		hclBoneSpaceDeformer                        boneSpaceDeformer;     // 40
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformOperator) == 0x98);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N>         localPNs;          // 98
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N> localUnpackedPNs;  // A8
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNTBOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNTBOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N::T::B>         localPNTBs;          // 98
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N::T::B> localUnpackedPNTBs;  // A8
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNTBOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPNTOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPNTOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N::T>         localPNTs;          // 98
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N::T> localUnpackedPNTs;  // A8
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPNTOperator) == 0xB8);

	/**
	 * A hclBoneSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceMeshMeshDeformPOperator :
		public hclBoneSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceMeshMeshDeformPOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceMeshMeshDeformPOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP>         localPs;          // 98
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP> localUnpackedPs;  // A8
	};
	static_assert(sizeof(hclBoneSpaceMeshMeshDeformPOperator) == 0xB8);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinOperator };

		// members
		hkArray<std::uint16_t> transformSubset;    // 20
		std::uint32_t          outputBufferIndex;  // 30
		std::uint32_t          transformSetIndex;  // 34
		hclBoneSpaceDeformer   boneSpaceDeformer;  // 38
	};
	static_assert(sizeof(hclBoneSpaceSkinOperator) == 0x90);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N>         localPNs;          // 90
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N> localUnpackedPNs;  // A0
	};
	static_assert(sizeof(hclBoneSpaceSkinPNOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNTBOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNTBOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N::T::B>         localPNTBs;          // 90
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N::T::B> localUnpackedPNTBs;  // A0
	};
	static_assert(sizeof(hclBoneSpaceSkinPNTBOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPNTOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPNTOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP::N::T>         localPNTs;          // 90
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP::N::T> localUnpackedPNTs;  // A0
	};
	static_assert(sizeof(hclBoneSpaceSkinPNTOperator) == 0xB0);

	/**
	 * A hclBoneSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclBoneSpaceSkinPOperator :
		public hclBoneSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBoneSpaceSkinPOperator };
		static constexpr auto VTABLE{ VTABLE::hclBoneSpaceSkinPOperator };

		// members
		hkArray<hclBoneSpaceDeformer::LocalBlockP>         localPs;          // 90
		hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP> localUnpackedPs;  // A0
	};
	static_assert(sizeof(hclBoneSpaceSkinPOperator) == 0xB0);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclCopyVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCopyVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclCopyVerticesOperator };

		// members
		std::uint32_t inputBufferIdx;    // 20
		std::uint32_t outputBufferIdx;   // 24
		std::uint32_t numberOfVertices;  // 28
		std::uint32_t startVertexIn;     // 2C
		std::uint32_t startVertexOut;    // 30
		hkBool        copyNormals;       // 34
	};
	static_assert(sizeof(hclCopyVerticesOperator) == 0x38);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclGatherAllVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclGatherAllVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclGatherAllVerticesOperator };

		// members
		hkArray<std::int16_t> vertexInputFromVertexOutput;  // 20
		std::uint32_t         inputBufferIdx;               // 30
		std::uint32_t         outputBufferIdx;              // 34
		hkBool                gatherNormals;                // 38
		hkBool                partialGather;                // 39
	};
	static_assert(sizeof(hclGatherAllVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclGatherSomeVerticesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclGatherSomeVerticesOperator };
		static constexpr auto VTABLE{ VTABLE::hclGatherSomeVerticesOperator };

		struct VertexPair
		{
		public:
			// members
			std::uint16_t indexInput;   // 00
			std::uint16_t indexOutput;  // 02
		};
		static_assert(sizeof(VertexPair) == 0x4);

		// members
		hkArray<VertexPair> vertexPairs;      // 20
		std::uint32_t       inputBufferIdx;   // 30
		std::uint32_t       outputBufferIdx;  // 34
		hkBool              gatherNormals;    // 38
	};
	static_assert(sizeof(hclGatherSomeVerticesOperator) == 0x40);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclInputConvertOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclInputConvertOperator };
		static constexpr auto VTABLE{ VTABLE::hclInputConvertOperator };

		// members
		std::uint32_t            userBufferIndex;    // 20
		std::uint32_t            shadowBufferIndex;  // 24
		hclRuntimeConversionInfo conversionInfo;     // 28
	};
	static_assert(sizeof(hclInputConvertOperator) == 0x58);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclMeshBoneDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMeshBoneDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclMeshBoneDeformOperator };

		struct TriangleBonePair
		{
		public:
			// members
			hkMatrix4f    localBoneTransform;  // 00
			float         weight;              // 40
			std::uint16_t triangleIndex;       // 44
		};
		static_assert(sizeof(TriangleBonePair) == 0x50);

		// members
		std::uint32_t             inputBufferIdx;            // 20
		std::uint32_t             outputTransformSetIdx;     // 24
		hkArray<TriangleBonePair> triangleBonePairs;         // 28
		hkArray<std::uint16_t>    triangleBoneStartForBone;  // 38
	};
	static_assert(sizeof(hclMeshBoneDeformOperator) == 0x48);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclMeshMeshDeformOperator };

		enum class ScaleNormalBehaviour : std::uint32_t
		{
			kIgnore = 0,
			kApply = 1,
			kInvert = 2
		};

		struct TriangleVertexPair
		{
		public:
			// members
			hkVector4f    localPosition;  // 00
			hkVector4f    localNormal;    // 10 - default 0, 0, 1, 0
			std::uint16_t triangleIndex;  // 20
			float         weight;         // 24
		};
		static_assert(sizeof(TriangleVertexPair) == 0x30);

		// members
		hkArray<std::uint16_t>                      inputTrianglesSubset;          // 20
		hkArray<TriangleVertexPair>                 triangleVertexPairs;           // 30
		hkArray<std::uint16_t>                      triangleVertexStartForVertex;  // 40
		std::uint32_t                               inputBufferIdx;                // 50
		std::uint32_t                               outputBufferIdx;               // 54
		std::uint16_t                               startVertex;                   // 58
		std::uint16_t                               endVertex;                     // 5A
		hkEnum<ScaleNormalBehaviour, std::uint32_t> scaleNormalBehaviour;          // 5C
		hkBool                                      deformNormals;                 // 60
		hkBool                                      partialDeform;                 // 61
	};
	static_assert(sizeof(hclMeshMeshDeformOperator) == 0x68);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclMoveParticlesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclMoveParticlesOperator };
		static constexpr auto VTABLE{ VTABLE::hclMoveParticlesOperator };

		enum class ForceUpgrade610 : std::int32_t
		{
			kHclForceUpgrade610 = 0
		};

		struct VertexParticlePair
		{
		public:
			// members
			std::uint16_t vertexIndex;    // 00
			std::uint16_t particleIndex;  // 02
		};
		static_assert(sizeof(VertexParticlePair) == 0x4);

		// members
		hkArray<VertexParticlePair> vertexParticlePairs;  // 20
		std::uint32_t               simClothIndex;        // 30
		std::uint32_t               refBufferIdx;         // 34
	};
	static_assert(sizeof(hclMoveParticlesOperator) == 0x38);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformOperator };

		enum class ScaleNormalBehaviour : std::uint32_t
		{
			kIgnore = 0,
			kApply = 1,
			kInvert = 2
		};

		// members
		std::uint32_t                               inputBufferIdx;              // 20
		std::uint32_t                               outputBufferIdx;             // 24
		hkEnum<ScaleNormalBehaviour, std::uint32_t> scaleNormalBehaviour;        // 28
		hkArray<std::uint16_t>                      inputTrianglesSubset;        // 30
		hkArray<hkMatrix4f>                         triangleFromMeshTransforms;  // 40
		hclObjectSpaceDeformer                      objectSpaceDeformer;         // 50
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformOperator) == 0xA8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N>         localPNs;          // A8
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N> localUnpackedPNs;  // B8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNTBOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNTBOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N::T::B>         localPNTBs;          // A8
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N::T::B> localUnpackedPNTBs;  // B8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNTBOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPNTOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPNTOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N::T>         localPNTs;          // A8
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N::T> localUnpackedPNTs;  // B8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPNTOperator) == 0xC8);

	/**
	 * A hclObjectSpaceMeshMeshDeformOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceMeshMeshDeformPOperator :
		public hclObjectSpaceMeshMeshDeformOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceMeshMeshDeformPOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceMeshMeshDeformPOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP>         localPs;          // A8
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP> localUnpackedPs;  // B8
	};
	static_assert(sizeof(hclObjectSpaceMeshMeshDeformPOperator) == 0xC8);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinOperator };

		// members
		hkArray<hkMatrix4f>    boneFromSkinMeshTransforms;  // 20
		hkArray<std::uint16_t> transformSubset;             // 30
		std::uint32_t          outputBufferIndex;           // 40
		std::uint32_t          transformSetIndex;           // 44
		hclObjectSpaceDeformer objectSpaceDeformer;         // 48
	};
	static_assert(sizeof(hclObjectSpaceSkinOperator) == 0xA0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N>         localPNs;          // A0
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N> localUnpackedPNs;  // B0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNTBOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNTBOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNTBOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N::T::B>         localPNTBs;          // A0
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N::T::B> localUnpackedPNTBs;  // B0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNTBOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPNTOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPNTOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPNTOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP::N::T>         localPNTs;          // A0
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP::N::T> localUnpackedPNTs;  // B0
	};
	static_assert(sizeof(hclObjectSpaceSkinPNTOperator) == 0xC0);

	/**
	 * A hclObjectSpaceSkinOperator of the engine's.
	 */
	class __declspec(novtable) hclObjectSpaceSkinPOperator :
		public hclObjectSpaceSkinOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclObjectSpaceSkinPOperator };
		static constexpr auto VTABLE{ VTABLE::hclObjectSpaceSkinPOperator };

		// members
		hkArray<hclObjectSpaceDeformer::LocalBlockP>         localPs;          // A0
		hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP> localUnpackedPs;  // B0
	};
	static_assert(sizeof(hclObjectSpaceSkinPOperator) == 0xC0);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclOutputConvertOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclOutputConvertOperator };
		static constexpr auto VTABLE{ VTABLE::hclOutputConvertOperator };

		// members
		std::uint32_t            userBufferIndex;    // 20
		std::uint32_t            shadowBufferIndex;  // 24
		hclRuntimeConversionInfo conversionInfo;     // 28
	};
	static_assert(sizeof(hclOutputConvertOperator) == 0x58);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclSimpleMeshBoneDeformOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimpleMeshBoneDeformOperator };
		static constexpr auto VTABLE{ VTABLE::hclSimpleMeshBoneDeformOperator };

		struct TriangleBonePair
		{
		public:
			// members
			std::uint16_t boneOffset;      // 00
			std::uint16_t triangleOffset;  // 02
		};
		static_assert(sizeof(TriangleBonePair) == 0x4);

		// members
		std::uint32_t             inputBufferIdx;         // 20
		std::uint32_t             outputTransformSetIdx;  // 24
		hkArray<TriangleBonePair> triangleBonePairs;      // 28
		hkArray<hkMatrix4f>       localBoneTransforms;    // 38
	};
	static_assert(sizeof(hclSimpleMeshBoneDeformOperator) == 0x48);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclSimulateOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimulateOperator };
		static constexpr auto VTABLE{ VTABLE::hclSimulateOperator };

		// members
		std::uint32_t         simClothIndex;             // 20
		std::uint32_t         subSteps;                  // 24
		std::int32_t          numberOfSolveIterations;   // 28
		hkArray<std::int32_t> constraintExecution;       // 30
		hkBool                adaptConstraintStiffness;  // 40
	};
	static_assert(sizeof(hclSimulateOperator) == 0x48);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclSkinOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSkinOperator };
		static constexpr auto VTABLE{ VTABLE::hclSkinOperator };

		enum class BoneGroupSize : std::int32_t
		{
			k1 = 1,
			k4 = 4,
			k8 = 8,
			k16 = 16
		};

		struct BoneInfluence
		{
		public:
			// members
			std::uint8_t boneIndex;  // 00
			std::uint8_t weight;     // 01
		};
		static_assert(sizeof(BoneInfluence) == 0x2);

		// members
		hkArray<BoneInfluence> boneInfluences;               // 20
		hkArray<std::uint16_t> boneInfluenceStartPerVertex;  // 30
		hkArray<hkMatrix4f>    boneFromSkinMeshTransforms;   // 40
		hkArray<std::uint16_t> usedBoneGroupIds;             // 50
		hkBool                 skinPositions;                // 60
		hkBool                 skinNormals;                  // 61
		hkBool                 skinTangents;                 // 62
		hkBool                 skinBiTangents;               // 63
		std::uint32_t          inputBufferIndex;             // 64
		std::uint32_t          outputBufferIndex;            // 68
		std::uint32_t          transformSetIndex;            // 6C
		std::uint16_t          startVertex;                  // 70
		std::uint16_t          endVertex;                    // 72
		hkBool                 partialSkinning;              // 74
		hkBool                 dualQuaternionSkinning;       // 75
		std::uint8_t           boneGroupSize;                // 76
	};
	static_assert(sizeof(hclSkinOperator) == 0x78);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclUpdateAllVertexFramesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclUpdateAllVertexFramesOperator };
		static constexpr auto VTABLE{ VTABLE::hclUpdateAllVertexFramesOperator };

		// members
		hkArray<std::uint16_t> vertToNormalID;       // 20
		hkArray<std::uint8_t>  triangleFlips;        // 30
		hkArray<std::uint16_t> referenceVertices;    // 40
		hkArray<float>         tangentEdgeCosAngle;  // 50
		hkArray<float>         tangentEdgeSinAngle;  // 60
		hkArray<float>         biTangentFlip;        // 70
		std::uint32_t          bufferIdx;            // 80
		std::uint32_t          numUniqueNormalIDs;   // 84
		hkBool                 updateNormals;        // 88
		hkBool                 updateTangents;       // 89
		hkBool                 updateBiTangents;     // 8A
	};
	static_assert(sizeof(hclUpdateAllVertexFramesOperator) == 0x90);

	/**
	 * A hclOperator of the engine's.
	 */
	class __declspec(novtable) hclUpdateSomeVertexFramesOperator :
		public hclOperator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclUpdateSomeVertexFramesOperator };
		static constexpr auto VTABLE{ VTABLE::hclUpdateSomeVertexFramesOperator };

		struct Triangle
		{
		public:
			// members
			std::uint16_t indices[3];  // 00
		};
		static_assert(sizeof(Triangle) == 0x6);

		// members
		hkArray<Triangle>      involvedTriangles;                // 20
		hkArray<std::uint16_t> involvedVertices;                 // 30
		hkArray<std::uint16_t> selectionVertexToInvolvedVertex;  // 40
		hkArray<std::uint16_t> involvedVertexToNormalID;         // 50
		hkArray<std::uint8_t>  triangleFlips;                    // 60
		hkArray<std::uint16_t> referenceVertices;                // 70
		hkArray<float>         tangentEdgeCosAngle;              // 80
		hkArray<float>         tangentEdgeSinAngle;              // 90
		hkArray<float>         biTangentFlip;                    // A0
		std::uint32_t          bufferIdx;                        // B0
		std::uint32_t          numUniqueNormalIDs;               // B4
		hkBool                 updateNormals;                    // B8
		hkBool                 updateTangents;                   // B9
		hkBool                 updateBiTangents;                 // BA
	};
	static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xC0);
}
