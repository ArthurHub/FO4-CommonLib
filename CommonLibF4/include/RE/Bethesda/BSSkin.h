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
			/// Per-bone transform entry (0x50 = 80 bytes per bone).
			/// Stored in a contiguous aligned array at boneData+0x10.
			struct BoneTransform
			{
				float boundingSphereCenter[3];  // 00 — bone-local bounding sphere center
				float pad0C;                    // 0C — padding (0)
				float skinToBone[12];           // 10 — 3x4 matrix: 3x3 rotation + translation
												//      [0-2]=row0, [3-5]=row1, [6-8]=row2, [9-11]=translate
				float pad40[3];                 // 40 — extra data
				float scale;                    // 4C — scale factor (default 1.0f)
			};
			static_assert(sizeof(BoneTransform) == 0x50);

			// members
			std::uintptr_t transformArrayData;  // 10 — pointer to BoneTransform array
			std::uint32_t  transformCount;      // 18 — the array's capacity, not the count
			std::uint32_t  pad1C;               // 1C
			std::uintptr_t secondaryData;       // 20 — the low half is the array's size: the number of bones
		};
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
			 * The skin's bones: the array at bonesData. Null for a bone that only the flattened bone tree holds.
			 */
			[[nodiscard]] BSTArray<NiAVObject*>& GetBones() noexcept { return *reinterpret_cast<BSTArray<NiAVObject*>*>(&bonesData); }

			/**
			 * The world transform of each bone: the array at boneWorldXformData.
			 */
			[[nodiscard]] BSTArray<NiTransform*>& GetBoneWorldTransforms() noexcept { return *reinterpret_cast<BSTArray<NiTransform*>*>(&boneWorldXformData); }

			/**
			 * Copies a scale for each of the skin's bones into it.
			 */
			void SetScales(const NiPoint3A* a_scales, std::uint32_t a_count)
			{
				using func_t = decltype(&Instance::SetScales);
				static REL::Relocation<func_t> func{ REL::RelocationID(1175284, 2270472) };  // VR: checked
				return func(this, a_scales, a_count);
			}

			/**
			 * Makes nodes for the bones that only the flattened bone tree holds.
			 */
			void MakeBonesReal()
			{
				using func_t = decltype(&Instance::MakeBonesReal);
				static REL::Relocation<func_t> func{ REL::RelocationID(497936, 2270470) };  // VR: checked
				return func(this);
			}

			/**
			 * The bone's node, or the bone tree and the bone's index in it; false when neither is found.
			 */
			[[nodiscard]] bool GetFlattenedBoneReference(std::uint32_t a_bone, BSFlattenedBoneRef& a_ref)
			{
				using func_t = decltype(&Instance::GetFlattenedBoneReference);
				static REL::Relocation<func_t> func{ REL::RelocationID(73083, 2270469) };  // VR: checked
				return func(this, a_bone, a_ref);
			}

			// Fits a_bound around the skin's bones in their current world transforms.
			void UpdateModelBound(NiBound& a_bound)
			{
				using func_t = decltype(&Instance::UpdateModelBound);
				static REL::Relocation<func_t> func{ REL::RelocationID(1084965, 2270467) };  // VR: tested
				return func(this, a_bound);
			}

			// +0x10: the bones, a BSTArray<NiAVObject*>: see GetBones
			// GetSkinnedVertex reads: *(ptr*)(skinInst + 0x28) + boneIdx * 8
			// Note: GetSkinnedVertex uses +0x28 which reads bones.data for bone lookups
			void*         bonesData;   // 10 — pointer to bone NiNode* array
			std::uint32_t bonesCount;  // 18 — the array's capacity, not the count
			std::uint32_t pad1C;       // 1C

			std::uint32_t bonesCapacity;  // 20 — the array's size: the number of bones
			std::uint32_t pad24;          // 24

			// +0x28: the bones' world transforms, a BSTArray<NiTransform*>: see GetBoneWorldTransforms
			void*         boneWorldXformData;   // 28 — pointer to bone world transform array
			std::uint32_t boneWorldXformCount;  // 30 — the array's capacity, not the count
			std::uint32_t pad34;                // 34

			std::uint32_t boneWorldXformCapacity;  // 38 — the array's size
			std::uint32_t pad3C;                   // 3C

			// +0x40: Pointer to BSSkin::BoneData (shared skin-to-bone transforms)
			// GetSkinnedVertex accesses: *(ptr*)(skinInst + 0x40) → boneData+0x10
			NiPointer<BoneData> boneData;  // 40

			// +0x48: Root node of the skeleton this instance is bound to
			NiAVObject* rootNode;  // 48

			// +0x50: a NiPoint3A scale for each bone, or null: see SetScales
			void* boneWorldTransformBuffer;  // 50

			std::uint32_t unk58;  // 58 — set to 0 in ctor
			std::uint32_t unk5C;  // 5C — set to 0 in ctor

			// +0x60: Skin-to-root transform (NiTransform = 0x40 bytes in FO4-CommonLib)
			// Constructor loads identity matrix from DAT_ globals, scale = 1.0f at +0x9C
			NiTransform skinToRootTransform;  // 60 — ends at A0

			// +0xA0: Secondary bone world transforms buffer (released in dtor)
			void* boneWorldTransforms;  // A0
			void* secondaryBuffer;      // A8

			std::uint8_t  padB0[0x08];  // B0
			std::uint32_t unkB8;        // B8 — set to 0 in ctor
			std::int32_t  sentinel;     // BC — initialized to -1 (0xFFFFFFFF) in ctor
		};
		static_assert(sizeof(Instance) == 0xC0);
	}
}
