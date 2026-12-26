#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	class BGSKeyword;
	class TESBoundObject;
	class TESObjectCELL;
	class TESObjectREFR;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAIWorldLocationHandle
	{
	public:
		static constexpr auto RTTI{ RTTI::IAIWorldLocationHandle };
		static constexpr auto VTABLE{ VTABLE::IAIWorldLocationHandle };

		// add
		virtual ~IAIWorldLocationHandle();  // 00
		virtual void AllocateLocation();    // 01 - PDB: BGSPackageDataObjectList::AllocateLocation(AIWorldLocationContext&)
		virtual void Unk_02();              // 02
		virtual void IsRefAtLocation();     // 03 - PDB: BGSPackageDataLocation::IsRefAtLocation(AIWorldLocationContext&,TESObjectREFR*)
	};
	static_assert(sizeof(IAIWorldLocationHandle) == 0x8);

	/**
	 * What a PackageLocation's place is near; the comment names the union member that says which one.
	 */
	enum class PACK_LOC_TYPE : std::int32_t
	{
		kNone = -1,
		kReference = 0,            // reference
		kCell = 1,                 // cell
		kPackageStart = 2,         // where the actor was when the package started
		kEditorLocation = 3,       // where the actor was placed
		kObject = 4,               // object
		kObjectType = 5,           // value, a PACKAGE_OBJECT_TYPE
		kLinkedReference = 6,      // keyword, null for the plain link
		kPackageLocation = 7,      // the running package's own location
		kRefAlias = 8,             // value, the alias's ID in the package's quest
		kLocationAlias = 9,        // value, the alias's ID
		kInterruptData = 10,       // interruptData
		kSelf = 12,                // the actor
		kEditorLocationCell = 13,  // the cell the actor was placed in
		kRefCollectionAlias = 14   // value, the alias's ID; collectionIndex picks the reference
	};

	/**
	 * A place a package names: what it is near, by type, and how far around it.
	 */
	class __declspec(novtable) PackageLocation :
		public IAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PackageLocation };
		static constexpr auto VTABLE{ VTABLE::PackageLocation };

		/**
		 * Makes a location on the game's heap with the engine's constructor: the editor location, radius 0. Null when the heap
		 * has no room. The caller deletes it: TESPackage::SetPackageLocation takes a copy.
		 */
		[[nodiscard]] static PackageLocation* Create()
		{
			auto* location = malloc<PackageLocation>();
			return location ? location->ctor() : nullptr;
		}

		/**
		 * Changes the type and empties the union and collectionIndex; the same type again changes nothing.
		 */
		void SetLocType(PACK_LOC_TYPE a_type)
		{
			using func_t = decltype(&PackageLocation::SetLocType);
			static REL::Relocation<func_t> func{ REL::RelocationID(414560, 2211916) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Makes this the place of a reference: the type and its handle. The radius stays.
		 */
		void SetLocReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PackageLocation::SetLocReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1530938, 2211923) };  // VR: tested
			return func(this, a_ref);
		}

		F4_HEAP_REDEFINE_NEW(PackageLocation);

		/**
		 * Sets the radius; nothing for a type that has none.
		 */
		void SetRadius(std::uint32_t a_radius)
		{
			using func_t = decltype(&PackageLocation::SetRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(494097, 2211917) };  // VR: checked
			return func(this, a_radius);
		}

		// members
		REX::EnumSet<PACK_LOC_TYPE, std::int8_t> type;             // 08
		std::uint32_t                            radius;           // 0C - in game units; kNone, kCell and kEditorLocationCell have none
		std::int32_t                             collectionIndex;  // 10
		union
		{
			ObjectRefHandle::native_handle_type reference;  // ObjectRefHandle(reference).get() gives the object
			TESObjectCELL*                      cell;
			TESBoundObject*                     object;
			BGSKeyword*                         keyword;
			std::int32_t                        value;
			std::int8_t                         interruptData;
			std::uint64_t                       data;
		};  // 18

	private:
		PackageLocation* ctor()
		{
			using func_t = decltype(&PackageLocation::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1572272, 2211912) };  // VR: tested
			return func(this);
		}
	};
	static_assert(offsetof(PackageLocation, radius) == 0xC);
	static_assert(offsetof(PackageLocation, reference) == 0x18);
	static_assert(sizeof(PackageLocation) == 0x20);

	/**
	 * What a PackageTarget names; the comment gives the union member that says which one.
	 */
	enum class PACK_TARG_TYPE : std::int32_t
	{
		kReference = 0,          // reference
		kObject = 1,             // object
		kObjectType = 2,         // objectType, a PACKAGE_OBJECT_TYPE
		kLinkedReference = 3,    // keyword, null for the plain link
		kRefAlias = 4,           // aliasID, in the package's quest
		kInterruptData = 5,      // the interrupt's own target
		kSelf = 6,               // the actor
		kKeyword = 7,            // keyword
		kRefCollectionAlias = 8  // aliasID; value picks the reference
	};

	/**
	 * What a package acts on, by type. TESPackage::SetPackageTarget takes a copy, so one on the stack will do.
	 */
	class PackageTarget
	{
	public:
		/**
		 * Changes the type and empties the union; the same type again changes nothing.
		 */
		void SetTargType(PACK_TARG_TYPE a_type)
		{
			using func_t = decltype(&PackageTarget::SetTargType);
			static REL::Relocation<func_t> func{ REL::RelocationID(355158, 2211959) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Sets a kReference target's reference and does nothing on another type: a new target is a kObjectType one.
		 */
		void SetTargReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PackageTarget::SetTargReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(701252, 2211960) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * A kReference target's reference; an empty handle for every other type.
		 */
		[[nodiscard]] ObjectRefHandle GetTargReference() const
		{
			using func_t = decltype(&PackageTarget::GetTargReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(297066, 2211971) };  // VR: tested
			return func(this);
		}

		// members
		REX::EnumSet<PACK_TARG_TYPE, std::uint8_t> type{ PACK_TARG_TYPE::kObjectType };  // 00
		union
		{
			ObjectRefHandle::native_handle_type reference;  // ObjectRefHandle(reference).get() gives the object
			TESBoundObject*                     object;
			BGSKeyword*                         keyword;
			std::int32_t                        objectType;
			std::int32_t                        aliasID;
			std::uint64_t                       data{ 0 };
		};                        // 08
		std::int32_t value{ 0 };  // 10
	};
	static_assert(offsetof(PackageTarget, reference) == 0x8);
	static_assert(sizeof(PackageTarget) == 0x18);
}
