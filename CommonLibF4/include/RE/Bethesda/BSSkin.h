#pragma once

// BSSkin — Fallout 4 skinning system (replaces NiSkinInstance)
//
// BSSkin::Instance is the per-geometry skinning data, holding bone arrays,
// skin-to-bone transforms, and the BSSkin::BoneData reference.
//
// BSSkin::BoneData holds per-bone skinning transforms (skin-to-bone matrices)
// with bounding sphere data per bone.
//
// STRUCT LAYOUTS VERIFIED via Ghidra decompilation (2026-03-31):
//   - BSSkin::Instance constructor: 0x141c33670
//   - BSSkin::Instance destructor:  0x141c33740
//   - BSSkin::Instance factory:     0x141c335e0 (allocates 0xC0 bytes, align 0x10)
//   - BSSkin::Instance::LoadBinary: 0x141c33050, 0x141c34070
//   - BSSkin::BoneData constructor: 0x141c35140
//   - BSSkin::BoneData factory:     0x141c32f30
//   - GetSkinnedVertex:             0x141cdaa10
//   - ApplySkinningToGeometry:      0x141db2be0
//
// Constructor analysis (0x141c33670):
//   FUN_141b93950 initializes a simple {ptr(8), count(4)} array struct (NOT NiTArray).
//   FUN_141b93680 initializes a single uint32 field.
//   These are lightweight Bethesda-specific array wrappers, NOT NiTObjectArray.
//
// NOTE: FO4 uses BSSkin::Instance (NOT NiSkinInstance) for BSTriShape.
// The skinInstance pointer in BSTriShape at VR offset +0x180 points to
// BSSkin::Instance (vtable 0x142e59a48), NOT NiSkinInstance.

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	struct BSFlattenedBoneRef;
	class NiAVObject;
	class NiNode;

	namespace BSSkin
	{
		/// BSSkin::BoneData — per-bone skinning transform data.
		///
		/// Contains an array of per-bone entries (0x50 bytes each) with:
		///   - Bounding sphere center (for culling)
		///   - 3x4 skin-to-bone matrix (rotation + translation)
		///   - Scale factor
		///
		/// Vtable: 0x142e598e8
		/// Constructor: 0x141c35140
		/// Factory: 0x141c32f30
		/// AllocateTransforms: 0x141c357b0
		class BoneData : public NiObject
		{
		public:
			/// One bone's entry.
			struct BoneTransform
			{
				// members
				NiBound     bound;       // 00 — of the vertices the bone moves, in the bone's space
				NiTransform skinToBone;  // 10
			};
			static_assert(sizeof(BoneTransform) == 0x50);

			// members
			BSTAlignedArray<BoneTransform, 0x10> transforms;  // 10 — one for each bone of the skin
		};
		static_assert(offsetof(BoneData, transforms) == 0x10);
		static_assert(sizeof(BoneData) == 0x28);

		/// BSSkin::Instance — per-geometry skinning instance data.
		///
		/// Memory layout: 0xC0 bytes (factory at 0x141c335e0 allocates 0xC0, align 0x10).
		/// Vtable: 0x142e59a48
		/// Constructor: 0x141c33670
		/// Destructor: 0x141c33740
		///
		/// Internal array types are NOT NiTObjectArray — they are lightweight
		/// Bethesda-specific {ptr, count} structs initialized by FUN_141b93950.
		/// FUN_141b93950 writes: *ptr = 0 (8 bytes), *(uint32*)(ptr+8) = 0 (4 bytes).
		///
		/// Access from BSTriShape:
		///   auto* skinInst = *reinterpret_cast<BSSkin::Instance**>(
		///       reinterpret_cast<uintptr_t>(triShape) + 0x180);  // VR offset
		class Instance : public NiObject
		{
		public:
			/**
			 * The skin's bones. Null for a bone that only the flattened bone tree holds.
			 */
			[[nodiscard]] BSTArray<NiAVObject*>& GetBones() noexcept { return bones; }

			/**
			 * The world transform of each bone.
			 */
			[[nodiscard]] BSTArray<NiTransform*>& GetBoneWorldTransforms() noexcept { return worldTransforms; }

			/**
			 * Copies a scale for each of the skin's bones into it.
			 */
			void SetScales(const NiPoint3A* a_scales, std::uint32_t a_count)
			{
				using func_t = decltype(&Instance::SetScales);
				static REL::Relocation<func_t> func{ REL::RelocationID(1175284, 2270472) };  // VR: tested
				return func(this, a_scales, a_count);
			}

			/**
			 * Makes nodes for the bones that only the flattened bone tree holds.
			 */
			void MakeBonesReal()
			{
				using func_t = decltype(&Instance::MakeBonesReal);
				static REL::Relocation<func_t> func{ REL::RelocationID(497936, 2270470) };  // VR: tested
				return func(this);
			}

			/**
			 * The bone's node, or the bone tree and the bone's index in it; false when neither is found.
			 */
			[[nodiscard]] bool GetFlattenedBoneReference(std::uint32_t a_bone, BSFlattenedBoneRef& a_ref)
			{
				using func_t = decltype(&Instance::GetFlattenedBoneReference);
				static REL::Relocation<func_t> func{ REL::RelocationID(73083, 2270469) };  // VR: tested
				return func(this, a_bone, a_ref);
			}

			// Fits a_bound around the skin's bones in their current world transforms.
			void UpdateModelBound(NiBound& a_bound)
			{
				using func_t = decltype(&Instance::UpdateModelBound);
				static REL::Relocation<func_t> func{ REL::RelocationID(1084965, 2270467) };  // VR: checked
				return func(this, a_bound);
			}

			BSTArray<NiAVObject*>  bones;            // 10 - null for a bone that only the flattened bone tree holds
			BSTArray<NiTransform*> worldTransforms;  // 28

			// +0x40: Pointer to BSSkin::BoneData (shared skin-to-bone transforms)
			// GetSkinnedVertex accesses: *(ptr*)(skinInst + 0x40) → boneData+0x10
			NiPointer<BoneData> boneData;  // 40

			// +0x48: Root node of the skeleton this instance is bound to
			NiAVObject* rootNode;  // 48

			// +0x50: a NiPoint3A scale for each bone, or null: see SetScales
			void* boneWorldTransformBuffer;  // 50

			BSSpinLock processingBonesLock;  // 58

			// +0x60: Skin-to-root transform (NiTransform = 0x40 bytes in FO4-CommonLib)
			// Constructor loads identity matrix from DAT_ globals, scale = 1.0f at +0x9C
			NiTransform skinToRootTransform;  // 60 — ends at A0

			// +0xA0: Secondary bone world transforms buffer (released in dtor)
			void* boneWorldTransforms;  // A0
			void* secondaryBuffer;      // A8

			std::uint32_t numMatrices;    // B0
			std::uint32_t numRegisters;   // B4 - for each matrix
			std::uint32_t allocatedSize;  // B8 - of a matrix buffer, in bytes
			std::int32_t  sentinel;       // BC — initialized to -1 (0xFFFFFFFF) in ctor
		};
		static_assert(sizeof(Instance) == 0xC0);
	}
}
