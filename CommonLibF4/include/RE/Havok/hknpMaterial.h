#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkFreeListArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSignal.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hknpMaterialId.h"

namespace RE
{
	class hknpSurfaceVelocity;

	/**
	 * How a body's surface behaves. A new one is Havok's default; after a change to a field that flags names, call
	 * UpdateFlags. hknpMaterialLibrary::AddEntry does that itself.
	 */
	struct hknpMaterial
	{
	public:
		enum class TriggerType : std::uint8_t
		{
			kNone = 0,
			kBroadPhase = 1,
			kNarrowPhase = 2,
			kContactSolver = 3
		};

		enum class CombinePolicy : std::uint8_t
		{
			kAvg = 0,  // the geometric mean: the root of a * b
			kMin = 1,
			kMax = 2
		};

		enum class MassChangerCategory : std::uint8_t
		{
			kIgnore = 0,
			kDebris = 1,
			kHeavy = 2
		};

		// The bits UpdateFlags sets.
		enum FlagsEnum : std::uint32_t
		{
			kEnableRestitution = 1u << 20,
			kEnableTriggerVolume = 1u << 21,
			kEnableImpulseClipping = 1u << 22,
			kEnableMassChanger = 1u << 23,
			kEnableSoftContacts = 1u << 24,
			kEnableSurfaceVelocity = 1u << 25
		};

		/**
		 * The free slots of the library are linked through isExclusive.
		 */
		struct FreeListArrayOperations
		{
		public:
			static void                        SetEmpty(hknpMaterial& a_element, std::uint32_t a_next) { a_element.isExclusive = a_next; }
			[[nodiscard]] static std::uint32_t GetNext(const hknpMaterial& a_element) { return a_element.isExclusive; }
		};

		hknpMaterial()
		{
			using func_t = hknpMaterial* (*)(hknpMaterial*);
			static REL::Relocation<func_t> func{ REL::RelocationID(610291, 2255587) };  // VR: tested
			func(this);
		}

		hknpMaterial(const hknpMaterial& a_rhs)
		{
			using func_t = hknpMaterial* (*)(hknpMaterial*, const hknpMaterial&);
			static REL::Relocation<func_t> func{ REL::RelocationID(862311, 2255589) };  // VR: checked
			func(this, a_rhs);
		}

		hknpMaterial& operator=(const hknpMaterial&) = delete;

		/**
		 * Sets the bits of FlagsEnum by the fields they stand for.
		 */
		void UpdateFlags()
		{
			using func_t = void (*)(hknpMaterial*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1474174, 2255590) };  // VR: checked
			func(this);
		}

		// members
		hkStringPtr                               name;                                                    // 00
		std::uint32_t                             isExclusive;                                             // 08 - not shared with a body that wants an equal one
		std::uint32_t                             flags;                                                   // 0C
		hkEnum<TriggerType, std::uint8_t>         triggerType;                                             // 10
		hkUFloat8                                 triggerManifoldTolerance;                                // 11
		hkHalf                                    dynamicFriction;                                         // 12
		hkHalf                                    staticFriction;                                          // 14
		hkHalf                                    restitution;                                             // 16
		hkEnum<CombinePolicy, std::uint8_t>       frictionCombinePolicy;                                   // 18
		hkEnum<CombinePolicy, std::uint8_t>       restitutionCombinePolicy;                                // 19
		hkHalf                                    weldingTolerance;                                        // 1A
		float                                     maxContactImpulse;                                       // 1C
		float                                     fractionOfClippedImpulseToApply;                         // 20
		hkEnum<MassChangerCategory, std::uint8_t> massChangerCategory;                                     // 24
		hkHalf                                    massChangerHeavyObjectFactor;                            // 26
		hkHalf                                    softContactForceFactor;                                  // 28
		hkHalf                                    softContactDampFactor;                                   // 2A
		hkUFloat8                                 softContactSeperationVelocity;                           // 2C - Havok's spelling
		hknpSurfaceVelocity*                      surfaceVelocity;                                         // 30
		hkHalf                                    disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;  // 38
		std::uint64_t                             userData;                                                // 40
		hkBool                                    isShared;                                                // 48
	};
	static_assert(sizeof(hknpMaterial) == 0x50);

	/**
	 * A world's materials, by hknpMaterialId.
	 */
	class __declspec(novtable) hknpMaterialLibrary :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaterialLibrary };
		static constexpr auto VTABLE{ VTABLE::hknpMaterialLibrary };

		/**
		 * Adds a copy of the material, or gives the ID of an equal one that isn't exclusive. 0xFFFF when another material has
		 * its name. For the world's thread: the array can move.
		 */
		hknpMaterialId AddEntry(const hknpMaterial& a_material)
		{
			using func_t = hknpMaterialId* (*)(hknpMaterialLibrary*, hknpMaterialId*, const hknpMaterial&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1256936, 2255596) };  // VR: tested
			hknpMaterialId                 result{ 0xFFFF };
			func(this, &result, a_material);
			return result;
		}

		/**
		 * Copies a_material over an entry, with its flags updated, and tells the world, which rebuilds the collision caches of
		 * the bodies that have it at the next step: friction and restitution are read when a contact begins.
		 */
		void UpdateEntry(hknpMaterialId a_id, const hknpMaterial& a_material)
		{
			using func_t = decltype(&hknpMaterialLibrary::UpdateEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(790838, 2255598) };  // VR: tested
			return func(this, a_id, a_material);
		}

		/**
		 * The material with this name, or 0xFFFF.
		 */
		[[nodiscard]] hknpMaterialId FindEntryByName(const char* a_name) const
		{
			using func_t = hknpMaterialId* (*)(const hknpMaterialLibrary*, hknpMaterialId*, const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(510860, 2255600) };  // VR: tested
			hknpMaterialId                 result{ 0xFFFF };
			func(this, &result, a_name);
			return result;
		}

		// members
		hkSignal1<hknpMaterialId>                                                               materialAddedSignal;     // 10
		hkSignal1<hknpMaterialId>                                                               materialModifiedSignal;  // 18
		hkSignal1<hknpMaterialId>                                                               materialRemovedSignal;   // 20
		hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> entries;                 // 28
	};
	static_assert(sizeof(hknpMaterialLibrary) == 0x40);
}
