#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/Movement.h"
#include "RE/Bethesda/MovementManager.h"
#include "RE/Bethesda/NavMesh.h"
#include "RE/Bethesda/Projectiles.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class IPathBuilder;
	class PathManagerImpl;
	class PathingTaskData;

	class BSPathingLocation;

	class BSPathingCell;
	class NiPoint3;

	struct BSFastNavmeshVertHandle;

	class TESForm;

	class BGSAction;
	class BGSLoadGameBuffer;
	class BGSSaveGameBuffer;
	class BSPathingLOSGridMap;
	class BSPathingLOSMap;
	class CombatCoverSearch;
	class CombatPathingSearchArea;
	class IMovementPlayIdleResult;
	class IValidateGoalFunctor;
	class PathingCell;
	class TESActorBase;
	class TESFile;
	class TESIdleForm;
	class TESKey;
	class hknpSphereShape;
	enum class LANDING_TYPE : std::uint32_t;
	struct BSPathSmootherPOV;
	struct ICheckEndReachedFunctor;
	struct INavmeshSearchFilterSet;
	struct IPathSmootherRayCast;
	struct IPathingNodeGenerator;
	struct ISmoothingRayValidator;
	struct PathIdleData;

	class CombatNavmeshSearch;
	class CombatPathBuilder;
	class bhkWorld;
	class BSNavmesh;
	class BSNavmeshInfo;
	class BSPathingDoor;
	class BSPathingNumericIDVisitor;
	class BSPathingSpace;
	class BSPathingStreamRead;
	class BSPathingStreamWrite;
	class ICheckEndReachedFunctorMapper;
	class IDebugText;
	class IMovementParameters;
	class IPathFollowerAction;
	class MovementPlannerAgentReturnDataSmallDelta;
	class MovementTweenerAgentOutputData;
	class PathFollowerStateUpdateData;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESWorldSpace;

	class FindTriangleForLocationFilter;

	struct BSFastNavmeshTriLocation;

	enum class PATHING_MESSAGE_TYPE : std::int32_t
	{
		kUndefined = -1,
		kOK = 0,
		kError = 1
	};

	// The cell or worldspace a pathing location is in.
	class __declspec(novtable) BSPathingCell :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingCell };
		static constexpr auto VTABLE{ VTABLE::BSPathingCell };

		virtual ~BSPathingCell();  // 00

		// add
		virtual std::uint32_t GetType() const;                                                     // 01
		virtual void          Write(BSPathingStreamWrite& a_dst) const;                            // 02
		virtual void          Read(BSPathingStreamRead& a_src);                                    // 03
		virtual void          FixupNumericID(BSPathingNumericIDVisitor& a_visitor);                // 04
		virtual bool          IsEqual(const BSTSmartPointer<BSPathingCell>& a_other) const;        // 05
		virtual void          GetSpace(BSTSmartPointer<BSPathingSpace>& a_spaceOut) const;         // 06
		virtual bhkWorld*     GetBhkWorld() const;                                                 // 07
		virtual bool          QValid() const;                                                      // 08
		virtual bool          QAttached() const;                                                   // 09
		virtual bool          QLoaded() const;                                                     // 0A
		virtual bool          IsInSameSpace(const BSTSmartPointer<BSPathingCell>& a_other) const;  // 0B
	};
	static_assert(sizeof(BSPathingCell) == 0x10);

	// A point with where it is on the navmesh.
	class BSPathingLocation
	{
	public:
		// Finds the navmesh and triangle under location, through BSPathing's default filter: false when none is.
		bool ResolveNavMeshInfo()
		{
			using func_t = bool (*)(BSPathingLocation*);
			static REL::Relocation<func_t> func{ REL::VariantID(1139212, 2300654, 0x25139F0) };  // VR: tested
			return func(this);
		}

		// The same through a_filter.
		bool ResolveNavMeshInfo(FindTriangleForLocationFilter& a_filter)
		{
			using func_t = bool (*)(BSPathingLocation*, FindTriangleForLocationFilter&);
			static REL::Relocation<func_t> func{ REL::RelocationID(434235, 2300655) };  // VR: tested
			return func(this, a_filter);
		}

		// Finds the navmesh under location without its triangle.
		bool ResolveNavMeshInfoOnly()
		{
			using func_t = decltype(&BSPathingLocation::ResolveNavMeshInfoOnly);
			static REL::Relocation<func_t> func{ REL::RelocationID(124266, 2300659) };  // VR: tested
			return func(this);
		}

		// As ResolveNavMeshInfo, and when no triangle is under location, takes the nearest one.
		bool ResolveToClosestNavmeshAndTriangle()
		{
			using func_t = bool (*)(BSPathingLocation*);
			static REL::Relocation<func_t> func{ REL::VariantID(1429542, 2300657, 0x2513EF0) };  // VR: tested
			return func(this);
		}

		bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& a_filter)
		{
			using func_t = bool (*)(BSPathingLocation*, FindTriangleForLocationFilter&);
			static REL::Relocation<func_t> func{ REL::RelocationID(725364, 2300658) };  // VR: tested
			return func(this, a_filter);
		}

		// Whether the location has a navmesh that is loaded and a triangle on it.
		[[nodiscard]] bool HasNavMeshData() const
		{
			using func_t = decltype(&BSPathingLocation::HasNavMeshData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1405120, 2300653) };  // VR: tested
			return func(this);
		}

		// The loaded navmesh of navMesh, or null.
		[[nodiscard]] BSNavmesh* GetNavMesh() const
		{
			using func_t = BSNavmesh* (*)(const BSPathingLocation*);
			static REL::Relocation<func_t> func{ REL::RelocationID(89074, 2300651) };  // VR: tested
			return func(this);
		}

		// The same as a reference of its own; false when there is none.
		bool GetNavMesh(BSTSmartPointer<BSNavmesh>& a_navmesh) const
		{
			using func_t = bool (*)(const BSPathingLocation*, BSTSmartPointer<BSNavmesh>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(289092, 2300647) };  // VR: tested
			return func(this, a_navmesh);
		}

		// The loaded navmesh and the triangle; false when either is missing.
		bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& a_navmesh, std::uint16_t& a_triangle) const
		{
			using func_t = bool (*)(const BSPathingLocation*, BSTSmartPointer<BSNavmesh>&, std::uint16_t&);
			static REL::Relocation<func_t> func{ REL::RelocationID(807716, 2300649) };  // VR: tested
			return func(this, a_navmesh, a_triangle);
		}

		// The navmesh, triangle and location as a fast handle; false when either is missing.
		bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& a_location) const
		{
			using func_t = decltype(&BSPathingLocation::GetFastNavMeshTriLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(448031, 2300650) };  // VR: tested
			return func(this, a_location);
		}

		// navMesh, else the first of navMeshes when flags says it holds them; null without either.
		[[nodiscard]] const BSNavmeshInfo* GetBestNavMeshInfo() const
		{
			using func_t = decltype(&BSPathingLocation::GetBestNavMeshInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(914517, 2300645) };  // VR: tested
			return func(this);
		}

		// The heights a_range.x to a_range.y the location's triangle covers at it; both location.z, and false, without a
		// loaded navmesh and triangle.
		bool GetNavMeshZRange(NiPoint2& a_range) const
		{
			using func_t = decltype(&BSPathingLocation::GetNavMeshZRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(157949, 2300644) };  // VR: tested
			return func(this, a_range);
		}

		// Whether a_other is within a_distance of this one, in the same space, as the pathing cell manager measures it.
		[[nodiscard]] bool IsCloseTo(const BSPathingLocation& a_other, float a_distance) const
		{
			using func_t = decltype(&BSPathingLocation::IsCloseTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(971051, 2300668) };  // VR: tested
			return func(this, a_other, a_distance);
		}

		// Moves the location, forgets its triangle, and takes the pathing cell the point is in.
		void SetLocation(const NiPoint3& a_location)
		{
			using func_t = decltype(&BSPathingLocation::SetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(969443, 2300641) };  // VR: tested
			return func(this, a_location);
		}

		// Moves the location into a_cell, forgets its triangle, and takes the cell's navmeshes (navMesh when it has one).
		void SetLocationAndCell(const NiPoint3& a_location, const BSTSmartPointer<BSPathingCell>& a_cell)
		{
			using func_t = decltype(&BSPathingLocation::SetLocationAndCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222067, 2300643) };  // VR: tested
			return func(this, a_location, a_cell);
		}

		// Puts the location on a_info's navmesh and in its cell, and forgets its triangle.
		void SetNavMeshInfo(const BSNavmeshInfo* a_info)
		{
			using func_t = decltype(&BSPathingLocation::SetNavMeshInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1501949, 2300640) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * Puts the location at a place in a cell and forgets its triangle. The navmesh it knows stays, and of navMeshes only a single one, as
		 * navMesh.
		 */
		void SetupData(const NiPoint3& a_location, const BSTSmartPointer<BSPathingCell>& a_cell)
		{
			using func_t = decltype(&BSPathingLocation::SetupData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1102709, 2300673) };  // VR: checked
			return func(this, a_location, a_cell);
		}

		void Read(BSPathingStreamRead& a_src)
		{
			using func_t = decltype(&BSPathingLocation::Read);
			static REL::Relocation<func_t> func{ REL::RelocationID(159579, 2300671) };  // VR: tested
			return func(this, a_src);
		}

		/**
		 * Writes x, y, z, the cell's type and the cell's own Write (type 0 without a cell), the navmesh's ID (0 without),
		 * the triangle, flags and clientData: what Read reads back.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSPathingLocation::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(584649, 2300672) };  // VR: tested
			return func(this, a_dst);
		}

		/**
		 * ResolveNavMeshInfo through BSPathing's default filter, then puts location.z on the triangle's plane (not on a
		 * water triangle). False without a loaded navmesh and a triangle, or when the plane has no height there.
		 */
		bool ResolveNavMeshLocation()
		{
			using func_t = bool (*)(BSPathingLocation*);
			static REL::Relocation<func_t> func{ REL::VariantID(96679, 2300660, 0x2514750) };  // VR: checked
			return func(this);
		}

		// The same through a_filter.
		bool ResolveNavMeshLocation(FindTriangleForLocationFilter& a_filter)
		{
			using func_t = bool (*)(BSPathingLocation*, FindTriangleForLocationFilter&);
			static REL::Relocation<func_t> func{ REL::RelocationID(974028, 2300661) };  // VR: tested
			return func(this, a_filter);
		}

		/**
		 * Fills a_infos (emptied first) with navMesh, else with navMeshes' entries; false when it stays empty.
		 */
		bool GetNavMeshInfos(BSScrapArray<BSNavmeshInfo*>& a_infos) const
		{
			using func_t = decltype(&BSPathingLocation::GetNavMeshInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(648692, 2300646) };  // VR: tested
			return func(this, a_infos);
		}

		/**
		 * True with a navMesh, false with neither navMesh nor navMeshes; with only navMeshes, whether its navmeshes all
		 * connect to each other.
		 */
		[[nodiscard]] bool AreAllMeshesReachable() const
		{
			using func_t = decltype(&BSPathingLocation::AreAllMeshesReachable);
			static REL::Relocation<func_t> func{ REL::RelocationID(104445, 2300675) };  // VR: tested
			return func(this);
		}

		/**
		 * ResolveNavMeshInfo through BSPathing's default filter, then how far location is above its triangle's plane.
		 * FLT_MAX without a loaded navmesh and a triangle.
		 */
		float GetNavMeshHeightOffset()
		{
			using func_t = decltype(&BSPathingLocation::GetNavMeshHeightOffset);
			static REL::Relocation<func_t> func{ REL::RelocationID(984709, 2300667) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the location's triangle is water. Without a navmesh and a triangle, a_resolve first resolves them
		 * through a FindTriangleForLocationFilterCheckDeltaZ of FLT_MAX both ways; false otherwise.
		 */
		bool IsWaterLocation(bool a_resolve)
		{
			using func_t = decltype(&BSPathingLocation::IsWaterLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1143873, 2300669) };  // VR: tested
			return func(this, a_resolve);
		}

		/**
		 * Forgets the triangle and resolves again through a_filter (ResolveNavMeshInfo).
		 */
		bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter& a_filter)
		{
			using func_t = decltype(&BSPathingLocation::ForceResolveNavMeshInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(552508, 2300656) };  // VR: tested
			return func(this, a_filter);
		}

		/**
		 * Whether an actor of a_traversal (BSPathingActorAttributes::TRAVERSAL_TYPE bits) can cross the location's
		 * triangle, resolved through BSPathing's default filter when it has none; false without one.
		 */
		bool IsTraversable(std::uint8_t a_traversal)
		{
			using func_t = decltype(&BSPathingLocation::IsTraversable);
			static REL::Relocation<func_t> func{ REL::RelocationID(1223671, 2300670) };  // VR: checked
			return func(this, a_traversal);
		}

		/**
		 * Whether the cell is valid (not checked with flags bit 2) and location is over its triangle in x and y, the
		 * triangle not flagged 0x20; false without a navmesh and a triangle.
		 */
		[[nodiscard]] bool GetIsValid() const
		{
			using func_t = decltype(&BSPathingLocation::GetIsValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492779, 2300663) };  // VR: tested
			return func(this);
		}

		/**
		 * ResolveNavMeshInfo through BSPathing's default filter, then whether BSPathing sees a clear line from location
		 * to each of 8 points a_radius around it. False without a loaded navmesh and a triangle, or a_radius 0.
		 */
		bool IsValidLocation(float a_radius)
		{
			using func_t = decltype(&BSPathingLocation::IsValidLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(387165, 2300666) };  // VR: checked
			return func(this, a_radius);
		}

		/**
		 * True when flags has bit 1 or the location's pathing cell says it is valid (BSPathingCell::QValid).
		 */
		[[nodiscard]] bool QValid() const
		{
			using func_t = decltype(&BSPathingLocation::QValid);
			static REL::Relocation<func_t> func{ REL::VariantID(1319566, 2300662, 0x25147F0) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the location as text into a_buffer of a_size chars: "<navmesh ID>, Tri <triangle>, x y z" with a
		 * triangle, else the navmesh ID (or the navmeshes' IDs) and x y z. Without a navmesh it is "<Cell <name> has no
		 * navmesh>" (the name is empty), or "<Unknown Pathing Location>" without a cell too. The game's function returns the
		 * length, which isn't handed on here.
		 */
		void PrintDebugText(char* a_buffer, std::int32_t a_size) const
		{
			using func_t = decltype(&BSPathingLocation::PrintDebugText);
			static REL::Relocation<func_t> func{ REL::RelocationID(681163, 2300665) };  // VR: verified
			return func(this, a_buffer, a_size);
		}

		// members
		NiPoint3                              location;              // 00
		const BSNavmeshInfo*                  navMesh{ nullptr };    // 10
		const BSTArray<const BSNavmeshInfo*>* navMeshes{ nullptr };  // 18
		BSTSmartPointer<BSPathingCell>        cell;                  // 20
		std::uint16_t                         triangle{ 0xFFFF };    // 28
		std::uint8_t                          flags{ 0 };            // 2A
		std::uint8_t                          clientData{ 0 };       // 2B
	};
	static_assert(sizeof(BSPathingLocation) == 0x30);

	// What an actor needs to open the locked doors on its way.
	class __declspec(novtable) BSPathingLockData :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingLockData };
		static constexpr auto VTABLE{ VTABLE::BSPathingLockData };

		virtual ~BSPathingLockData();  // 00

		// add
		virtual std::uint32_t GetType() const;  // 01
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door) const;                               // 04
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door, float& a_cost) const;                // 03
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door, float& a_cost, bool& a_arg3) const;  // 02
		virtual void Write(BSPathingStreamWrite& a_dst) const;                                                      // 05
		virtual void Read(BSPathingStreamRead& a_src);                                                              // 06
	};
	static_assert(sizeof(BSPathingLockData) == 0x10);

	class BSPathingActorAttributes
	{
	public:
		// the low bits of data
		enum class ACTOR_SHAPE_TYPE : std::uint32_t
		{
			kPoint = 0x0,
			kBiped = 0x1,
			kQuadruped = 0x2
		};

		// bits 2 and 3 of data
		enum class LOCK_HANDLING_TYPE : std::uint32_t
		{
			kIgnore = 0x4,
			kCantOpen = 0x8,
			kUseLockData = 0xC
		};

		// the other bits of data
		enum class ATTRIBUTE : std::uint32_t
		{
			kWaitIfPlayerWaits = 0x80
		};

		enum class TRAVERSAL_TYPE : std::uint8_t
		{
			kCanWalk = 1 << 0,
			kCanSwim = 1 << 1,
			kCanFly = 1 << 2,
			kCanFloat = 1 << 3,
			kIsLarge = 1 << 4,
			kCanJump = 1 << 5
		};

		// members
		float                                      radius;          // 00
		float                                      height;          // 04
		float                                      floatHeight;     // 08
		BSTSmartPointer<BSPathingLockData>         lockData;        // 10
		std::uint32_t                              data;            // 18
		REX::EnumSet<TRAVERSAL_TYPE, std::uint8_t> traversalFlags;  // 1C
	};
	static_assert(sizeof(BSPathingActorAttributes) == 0x20);

	// What a pathing location, a navmesh or a request reads itself from: a save, the master file or a buffer.
	class __declspec(novtable) BSPathingStreamRead
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingStreamRead };
		static constexpr auto VTABLE{ VTABLE::BSPathingStreamRead };

		virtual bool DoRead(bool& a_flag) = 0;                                                  // 0A
		virtual bool DoRead(char& a_name) = 0;                                                  // 09
		virtual bool DoRead(std::uint8_t& a_byte) = 0;                                          // 08
		virtual bool DoRead(std::int16_t& a_number) = 0;                                        // 07
		virtual bool DoRead(std::uint16_t& a_number) = 0;                                       // 06
		virtual bool DoRead(std::int32_t& a_number) = 0;                                        // 05
		virtual bool DoRead(std::uint32_t& a_number) = 0;                                       // 04
		virtual bool DoRead(std::int64_t& a_number) = 0;                                        // 03
		virtual bool DoRead(std::uint64_t& a_number) = 0;                                       // 02
		virtual bool DoRead(float& a_value) = 0;                                                // 01
		virtual bool DoRead(BSFixedString& a_fixedString) = 0;                                  // 00
		virtual bool DoReadNumericID(std::uint32_t& a_number) = 0;                              // 0C
		virtual bool DoReadNumericID(std::uint32_t& a_number, bool& a_flag) = 0;                // 0B
		virtual void Unk_0D();                                                                  // 0D
		virtual void Unk_0E();                                                                  // 0E
		virtual void DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult>& a_result);  // 0F
		virtual ~BSPathingStreamRead();                                                         // 10
		virtual void GetType() = 0;                                                             // 11 - PDB: PathingStreamMasterFileRead::GetType(void)
		virtual void Unk_12() = 0;                                                              // 12
		virtual bool GetDynamicDataVersionNumber() = 0;                                         // 13
	};
	static_assert(sizeof(BSPathingStreamRead) == 0x8);

	// What a pathing location, a navmesh or a request writes itself to.
	class __declspec(novtable) BSPathingStreamWrite
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingStreamWrite };
		static constexpr auto VTABLE{ VTABLE::BSPathingStreamWrite };

		virtual bool DoWrite(bool a_flag) = 0;                      // 0A
		virtual bool DoWrite(char a_name) = 0;                      // 09
		virtual bool DoWrite(std::uint8_t a_byte) = 0;              // 08
		virtual bool DoWrite(std::int16_t a_number) = 0;            // 07
		virtual bool DoWrite(std::uint16_t a_number) = 0;           // 06
		virtual bool DoWrite(std::int32_t a_number) = 0;            // 05
		virtual bool DoWrite(std::uint32_t a_number) = 0;           // 04
		virtual bool DoWrite(std::int64_t a_number) = 0;            // 03
		virtual bool DoWrite(std::uint64_t a_number) = 0;           // 02
		virtual bool DoWrite(float a_value) = 0;                    // 01
		virtual bool DoWrite(BSFixedString& a_fixedString) = 0;     // 00
		virtual bool DoWriteNumericID(std::uint32_t a_number) = 0;  // 0B
		virtual void Unk_0C();                                      // 0C
		virtual void Unk_0D();                                      // 0D
		virtual void Unk_0E();                                      // 0E
		virtual ~BSPathingStreamWrite();                            // 0F
		virtual void GetType() = 0;                                 // 10 - PDB: BSPathingStreamSimpleBufferWrite::GetType(void)
	};
	static_assert(sizeof(BSPathingStreamWrite) == 0x8);

	// A door a path goes through; the game's is PathingDoor.
	class __declspec(novtable) BSPathingDoor :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingDoor };
		static constexpr auto VTABLE{ VTABLE::BSPathingDoor };

		virtual ~BSPathingDoor();  // 00

		// add
		virtual void  GetType() = 0;                                                                  // 01 - PDB: PathingDoor::GetType(void)
		virtual void  Unk_02() = 0;                                                                   // 02
		virtual void  Unk_03() = 0;                                                                   // 03
		virtual void  Read() = 0;                                                                     // 04 - PDB: PathingDoor::Read(BSPathingStreamRead&)
		virtual void  Unk_05() = 0;                                                                   // 05
		virtual bool  IsOpen() = 0;                                                                   // 06
		virtual bool  IsClosed() = 0;                                                                 // 07
		virtual bool  IsOpening() = 0;                                                                // 08
		virtual bool  IsClosing() = 0;                                                                // 09
		virtual bool  GetThisSideDoorLoc(BSPathingLocation& a_retLocation) const = 0;                 // 0A
		virtual bool  GetOtherSideDoorLoc(BSPathingLocation& a_pathingLocation) = 0;                  // 0B
		virtual bool  GetThisSideHeading(float& a_value) = 0;                                         // 0C
		virtual void  Unk_0D() = 0;                                                                   // 0D
		virtual float GetApproachDistance() = 0;                                                      // 0E
		virtual float GetAdditionalPathingCost() = 0;                                                 // 0F
		virtual bool  GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& a_outMatchingDoor) const = 0;  // 10
		virtual bool  IsEqual(BSTSmartPointer<BSPathingDoor>& a_pathingDoor) = 0;                     // 11
		virtual void  PrintDebugText(char* a_debugText, std::int32_t a_maxSize) const = 0;            // 12
	};
	static_assert(sizeof(BSPathingDoor) == 0x10);

	// A worldspace or an interior as pathing sees it; the game's is PathingSpace.
	class __declspec(novtable) BSPathingSpace :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingSpace };
		static constexpr auto VTABLE{ VTABLE::BSPathingSpace };

		virtual void GetType() = 0;                                                                             // 00 - PDB: PathingSpace::GetType(void)
		virtual bool IsEqual(BSTSmartPointer<BSPathingSpace>& a_pathingSpace) = 0;                              // 01
		virtual bool GetFlightMaximumHeightAtPosition(NiPoint3& a_point, float a_value1, float& a_value2) = 0;  // 02
		virtual ~BSPathingSpace();                                                                              // 03
	};
	static_assert(sizeof(BSPathingSpace) == 0x10);

	// Which navmesh triangles a search for the triangle under a point takes. The navmesh queries call CheckTriangle
	// for each triangle a point is over in x and y.
	class __declspec(novtable) FindTriangleForLocationFilter
	{
	public:
		static constexpr auto RTTI{ RTTI::FindTriangleForLocationFilter };
		static constexpr auto VTABLE{ VTABLE::FindTriangleForLocationFilter };

		virtual ~FindTriangleForLocationFilter() = default;  // 00

		// add
		// a_onTriangle is a_location moved in z onto the triangle's plane and height band; true takes the triangle
		virtual bool CheckTriangle(const NiPoint3& a_location, const BSNavmesh* a_navmesh, std::uint16_t a_triangle, const NiPoint3& a_onTriangle) const = 0;  // 01
	};
	static_assert(sizeof(FindTriangleForLocationFilter) == 0x8);

	// Takes a triangle when a_location is at most maxAbove over it (the triangle's own height, if larger) and at most
	// maxBelow under it.
	class __declspec(novtable) FindTriangleForLocationFilterCheckDeltaZ :
		public FindTriangleForLocationFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindTriangleForLocationFilterCheckDeltaZ };
		static constexpr auto VTABLE{ VTABLE::FindTriangleForLocationFilterCheckDeltaZ };

		// override (FindTriangleForLocationFilter)
		bool CheckTriangle(const NiPoint3& a_location, const BSNavmesh* a_navmesh, std::uint16_t a_triangle, const NiPoint3& a_onTriangle) const override;  // 01

		// members
		float maxAbove;  // 08
		float maxBelow;  // 0C
	};
	static_assert(sizeof(FindTriangleForLocationFilterCheckDeltaZ) == 0x10);

	// The same, and a triangle's traversal flags (BSNavmeshTriangle +14) must suit an actor's.
	class __declspec(novtable) FindTriangleForLocationTraversableFilter :
		public FindTriangleForLocationFilterCheckDeltaZ  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindTriangleForLocationTraversableFilter };
		static constexpr auto VTABLE{ VTABLE::FindTriangleForLocationTraversableFilter };

		// The engine's constructor: a_traversal is an actor's (BSPathingActorAttributes::traversalFlags); one that can
		// float takes any height above.
		FindTriangleForLocationTraversableFilter(REX::EnumSet<BSPathingActorAttributes::TRAVERSAL_TYPE, std::uint8_t> a_traversal, float a_maxAbove, float a_maxBelow)
		{
			using func_t = FindTriangleForLocationTraversableFilter* (*)(FindTriangleForLocationTraversableFilter*, std::uint8_t, float, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(523393, 2300685) };  // VR: tested
			func(this, a_traversal.underlying(), a_maxAbove, a_maxBelow);
		}

		// override (FindTriangleForLocationFilterCheckDeltaZ)
		bool CheckTriangle(const NiPoint3& a_location, const BSNavmesh* a_navmesh, std::uint16_t a_triangle, const NiPoint3& a_onTriangle) const override;  // 01

		// members
		REX::EnumSet<BSPathingActorAttributes::TRAVERSAL_TYPE, std::uint8_t> traversalFlags;  // 10

	protected:
		// For a derived filter whose engine constructor builds the whole object itself.
		struct Uninitialized
		{};

		explicit FindTriangleForLocationTraversableFilter(Uninitialized) {}
	};
	static_assert(sizeof(FindTriangleForLocationTraversableFilter) == 0x18);

	class __declspec(novtable) FindTriangleForLocationWaterFilter :
		public FindTriangleForLocationTraversableFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindTriangleForLocationWaterFilter };
		static constexpr auto VTABLE{ VTABLE::FindTriangleForLocationWaterFilter };

		// The engine's constructor. An actor that can't float isn't put on a triangle under a_waterHeight that is water.
		FindTriangleForLocationWaterFilter(float a_waterHeight, REX::EnumSet<BSPathingActorAttributes::TRAVERSAL_TYPE, std::uint8_t> a_traversal, float a_maxAbove, float a_maxBelow) :
			FindTriangleForLocationTraversableFilter(Uninitialized{})
		{
			using func_t = FindTriangleForLocationWaterFilter* (*)(FindTriangleForLocationWaterFilter*, float, std::uint8_t, float, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(509587, 2300687) };  // VR: tested
			func(this, a_waterHeight, a_traversal.underlying(), a_maxAbove, a_maxBelow);
		}

		// override (FindTriangleForLocationTraversableFilter)
		bool CheckTriangle(const NiPoint3& a_location, const BSNavmesh* a_navmesh, std::uint16_t a_triangle, const NiPoint3& a_onTriangle) const override;  // 01

		// members
		float waterHeight;  // 18
		bool  canFloat;     // 1C - the engine's constructor sets it from the actor's flags
	};
	static_assert(sizeof(FindTriangleForLocationWaterFilter) == 0x20);

	// The pathing system: the navmesh queries' default filter, and the game's singleton (a Pathing) through GetSingleton.
	class __declspec(novtable) BSPathing :
		public BSTSingletonExplicit<BSPathing>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathing };
		static constexpr auto VTABLE{ VTABLE::BSPathing };
		struct CheckLineOfSightFilter;
		struct EdgeFoundVisitor;

		virtual ~BSPathing();  // 00

		// add
		virtual void GetPotentialNavMeshInfoForLocation() = 0;                                                                             // 01 - PDB: Pathing::GetPotentialNavMeshInfoForLocation(BSPathingCell&)
		virtual bool GetAllLoadedNavmeshes(BSTArray<BSTSmartPointer<BSNavmesh>>& a_tSmartPointer) = 0;                                     // 06
		virtual bool GetAllLoadedNavmeshes(BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>& a_tObjectArena) = 0;  // 05
		virtual bool GetAllLoadedNavmeshes(BSTArray<BSNavmeshInfo*>& a_navmeshInfo) = 0;                                                   // 04
		virtual bool GetAllLoadedNavmeshes(BSScrapArray<BSNavmeshInfo*>& a_navmeshInfo) = 0;                                               // 03
		virtual bool GetAllLoadedNavmeshes() = 0;                                                                                          // 02 - PDB: Pathing::GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int,BSTSmartPointer<BSNavmesh> > &)
		virtual void GetSelectedDebugRef() = 0;                                                                                            // 07 - PDB: Pathing::GetSelectedDebugRef(void)
		virtual bool GetPathingDoorFromCollision(NiAVObject* a_object, BSTSmartPointer<BSPathingDoor>& a_pathingDoor) = 0;                 // 08
		virtual void GetPathingDoorRefrAngle() = 0;                                                                                        // 09 - PDB: Pathing::GetPathingDoorRefrAngle(BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>&,NiPoint3A&)

		[[nodiscard]] static BSPathing* GetSingleton()
		{
			static REL::Relocation<BSPathing**> singleton{ REL::RelocationID(733606, 2688799, 733606, 4796063) };  // VR: tested
			return *singleton;
		}

		// members
		FindTriangleForLocationFilterCheckDeltaZ defaultFilter;       // 08 - 180 above, 64 below
		BSTArray<BSTSmartPointer<BSNavmesh>>     expiredNavmeshes;    // 18
		BSReadWriteLock                          expiredNavmeshLock;  // 30
	};
	static_assert(sizeof(BSPathing) == 0x38);

	/**
	 * The pathing system's cell manager, a singleton the engine's Pathing derives from (first base, with its
	 * BSTEventSink<CellAttachDetachEvent> right after it at 08). Its vtable is ten pure slots and the destructor last.
	 */
	class __declspec(novtable) BSPathingCellManager :
		public BSTSingletonExplicit<BSPathingCellManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingCellManager };
		static constexpr auto VTABLE{ VTABLE::BSPathingCellManager };

		// add
		virtual void Unk_00() = 0;                                                                                                                                                                       // 00
		virtual bool GetPathingCell(const NiPoint3& a_location, const BSTSmartPointer<BSPathingCell>& a_hintCell, BSTSmartPointer<BSPathingCell>& a_retCell) = 0;                                        // 01
		virtual bool IsCloseTo(const NiPoint3& a_pointA, const BSTSmartPointer<BSPathingCell>& a_cellA, const NiPoint3& a_pointB, const BSTSmartPointer<BSPathingCell>& a_cellB, float a_distance) = 0;  // 02
		virtual void Unk_03() = 0;                                                                                                                                                                       // 03
		virtual void Unk_04() = 0;                                                                                                                                                                       // 04
		virtual void Unk_05() = 0;                                                                                                                                                                       // 05
		virtual void Unk_06() = 0;                                                                                                                                                                       // 06
		virtual void Unk_07() = 0;                                                                                                                                                                       // 07
		virtual void Unk_08() = 0;                                                                                                                                                                       // 08
		virtual void Unk_09() = 0;                                                                                                                                                                       // 09

		virtual ~BSPathingCellManager();  // 0A
	};
	static_assert(sizeof(BSPathingCellManager) == 0x8);

	// A place a path keeps away from.
	class BSPathingAvoidNode
	{
	public:
		enum class AVOID_NODE_TYPE : std::uint32_t
		{
			kSphere = 0,
			kCylinder = 1,
			kSphereActor = 2,
			kSphereTarget = 3,
			kSphereThreat = 4,
			kSphereObstacle = 5
		};

		// members
		NiPoint3        point1;  // 00
		NiPoint3        point2;  // 0C
		float           radius;  // 18
		float           cost;    // 1C
		AVOID_NODE_TYPE type;    // 20
	};
	static_assert(sizeof(BSPathingAvoidNode) == 0x24);

	class BSPathingAvoidNodeArray :
		public BSTArray<BSPathingAvoidNode>,  // 00
		public BSIntrusiveRefCounted          // 18
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSPathingAvoidNodeArray);
	};
	static_assert(sizeof(BSPathingAvoidNodeArray) == 0x20);

	// An area an actor keeps out of for a time, in the list HighProcessData::avoidAreas heads.
	class AvoidAreaStruct
	{
	public:
		// members
		BSPathingAvoidNode avoidNode;   // 00
		float              timeExpire;  // 24
		TESObjectREFR*     refObj;      // 28
		AvoidAreaStruct*   next;        // 30
	};
	static_assert(sizeof(AvoidAreaStruct) == 0x38);

	class BSPathingFaceTarget
	{
	public:
		enum class FACE_TARGET_TYPE : std::uint32_t
		{
			kNone = 0,
			kAngle = 1,
			kPoint = 2,
			kPointHeading = 3
		};

		// members
		FACE_TARGET_TYPE type;               // 00
		NiPoint3         point;              // 04
		float            angle;              // 10
		float            angleToleranceCCW;  // 14
		float            angleToleranceCW;   // 18
	};
	static_assert(sizeof(BSPathingFaceTarget) == 0x1C);

	class BSPathingStart
	{
	public:
		enum class START_TANGENT_TYPE
		{
			kNone = 0,
			kSet = 1,
			kKeep = 2,
			kMask = 3
		};

		enum class FLAGS
		{
			kSelected = 0,
			kStartsMoving = 1
		};

		// members
		BSPathingLocation location;  // 00
		float             tangent;   // 30
	};
	static_assert(sizeof(BSPathingStart) == 0x38);

	class BSPathingGoal
	{
	public:
		enum class GOAL_RADIUS_TYPE
		{
			kNone = 0x0,
			kSoft = 0x1,
			kHard = 0x2,
			kMask = 0x3
		};

		enum class GOAL_HEIGHT_TYPE
		{
			kNone = 0x0,
			kFixed = 0x10,
			kMask = 0x10
		};

		// members
		NiPoint3          targetPoint;            // 00
		float             targetAngleTolerance;   // 0C
		BSPathingLocation location;               // 10
		float             zDelta;                 // 40
		float             goalRadius;             // 44
		float             normalizedSpeedAtGoal;  // 48
	};
	static_assert(sizeof(BSPathingGoal) == 0x50);

	class BSPathingSearchAreaRestrictions
	{
	public:
		// members
		NiPoint3 center;  // 00
		float    radius;  // 0C
	};
	static_assert(sizeof(BSPathingSearchAreaRestrictions) == 0x10);

	class BSPathingRestrictions
	{
	public:
		// members
		BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodeArray;    // 00
		BSPathingSearchAreaRestrictions          areaRestrictions;  // 08
	};
	static_assert(sizeof(BSPathingRestrictions) == 0x18);

	class BSPathingSearchParameters
	{
	public:
		enum class Flags : std::uint16_t
		{
			kAllowIncompletePath = 1 << 0,
			kGoDirectIfPathingFails = 1 << 1,
			kIgnoreSmoothingIfFails = 1 << 2,
			kUsePreferredPath = 1 << 3,
			kRequiresHavok = 1 << 4,
			kAvoidPreferredPath = 1 << 5,
			kMustQueue = 1 << 6,
			kCanShortcut = 1 << 7,
			kAllowUnattachedCell = 1 << 8,
			kProcessSynchronously = 1 << 9,
			kResolveGoalToClosest = 1 << 10
		};

		// members
		float                              preferredCostFactor;     // 00
		float                              tangentSmoothingFactor;  // 04
		std::uint16_t                      retryCount;              // 08
		REX::EnumSet<Flags, std::uint16_t> flags;                   // 0A
	};
	static_assert(sizeof(BSPathingSearchParameters) == 0xC);

	class MovementActorAvoidanceParameters
	{
	public:
		// members
		BSTSmallArray<std::uint32_t, 1> actors;  // 00 - numeric IDs
		std::uint32_t                   flags;   // 18 - the low two bits are how it avoids actors
	};
	static_assert(sizeof(MovementActorAvoidanceParameters) == 0x20);

	// How a path winds around the straight line.
	class MeanderSettingsData
	{
	public:
		enum class MeanderType : std::uint32_t
		{
			kNone = 0,
			kStartLeft = 1,
			kStartRight = 2
		};

		// members
		MeanderType type;             // 00
		NiPoint2    amplitudeRange;   // 04
		NiPoint2    wavelengthRange;  // 0C
	};
	static_assert(sizeof(MeanderSettingsData) == 0x14);

	// A path to find. BGSDeferredPathHelper::BuildDeferredPath and Actor's own pathing hand one to the pathing threads.
	class __declspec(novtable) BSPathingRequest :
		public BSIntrusiveRefCounted  // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingRequest };
		static constexpr auto VTABLE{ VTABLE::BSPathingRequest };

		virtual ~BSPathingRequest();  // 00

		// add
		virtual std::uint32_t GetType() const;                                // 01
		virtual void          CopyTo(BSPathingRequest* a_dst) const;          // 02
		virtual void          Write(BSPathingStreamWrite& a_dst) const;       // 03
		virtual void          Read(BSPathingStreamRead& a_src);               // 04
		virtual void          CheckValid() const;                             // 05
		virtual void          PrintDebugText(IDebugText* a_debugText) const;  // 06
		virtual bool          UpdateRequest();                                // 07

		// members
		BSPathingStart                       start;                         // 010
		BSPathingGoal                        goal;                          // 048
		BSPathingRestrictions                restrictions;                  // 098
		BSPathingSearchParameters            searchParameters;              // 0B0
		BSPathingActorAttributes             actorAttributes;               // 0C0
		MovementActorAvoidanceParameters     avoidanceParameters;           // 0E0
		BSTSmartPointer<IMovementParameters> defaultParameters;             // 100
		MeanderSettingsData                  meanderSettings;               // 108
		BSTArray<BSPathingStart>             optionalStartArray;            // 120
		bool                                 shouldMotionCorrectStartIdle;  // 138
		bool                                 requiresPathStartIdle;         // 139
		bool                                 disablePathEndIdle;            // 13A
	};
	static_assert(sizeof(BSPathingRequest) == 0x140);

	// The request an actor's own pathing makes (ActorMover's SetPathfindingGoal); the other kinds derive from it.
	class __declspec(novtable) PathingRequest :
		public BSPathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequest };
		static constexpr auto VTABLE{ VTABLE::PathingRequest };

		// A request with the engine's defaults (its constructor's): an actor 35 wide and 128 high that walks and swims,
		// goal radius 35. The caller holds its one reference; Actor::BuildRequest fills it in.
		[[nodiscard]] static BSTSmartPointer<PathingRequest> Create()
		{
			using func_t = PathingRequest* (*)(void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(233037, 2212803) };  // VR: checked
			void*                          memory = RE::malloc(sizeof(PathingRequest));
			return BSTSmartPointer<PathingRequest>{ memory ? func(memory) : nullptr };
		}
	};
	static_assert(sizeof(PathingRequest) == 0x140);

	// The kinds of request the game's AI makes. Sizes from their allocations; their own members are not mapped.

	class __declspec(novtable) PathingRequestClosePoint :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestClosePoint };
		static constexpr auto VTABLE{ VTABLE::PathingRequestClosePoint };

		// members
		BSTSmartPointer<IValidateGoalFunctor> validGoalFunctor;           // 140
		BSPathingLocation                     minDistanceLocation;        // 148
		float                                 minDistance;                // 178
		float                                 maxDistance;                // 17C
		bool                                  preferredTrianglesOnly;     // 180
		bool                                  nonPreferredTrianglesOnly;  // 181
		bool                                  stochastic;                 // 182
		bool                                  succeeded;                  // 183
	};
	static_assert(sizeof(PathingRequestClosePoint) == 0x188);

	class __declspec(novtable) PathingRequestSafeStraightLine :
		public PathingRequestClosePoint  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestSafeStraightLine };
		static constexpr auto VTABLE{ VTABLE::PathingRequestSafeStraightLine };

		// members
		std::byte unk188[0x8];  // 188
	};
	static_assert(sizeof(PathingRequestSafeStraightLine) == 0x190);

	class __declspec(novtable) PathingRequestCover :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestCover };
		static constexpr auto VTABLE{ VTABLE::PathingRequestCover };

		// members
		NiPoint3      threatLocation;        // 140
		float         searchRadius;          // 14C - around the start
		float         sneakHeight;           // 150 - the actor's when it sneaks
		float         maxHeightDifference;   // 154
		std::uint32_t maxLocations;          // 158
		bool          canSneak;              // 15C - cover as high as sneakHeight will do
		bool          allowBehindThreat;     // 15D
		bool          reverseThreatSide;     // 15E
		bool          farthestFirst;         // 15F
		bool          sortByThreatDistance;  // 160 - by the distance from the threat, not from the place searched
		bool          requireLean;           // 161
		NiPoint3      preferredDirection;    // 164
		NiPoint3      searchLocation;        // 170 - (0, 0, 0): the start
	};
	static_assert(sizeof(PathingRequestCover) == 0x180);

	class __declspec(novtable) PathingRequestFlee :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlee };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlee };

		// members
		float minFleeDistance;  // 140
	};
	static_assert(sizeof(PathingRequestFlee) == 0x148);

	class __declspec(novtable) PathingRequestFly :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFly };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFly };

		// members
		ObjectRefHandle  ref;              // 140
		const BGSAction* action;           // 148
		float            actionData;       // 150
		float            heightOffsetMin;  // 154
		float            heightOffsetMax;  // 158
		bool             useHeightOffset;  // 15C
	};
	static_assert(sizeof(PathingRequestFly) == 0x160);

	class __declspec(novtable) PathingRequestFlyAction :
		public PathingRequestFly  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlyAction };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlyAction };

		// members
		std::int32_t       actionType;              // 160
		ObjectRefHandle    target;                  // 164
		NiPoint3           targetLocation;          // 168
		const TESIdleForm* entryIdle;               // 178
		const TESIdleForm* actionIdle;              // 180
		const TESIdleForm* actionFailedIdle;        // 188
		bool               disableCollisionChecks;  // 190
		std::uint32_t      targetCollisionGroup;    // 194
	};
	static_assert(sizeof(PathingRequestFlyAction) == 0x198);

	class __declspec(novtable) PathingRequestFlyHover :
		public PathingRequestFly  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlyHover };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlyHover };

		// members
		std::byte unk160[0x28];  // 160
	};
	static_assert(sizeof(PathingRequestFlyHover) == 0x188);

	class __declspec(novtable) PathingRequestFlyLand :
		public PathingRequestFly  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlyLand };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlyLand };

		// members
		ObjectRefHandle landingRef;                // 160
		NiPoint3        groundLocation;            // 164
		LANDING_TYPE    landingType;               // 170
		float           searchRadius;              // 174
		float           sphereRadius;              // 178
		std::uint16_t   maxSearchAttempts;         // 17C
		bool            searchOverridesGoalAngle;  // 17E
	};
	static_assert(sizeof(PathingRequestFlyLand) == 0x180);

	class __declspec(novtable) PathingRequestFlyOrbit :
		public PathingRequestFly  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlyOrbit };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlyOrbit };

		// members
		float        orbitRadius;     // 160
		std::int32_t orbitDirection;  // 164
	};
	static_assert(sizeof(PathingRequestFlyOrbit) == 0x168);

	class __declspec(novtable) PathingRequestFlyTakeOff :
		public PathingRequestFly  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestFlyTakeOff };
		static constexpr auto VTABLE{ VTABLE::PathingRequestFlyTakeOff };
	};
	static_assert(sizeof(PathingRequestFlyTakeOff) == 0x160);

	class __declspec(novtable) PathingRequestHide :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestHide };
		static constexpr auto VTABLE{ VTABLE::PathingRequestHide };

		// members
		BSPathingLocation threatLocation;  // 140
		float             minDistance;     // 170
	};
	static_assert(sizeof(PathingRequestHide) == 0x178);

	class __declspec(novtable) PathingRequestOptimalLocation :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestOptimalLocation };
		static constexpr auto VTABLE{ VTABLE::PathingRequestOptimalLocation };

		// members
		float innerRadius;  // 140
		float outerRadius;  // 144
		float minDistance;  // 148
		float maxDistance;  // 14C
	};
	static_assert(sizeof(PathingRequestOptimalLocation) == 0x150);

	class __declspec(novtable) PathingRequestRotate :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestRotate };
		static constexpr auto VTABLE{ VTABLE::PathingRequestRotate };
	};
	static_assert(sizeof(PathingRequestRotate) == 0x140);

	class __declspec(novtable) PathingRequestStopMoving :
		public PathingRequest  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestStopMoving };
		static constexpr auto VTABLE{ VTABLE::PathingRequestStopMoving };
	};
	static_assert(sizeof(PathingRequestStopMoving) == 0x140);

	// An order to what moves an actor, such as a new path, or an action at a path's node.
	class __declspec(novtable) MovementMessage :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessage };
		static constexpr auto VTABLE{ VTABLE::MovementMessage };

		virtual ~MovementMessage();  // 00

		// add
		virtual std::uint32_t        GetMessageType() const;                                // 01
		virtual std::uint32_t        GetType() const;                                       // 02
		virtual void                 Write(BSPathingStreamWrite& a_dst) const;              // 03
		virtual void                 Read(BSPathingStreamRead& a_src);                      // 04
		virtual void                 FixupNumericID(BSPathingNumericIDVisitor& a_visitor);  // 05
		virtual IPathFollowerAction* GetPathFollowerActionInterface();                      // 06
	};
	static_assert(sizeof(MovementMessage) == 0x10);

	class BSPathingNode
	{
	public:
		// members
		BSPathingLocation                location;      // 00
		BSTSmartPointer<MovementMessage> actionAtNode;  // 30
		NiPoint3                         tangent;       // 38
	};
	static_assert(sizeof(BSPathingNode) == 0x48);

	class BSVirtualPathingNode
	{
	public:
		// members
		BSPathingLocation                location;      // 00
		BSTSmartPointer<MovementMessage> actionAtNode;  // 30
	};
	static_assert(sizeof(BSVirtualPathingNode) == 0x38);

	// A path found: coarse over navmeshes that aren't loaded, node by node over those that are.
	class BSPathingSolution :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSPathingSolution);

		// members
		BSTSmallArray<BSVirtualPathingNode, 2> virtualPathingNodes;                // 08
		std::int32_t                           firstLoadedVirtualNodeIndex{ -1 };  // 88
		std::int32_t                           lastLoadedVirtualNodeIndex{ -1 };   // 8C
		BSTArray<BSPathingNode>                currentPathingNodes;                // 90
		float                                  goalRadius{ 0.0F };                 // A8
		bool                                   incompletePath{ false };            // AC
		bool                                   requestGoalUnused{ false };         // AD
	};
	static_assert(sizeof(BSPathingSolution) == 0xB0);

	// What the pathing threads answer a request with.
	class BSActorPathingMessage
	{
	public:
		// members
		PATHING_MESSAGE_TYPE               type{ PATHING_MESSAGE_TYPE::kUndefined };  // 00
		BSTSmartPointer<BSPathingRequest>  request;                                   // 08
		BSTSmartPointer<BSPathingSolution> solution;                                  // 10
	};
	static_assert(sizeof(BSActorPathingMessage) == 0x18);

	class BSActorPathingMessageQueue :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSActorPathingMessageQueue);

		// members
		BSTSmallArray<BSActorPathingMessage, 1> messages;      // 08
		BSSpinLock                              messagesLock;  // 30
	};
	static_assert(sizeof(BSActorPathingMessageQueue) == 0x38);

	class __declspec(novtable) IPathFollowerState
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathFollowerState };
		static constexpr auto VTABLE{ VTABLE::IPathFollowerState };

		enum class PATH_FOLLOWER_STATE_RESULT : std::uint32_t
		{
			kContinue = 0,
			kDone = 1
		};

		virtual ~IPathFollowerState();  // 00

		// add
		virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData& a_data, MovementPlannerAgentReturnDataSmallDelta& a_planner, MovementTweenerAgentOutputData& a_tweener) = 0;  // 01
		virtual void                       SaveGame(BSPathingStreamWrite& a_dst, const ICheckEndReachedFunctorMapper& a_mapper) const = 0;                                                         // 02
		virtual void                       LoadGame(BSPathingStreamRead& a_src, const ICheckEndReachedFunctorMapper& a_mapper) = 0;                                                                // 03
	};
	static_assert(sizeof(IPathFollowerState) == 0x8);

	// A worldspace or an interior on a way through doors.
	struct ParentSpaceNode
	{
	public:
		// members
		bool           isWorldSpace;  // 00
		TESWorldSpace* worldSpace;    // 08
		TESObjectCELL* interiorCell;  // 10
	};
	static_assert(sizeof(ParentSpaceNode) == 0x18);

	struct TeleportLink
	{
	public:
		// members
		TESObjectREFR* door;                  // 00
		NiPoint3       doorTeleportLocation;  // 08
	};
	static_assert(sizeof(TeleportLink) == 0x18);

	// The way between two places through load doors: the spaces it crosses and the doors between them.
	struct TeleportPath
	{
	public:
		// members
		BSTArray<ParentSpaceNode> spaces;                 // 00
		BSTArray<TeleportLink>    doors;                  // 18
		NiPoint3                  start;                  // 30
		NiPoint3                  end;                    // 3C
		bool                      worldMapOnly{ false };  // 48
	};
	static_assert(sizeof(TeleportPath) == 0x50);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageActorCollision :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageActorCollision };
		static constexpr auto VTABLE{ VTABLE::MovementMessageActorCollision };

		// members
		ActorHandle otherActor;  // 10
	};
	static_assert(sizeof(MovementMessageActorCollision) == 0x18);

	/**
	 * A MovementMessage about a path. Its one field, a reference-counted pointer at 10 its constructor copies and its
	 * destructor releases, is not mapped; each of its messages adds a field at 18.
	 */
	class __declspec(novtable) MovementMessagePathEvent :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessagePathEvent };
		static constexpr auto VTABLE{ VTABLE::MovementMessagePathEvent };

		// members
		BSTSmartPointer<BSPathingRequest> request;  // 10
	};
	static_assert(sizeof(MovementMessagePathEvent) == 0x18);

	/**
	 * A MovementMessagePathEvent of the engine's. Its own field at 18 is not mapped.
	 */
	class __declspec(novtable) MovementMessageNewPath :
		public MovementMessagePathEvent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageNewPath };
		static constexpr auto VTABLE{ VTABLE::MovementMessageNewPath };

		// members
		BSTSmartPointer<BSPathingSolution> path;  // 18
	};
	static_assert(sizeof(MovementMessageNewPath) == 0x20);

	/**
	 * A MovementMessageNewPath an actor sends to update its path request at once (Actor is its event source). It adds
	 * no fields.
	 */
	class __declspec(novtable) MovementMessageUpdateRequestImmediate :
		public MovementMessageNewPath  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageUpdateRequestImmediate };
		static constexpr auto VTABLE{ VTABLE::MovementMessageUpdateRequestImmediate };
	};
	static_assert(sizeof(MovementMessageUpdateRequestImmediate) == 0x20);

	/**
	 * A BSPathingDoor of the engine's.
	 */
	class __declspec(novtable) PathingDoor :
		public BSPathingDoor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingDoor };
		static constexpr auto VTABLE{ VTABLE::PathingDoor };

		// members
		std::uint32_t     doorID;     // 10
		ObjectRefHandle   door;       // 14
		BSPathingLocation thisSide;   // 18
		BSPathingLocation otherSide;  // 48
	};
	static_assert(sizeof(PathingDoor) == 0x78);

	/**
	 * A BSPathingCell of the engine's.
	 */
	class __declspec(novtable) PathingCell :
		public BSPathingCell  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingCell };
		static constexpr auto VTABLE{ VTABLE::PathingCell };

		// members
		std::uint32_t worldSpaceID;  // 10 - 0 for an interior
		std::uint32_t cellKey;       // 14 - the interior's form ID; outside, x in the high and y in the low 16 bits
	};
	static_assert(sizeof(PathingCell) == 0x18);

	/**
	 * A BSPathingLockData of the engine's.
	 */
	class __declspec(novtable) PathingLockData :
		public BSPathingLockData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingLockData };
		static constexpr auto VTABLE{ VTABLE::PathingLockData };

		/**
		 * What opens doors for an actor.
		 */
		struct ActorLockData
		{
		public:
			// members
			TESActorBase* actorBase;      // 00
			TESKey*       keys[2];        // 08
			TESKey**      otherKeys;      // 18 - when it has more than two
			std::uint8_t  otherKeyCount;  // 20
			bool          hasLockPick;    // 21
			bool          isAlarmed;      // 22
			bool          isGuard;        // 23
		};
		static_assert(sizeof(ActorLockData) == 0x28);

		// add
		virtual PathingLockData* Copy();  // 07

		// members
		ActorHandle   actor;          // 10
		ActorLockData lockData;       // 18
		bool          respectMinUse;  // 40
	};
	static_assert(sizeof(PathingLockData) == 0x48);

	/**
	 * A PathingRequest of the engine's.
	 */
	class __declspec(novtable) PathingRequestClosestGoal :
		public PathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestClosestGoal };
		static constexpr auto VTABLE{ VTABLE::PathingRequestClosestGoal };

		class PathBuilder;

		// members
		BSTArray<BSPathingLocation> goals;        // 140
		std::uint32_t               closestGoal;  // 158 - an index into goals
	};
	static_assert(sizeof(PathingRequestClosestGoal) == 0x160);

	/**
	 * A PathingRequest of the engine's.
	 */
	class __declspec(novtable) PathingRequestLOS :
		public PathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestLOS };
		static constexpr auto VTABLE{ VTABLE::PathingRequestLOS };

		// members
		BSTSmartPointer<BSPathingLOSGridMap> grid;                   // 140
		BSTArray<NiPoint3>                   ignoredLocations;       // 148
		float                                ignoredLocationRadius;  // 160
		NiPoint3                             searchCenter;           // 164
		float                                searchCenterRadius;     // 170
	};
	static_assert(sizeof(PathingRequestLOS) == 0x178);

	/**
	 * A BSPathingRequest of the engine's.
	 */
	class __declspec(novtable) QuestPathingRequest :
		public BSPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QuestPathingRequest };
		static constexpr auto VTABLE{ VTABLE::QuestPathingRequest };

		// members
		TeleportPath teleportPath;  // 140
	};
	static_assert(sizeof(QuestPathingRequest) == 0x190);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageDoor :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageDoor };
		static constexpr auto VTABLE{ VTABLE::MovementMessageDoor };

		// members
		BSTSmartPointer<BSPathingDoor> door;  // 10
	};
	static_assert(sizeof(MovementMessageDoor) == 0x18);

	/**
	 * A MovementMessageDoor of the engine's. It adds no fields to MovementMessageDoor.
	 */
	class __declspec(novtable) MovementMessageApproachingDoor :
		public MovementMessageDoor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageApproachingDoor };
		static constexpr auto VTABLE{ VTABLE::MovementMessageApproachingDoor };
	};
	static_assert(sizeof(MovementMessageApproachingDoor) == 0x18);

	/**
	 * A MovementMessage of the engine's. It adds no fields to MovementMessage.
	 */
	class __declspec(novtable) MovementMessageBlocked :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageBlocked };
		static constexpr auto VTABLE{ VTABLE::MovementMessageBlocked };
	};
	static_assert(sizeof(MovementMessageBlocked) == 0x10);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageFreezeDirection :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageFreezeDirection };
		static constexpr auto VTABLE{ VTABLE::MovementMessageFreezeDirection };

		// members
		std::uint32_t freezeType;  // 10 - 1: the legs keep their direction from here on; 0: nothing
		float         direction;   // 14
	};
	static_assert(sizeof(MovementMessageFreezeDirection) == 0x18);

	/**
	 * A MovementMessagePathEvent of the engine's. Its own field at 18 is not mapped.
	 */
	class __declspec(novtable) MovementMessagePathCleared :
		public MovementMessagePathEvent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessagePathCleared };
		static constexpr auto VTABLE{ VTABLE::MovementMessagePathCleared };

		// members
		BSTSmartPointer<BSPathingSolution> path;  // 18
	};
	static_assert(sizeof(MovementMessagePathCleared) == 0x20);

	/**
	 * A MovementMessagePathEvent of the engine's. Its own field at 18 is not mapped.
	 */
	class __declspec(novtable) MovementMessagePathComplete :
		public MovementMessagePathEvent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessagePathComplete };
		static constexpr auto VTABLE{ VTABLE::MovementMessagePathComplete };

		// members
		BSTSmartPointer<BSPathingSolution> path;  // 18
	};
	static_assert(sizeof(MovementMessagePathComplete) == 0x20);

	/**
	 * A MovementMessagePathEvent of the engine's. Its own field at 18 is not mapped.
	 */
	class __declspec(novtable) MovementMessagePathFailed :
		public MovementMessagePathEvent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessagePathFailed };
		static constexpr auto VTABLE{ VTABLE::MovementMessagePathFailed };

		// members
		BSTSmartPointer<BSPathingSolution> path;  // 18
	};
	static_assert(sizeof(MovementMessagePathFailed) == 0x20);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessagePlayIdle :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessagePlayIdle };
		static constexpr auto VTABLE{ VTABLE::MovementMessagePlayIdle };

		// members
		MovementCorrection                       correction;                // 10
		BSFixedString                            dynamicAnimationFilename;  // A0
		BSTSmartPointer<IMovementPlayIdleResult> requester;                 // A8
		std::uint32_t                            idleFormID;                // B0
	};
	static_assert(sizeof(MovementMessagePlayIdle) == 0xB8);

	/**
	 * A MovementMessage of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementMessageSetStaticPath :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageSetStaticPath };
		static constexpr auto VTABLE{ VTABLE::MovementMessageSetStaticPath };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(MovementMessageSetStaticPath) == 0x18);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageWarpToLocation :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageWarpToLocation };
		static constexpr auto VTABLE{ VTABLE::MovementMessageWarpToLocation };

		// members
		BSPathingLocation location;     // 10
		NiPoint3          eulerAngles;  // 40
	};
	static_assert(sizeof(MovementMessageWarpToLocation) == 0x50);

	/**
	 * A MovementMessage of the engine's.
	 */
	class __declspec(novtable) MovementMessageWarpToMultiple :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageWarpToMultiple };
		static constexpr auto VTABLE{ VTABLE::MovementMessageWarpToMultiple };

		// members
		BSTArray<MovementMessageWarpToLocation> locations;  // 10
	};
	static_assert(sizeof(MovementMessageWarpToMultiple) == 0x28);

	/**
	 * A BSPathingSpace of the engine's.
	 */
	class __declspec(novtable) PathingSpace :
		public BSPathingSpace  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingSpace };
		static constexpr auto VTABLE{ VTABLE::PathingSpace };

		// members
		TESForm*     space;  // 10 - a TESWorldSpace or a TESObjectCELL
		std::int32_t type;   // 18 - 1: a worldspace, 0: an interior
	};
	static_assert(sizeof(PathingSpace) == 0x20);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSPathing::CheckLineOfSightFilter
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathing__CheckLineOfSightFilter };
		static constexpr auto VTABLE{ VTABLE::BSPathing__CheckLineOfSightFilter };

		// add
		virtual ~CheckLineOfSightFilter();  // 00
		virtual bool CanCrossEdge();        // 01 - PDB: CheckLineOfSightFilterMisc::CanCrossEdge(BSFastNavmeshEdgeHandle const &,BSFastNavmeshEdgeHandle const &)
	};
	static_assert(sizeof(BSPathing::CheckLineOfSightFilter) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSPathing::EdgeFoundVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathing__EdgeFoundVisitor };
		static constexpr auto VTABLE{ VTABLE::BSPathing__EdgeFoundVisitor };

		// add
		virtual ~EdgeFoundVisitor();                                                                                      // 00
		virtual BSContainer::ForEachResult operator()(BSNavmesh* a_mesh, std::uint16_t a_triangle, std::int32_t a_edge);  // 01
	};
	static_assert(sizeof(BSPathing::EdgeFoundVisitor) == 0x8);

	/**
	 * A BSPathingRequest of the engine's.
	 */
	class __declspec(novtable) CombatPathingRequest :
		public BSPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequest };
		static constexpr auto VTABLE{ VTABLE::CombatPathingRequest };

		// add
		virtual bool SetupSearch(CombatNavmeshSearch* a_combatNavmeshSearch);              // 08
		virtual bool StartSearch(CombatNavmeshSearch* a_search);                           // 09
		virtual bool FinishSearch(CombatNavmeshSearch* a_search);                          // 0A
		virtual void FinishedPath(BSTSmartPointer<BSPathingSolution>& a_pathingSolution);  // 0B
		virtual void Unk_0C();                                                             // 0C
		virtual void FinishedBuilding(CombatPathBuilder* a_combatPathBuilder);             // 0D
		virtual void GetBuilderType();                                                     // 0E - PDB: CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::GetBuilderType(void)
		virtual void CreateBuilder();                                                      // 0F - PDB: CombatPathingRequestCovered::CreateBuilder(BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>&)
		virtual void SaveGame(BGSSaveGameBuffer* a_buffer);                                // 10
		virtual void LoadGame(BGSLoadGameBuffer* a_buffer);                                // 11

		// members
		ActorHandle                        actor;           // 140
		std::uint32_t                      flags;           // 144
		float                              targetHeight;    // 148
		float                              searchRadius;    // 14C
		float                              searchDistance;  // 150
		std::uint32_t                      unk154;          // 154
		NiPointer<CombatPathingSearchArea> searchArea;      // 158
		BSTSmartPointer<BSPathingSolution> updatingPath;    // 160
	};
	static_assert(sizeof(CombatPathingRequest) == 0x168);

	/**
	 * A CombatPathingRequest of the engine's.
	 */
	class __declspec(novtable) CombatPathingRequestAdapter :
		public CombatPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequestAdapter };
		static constexpr auto VTABLE{ VTABLE::CombatPathingRequestAdapter };

		// members
		BSTSmartPointer<PathingRequest> request;  // 168
	};
	static_assert(sizeof(CombatPathingRequestAdapter) == 0x170);

	/**
	 * A CombatPathingRequest of the engine's.
	 */
	class __declspec(novtable) CombatPathingRequestCovered :
		public CombatPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequestCovered };
		static constexpr auto VTABLE{ VTABLE::CombatPathingRequestCovered };

		// members
		NiPointer<CombatCoverSearch>       coverSearch;  // 168
		BSTSmartPointer<BSPathingSolution> path;         // 170
		std::uint64_t                      unk178;       // 178
		std::uint64_t                      unk180;       // 180
		std::uint32_t                      pathNode;     // 188
	};
	static_assert(sizeof(CombatPathingRequestCovered) == 0x190);

	/**
	 * A CombatPathingRequest of the engine's.
	 */
	class __declspec(novtable) CombatPathingRequestMultiGoal :
		public CombatPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequestMultiGoal };
		static constexpr auto VTABLE{ VTABLE::CombatPathingRequestMultiGoal };

		struct WeightedGoal;

		// members
		BSTArray<WeightedGoal>             goals;          // 168
		BSTArray<BSFastNavmeshTriLocation> goalLocations;  // 180 - where each goal is on the navmesh, while it searches
		std::uint32_t                      chosenGoal;     // 198
	};
	static_assert(sizeof(CombatPathingRequestMultiGoal) == 0x1A0);

	/**
	 * A CombatPathingRequest of the engine's. It adds no fields to CombatPathingRequest.
	 */
	class __declspec(novtable) CombatPathingRequestStandard :
		public CombatPathingRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequestStandard };
		static constexpr auto VTABLE{ VTABLE::CombatPathingRequestStandard };
	};
	static_assert(sizeof(CombatPathingRequestStandard) == 0x168);

	/**
	 * A MovementMessage of the engine's. It adds no fields to MovementMessage.
	 */
	class __declspec(novtable) CombatPathMovementMessage :
		public MovementMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathMovementMessage };
		static constexpr auto VTABLE{ VTABLE::CombatPathMovementMessage };

		// add
		virtual void ProcessMessage();  // 07 - PDB: CombatPathMovementMessageEvent<CombatPathTeleportEvent>::ProcessMessage(Actor*)
	};
	static_assert(sizeof(CombatPathMovementMessage) == 0x10);

	/**
	 * A PathingLockData of the engine's. It adds no fields to PathingLockData.
	 */
	class __declspec(novtable) CombatSearchLockData :
		public PathingLockData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatSearchLockData };
		static constexpr auto VTABLE{ VTABLE::CombatSearchLockData };
	};
	static_assert(sizeof(CombatSearchLockData) == 0x48);

	/**
	 * A IPathFollowerState of the engine's.
	 */
	class __declspec(novtable) PathFollowerStateFollowPathToParameter :
		public IPathFollowerState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathFollowerStateFollowPathToParameter };
		static constexpr auto VTABLE{ VTABLE::PathFollowerStateFollowPathToParameter };

		// members
		std::uint64_t                  pad08;                    // 08
		NiPoint3A                      goalPosition;             // 10
		const ICheckEndReachedFunctor* endReachedFunctor;        // 20
		BSTSmartPointer<PathIdleData>  animationAtEnd;           // 28
		float                          nextNodeSpeed;            // 30
		float                          nextNodeParameter;        // 34
		bool                           actorToPathContributing;  // 38
		bool                           passedParameterIsGoal;    // 39
		bool                           nextNodeSpeedNormalized;  // 3A
	};
	static_assert(sizeof(PathFollowerStateFollowPathToParameter) == 0x40);

	/**
	 * A IPathFollowerState of the engine's.
	 */
	class __declspec(novtable) PathFollowerStateKeepLastDirection :
		public IPathFollowerState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathFollowerStateKeepLastDirection };
		static constexpr auto VTABLE{ VTABLE::PathFollowerStateKeepLastDirection };

		// members
		std::uint64_t                  pad08;              // 08
		NiPoint3A                      lastDirection;      // 10
		float                          lastSpeed;          // 20
		const ICheckEndReachedFunctor* endReachedFunctor;  // 28
	};
	static_assert(sizeof(PathFollowerStateKeepLastDirection) == 0x30);

	/**
	 * A IPathFollowerState of the engine's.
	 */
	class __declspec(novtable) PathFollowerStatePlayIdle :
		public IPathFollowerState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathFollowerStatePlayIdle };
		static constexpr auto VTABLE{ VTABLE::PathFollowerStatePlayIdle };

		// members
		BSTSmartPointer<PathIdleData> idleData;  // 08
		std::uint32_t                 state;     // 10
	};
	static_assert(sizeof(PathFollowerStatePlayIdle) == 0x18);

	/**
	 * A IPathFollowerState of the engine's.
	 */
	class __declspec(novtable) PathFollowerStateShortcut :
		public IPathFollowerState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathFollowerStateShortcut };
		static constexpr auto VTABLE{ VTABLE::PathFollowerStateShortcut };

		// members
		bhkCollisionQueryResultHandle castResult;     // 08
		hkRefPtr<hknpSphereShape>     castShape;      // 10
		float                         nextCheckTime;  // 18 - in seconds
		std::uint32_t                 startNode;      // 1C
		std::uint32_t                 targetNode;     // 20
		bool                          canShortcut;    // 24
	};
	static_assert(sizeof(PathFollowerStateShortcut) == 0x28);

	/**
	 * A location behind cover.
	 */
	class __declspec(novtable) PathingCoverLocation :
		public BSPathingLocation  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingCoverLocation };
		static constexpr auto VTABLE{ VTABLE::PathingCoverLocation };

		// add
		virtual ~PathingCoverLocation();  // 00

		/**
		 * Read and Write hide BSPathingLocation's non-virtual ones: they call those for the base part, then read or
		 * write the cover's own fields. Call BSPathingLocation::Read / Write by name for the base part alone.
		 */
		virtual void Read(BSPathingStreamRead& a_src);          // 01 - result unproven (void kept)
		virtual void Write(BSPathingStreamWrite& a_dst) const;  // 02 - result unproven (void kept)

		// members
		NiPoint3     leftVertex;        // 38 - of the triangle's edge that is the cover
		NiPoint3     rightVertex;       // 44
		NiPoint3     coverNormal;       // 50 - level, of length 1, at a right angle to the edge
		std::uint8_t coverHeight;       // 5C
		bool         standCover;        // 5D - as high as the actor
		bool         higherThanCrouch;  // 5E - higher than the sneaking actor
		bool         leftEdgeOpen;      // 5F
		bool         rightEdgeOpen;     // 60
		std::uint8_t edge;              // 61
		std::uint8_t state;             // 62
	};
	static_assert(sizeof(PathingCoverLocation) == 0x68);

	struct BSFastNavmeshEdgeHandle;
	struct BSPathSmootherPOVLink;
	struct BSPathSmootherPOVNode;
	class CombatNavmeshSearchNode;

	/**
	 * The non-polymorphic base of every AStarSearch: its reference count. It has no function of its own in any exe.
	 */
	struct AStarSearchBase :
		public BSIntrusiveRefCounted  // 00
	{
	public:
	};
	static_assert(sizeof(AStarSearchBase) == 0x4);

	/**
	 * The engine's A* search over nodes of type Node joined by links of type Link. N is the inline capacity of the
	 * small array at 138 (N 8-byte entries; the constructor sets its local flag): the only part that depends on the
	 * arguments, so the size is 0x150 + 8 * N on every runtime (constructors OG 1075637, 985005, 850553, 1206182).
	 */
	template <class Node, class Link, std::uint32_t N>
	class __declspec(novtable) AStarSearch :
		public AStarSearchBase  // 08
	{
	public:
		// add
		virtual ~AStarSearch();         // 00
		virtual void Unk_01() = 0;      // 01
		virtual bool IsGoalNode() = 0;  // 02 - PDB: NavMeshSearchHide::IsGoalNode(AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> const *)

		// members
		std::uint8_t            unk10[0x100];  // 10 - the nodes, the tree that finds one by its key, the queue
		void*                   bestNode;      // 110 - so far, when the goal isn't reached
		void*                   currentNode;   // 118 - taken off the queue and looked at next; null when the queue is empty
		void*                   startNode;     // 120
		std::uint64_t           unk128;        // 128
		std::uint64_t           unk130;        // 130
		BSTSmallArray<void*, N> unk138;        // 138
		bool                    unk148;        // 148 + 8 * N
	};
	static_assert(sizeof(AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>) == 0x168);
	static_assert(sizeof(AStarSearch<BSFastNavmeshTriLocation, void*, 3>) == 0x168);
	static_assert(sizeof(AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>) == 0x168);
	static_assert(sizeof(AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>) == 0x200);
	static_assert(sizeof(AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>) == 0x1B0);
	static_assert(sizeof(AStarSearch<ParentSpaceNode, TeleportLink, 1>) == 0x158);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) BSNavmeshInfoSearch :
		public AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor>, 22>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshInfoSearch };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshInfoSearch };

		// members
		NiPoint3             startLocation;         // 200
		const BSNavmeshInfo* startMesh;             // 210
		NiPoint3             goalLocation;          // 218
		const BSNavmeshInfo* goalMesh;              // 228
		BSPathingLockData*   actorLockData;         // 230
		std::uint32_t        doorLockDisposition;   // 238
		bool                 sameSpace;             // 23C
		bool                 reverseDoorLockCheck;  // 23D
		bool                 restrictToLoadedArea;  // 23E
	};
	static_assert(sizeof(BSNavmeshInfoSearch) == 0x240);

	/**
	 * A BSNavmeshInfoSearch over the precomputed navmesh-info paths. It adds no fields.
	 */
	class __declspec(novtable) BSPrecomputedNavmeshInfoSearch :
		public BSNavmeshInfoSearch  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPrecomputedNavmeshInfoSearch };
		static constexpr auto VTABLE{ VTABLE::BSPrecomputedNavmeshInfoSearch };
	};
	static_assert(sizeof(BSPrecomputedNavmeshInfoSearch) == 0x240);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) BSNavmeshSearch :
		public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshSearch };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshSearch };

		// members
		BSFastNavmeshTriLocation startLocation;                // 168
		BSFastNavmeshTriLocation goalLocation;                 // 188
		INavmeshSearchFilterSet* filters;                      // 1A8
		float                    preferredTriangleMultiplier;  // 1B0
	};
	static_assert(sizeof(BSNavmeshSearch) == 0x1B8);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) BSPathSmootherPOVSearch :
		public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathSmootherPOVSearch };
		static constexpr auto VTABLE{ VTABLE::BSPathSmootherPOVSearch };

		// members
		const BSPathingRequest&                       request;              // 1B0
		BSFastNavmeshTriLocation                      startLocation;        // 1B8
		BSFastNavmeshTriLocation                      goalLocation;         // 1D8
		IPathSmootherRayCast&                         preferredRayCast;     // 1F8
		ISmoothingRayValidator&                       rayValidator;         // 200
		IPathingNodeGenerator&                        nodeGenerator;        // 208
		const BSScrapArray<BSFastNavmeshTriLocation>& triangles;            // 210
		const BSScrapArray<BSFastNavmeshEdgeHandle>&  edges;                // 218
		BSScrapArray<BSFastNavmeshEdgeHandle>&        badNodes;             // 220
		BSScrapArray<BSPathSmootherPOV*>              leftPOVs;             // 228
		BSScrapArray<BSPathSmootherPOV*>              rightPOVs;            // 248
		BSScrapArray<BSPathSmootherPOV*>              avoidNodePOVs;        // 268
		BSScrapArray<BSPathSmootherPOV*>              startEdgeHelperPOVs;  // 288
		BSScrapArray<BSPathSmootherPOV*>              goalEdgeHelperPOVs;   // 2A8
		BSScrapArray<BSPathSmootherPOV*>              avoidNodeHelperPOVs;  // 2C8
		std::uint64_t                                 unk2E8;               // 2E8
		BSPathSmootherPOV*                            goalPOV;              // 2F0
		void*                                         tracker;              // 2F8
	};
	static_assert(sizeof(BSPathSmootherPOVSearch) == 0x300);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) CombatNavmeshSearch :
		public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatNavmeshSearch };
		static constexpr auto VTABLE{ VTABLE::CombatNavmeshSearch };

		// add
		virtual void AddStartNode();     // 03 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::AddStartNode(BSFastNavmeshTriLocation&,float)
		virtual void AddStartNodes();    // 04 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation>&)
		virtual void AddNode();          // 05 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::AddNode(CombatNavmeshSearchNode&,BSFastNavmeshEdgeHandle&,AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>*,float)
		virtual void AddGoalNode();      // 06 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>&,NiPoint3&,ushort)
		virtual void Search();           // 07 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::Search(void)
		virtual void GetGoalPolicy();    // 08 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::GetGoalPolicy(uint)
		virtual void GetSearchPolicy();  // 09 - PDB: CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::GetSearchPolicy(uint)

		// members
		CombatPathBuilder*                    builder;            // 168
		BSTSmartPointer<CombatPathingRequest> request;            // 170
		BSTArray<CombatNavmeshSearchNode>     nodes;              // 178
		BSTArray<BSFastNavmeshEdgeHandle>     links;              // 190
		BSTArray<CombatNavmeshSearchNode>     waypoints;          // 1A8
		const void*                           alternateGoalNode;  // 1C0
		std::uint32_t                         state;              // 1C8
	};
	static_assert(sizeof(CombatNavmeshSearch) == 0x1D0);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchFitSphere :
		public AStarSearch<BSFastNavmeshTriLocation, void*, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchFitSphere };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchFitSphere };

		// members
		NiPoint3                                                             searchCenter;         // 168
		float                                                                searchRadius;         // 174
		float                                                                sphereRadius;         // 178
		BSTArray<BSTSmartPointer<BSNavmesh>>                                 keptNavmeshes;        // 180 - so that none goes while its triangles are searched
		BSPathingAvoidNodeArray*                                             avoidNodes;           // 198
		bool                                                                 allowWaterTriangles;  // 1A0
		REX::EnumSet<BSPathingActorAttributes::TRAVERSAL_TYPE, std::uint8_t> traversalFlags;       // 1A1
	};
	static_assert(sizeof(NavMeshSearchFitSphere) == 0x1A8);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchFlee :
		public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchFlee };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchFlee };

		// members
		BSTSmartPointer<PathingRequestFlee> request;                // 168
		std::uint8_t                        unk170[0x20];           // 170
		NiPoint3                            avoidNodeCenter;        // 190
		float                               distanceUpperBound;     // 19C
		bool                                favorGoingTowardsGoal;  // 1A0
		NiPoint3                            goalLocation;           // 1A4
	};
	static_assert(sizeof(NavMeshSearchFlee) == 0x1B0);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchLOS :
		public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchLOS };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchLOS };

		// members
		BSTSmartPointer<PathingRequestLOS> request;                     // 168
		BSFastNavmeshTriLocation           startLocation;               // 170
		BSPathingLOSMap*                   losMap;                      // 190
		bool                               hasGoalNode;                 // 198
		BSFastNavmeshTriLocation           goalLocation;                // 1A0
		std::int8_t                        minLOSScore;                 // 1C0
		const void*                        firstIgnoredGoal;            // 1C8
		const void*                        lastValidNode;               // 1D0
		const void*                        closestNode;                 // 1D8
		float                              closestNodeDistanceSquared;  // 1E0
	};
	static_assert(sizeof(NavMeshSearchLOS) == 0x1E8);

	/**
	 * A AStarSearch of the engine's.
	 */
	class __declspec(novtable) TeleportDoorSearch :
		public AStarSearch<ParentSpaceNode, TeleportLink, 1>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TeleportDoorSearch };
		static constexpr auto VTABLE{ VTABLE::TeleportDoorSearch };

		// members
		ParentSpaceNode    startSpaceNode;       // 158
		BSPathingLocation  startLocation;        // 170
		ParentSpaceNode    goalNode;             // 1A0
		std::uint32_t      restrictions;         // 1B8
		float              maxDistance;          // 1BC
		BSPathingLockData* lockData;             // 1C0
		std::uint32_t      doorLockDisposition;  // 1C8
	};
	static_assert(sizeof(TeleportDoorSearch) == 0x1D0);

	namespace VelocityObstacle::Utilities
	{
		/**
		 * A BSPathing::EdgeFoundVisitor of the engine's.
		 */
		struct __declspec(novtable) BuildOpenEdgeListsVisitor :
			public BSPathing::EdgeFoundVisitor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VelocityObstacle__Utilities__BuildOpenEdgeListsVisitor };
			static constexpr auto VTABLE{ VTABLE::VelocityObstacle__Utilities__BuildOpenEdgeListsVisitor };

			// members
			BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle>*>&                     edgeLists;      // 08
			BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>& keptNavmeshes;  // 10
			NiPoint3                                                                  center;         // 18
			float                                                                     radius;         // 24
			bool                                                                      facingOnly;     // 28
		};
		static_assert(sizeof(BuildOpenEdgeListsVisitor) == 0x30);
	}

	/**
	 * A IPathFollowerState of the engine's.
	 */
	class __declspec(novtable) PathFollowerStateTurnToAngle :
		public IPathFollowerState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathFollowerStateTurnToAngle };
		static constexpr auto VTABLE{ VTABLE::PathFollowerStateTurnToAngle };

		// members
		BSPathingFaceTarget faceTarget;  // 08
	};
	static_assert(sizeof(PathFollowerStateTurnToAngle) == 0x28);

	/**
	 * A BSPathing::CheckLineOfSightFilter of the engine's.
	 */
	struct __declspec(novtable) CheckLineOfSightFilterMisc :
		public BSPathing::CheckLineOfSightFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckLineOfSightFilterMisc };
		static constexpr auto VTABLE{ VTABLE::CheckLineOfSightFilterMisc };

		// members
		bool isLargeCreature;  // 08
	};
	static_assert(sizeof(CheckLineOfSightFilterMisc) == 0x10);

	/**
	 * A BSNavmeshSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchMaxCost :
		public BSNavmeshSearch  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchMaxCost };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchMaxCost };

		// members
		const BSPathingRequest&                      request;            // 1B8
		const BSScrapArray<BSFastNavmeshEdgeHandle>& badNodes;           // 1C0
		const BSScrapArray<const BSNavmeshInfo*>&    highLevelSolution;  // 1C8
		float                                        maxDistance;        // 1D0
		bool                                         hasGoalNode;        // 1D4
	};
	static_assert(sizeof(NavMeshSearchMaxCost) == 0x1D8);

	/**
	 * A BSNavmeshSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchMultipleGoals :
		public BSNavmeshSearch  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchMultipleGoals };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchMultipleGoals };

		// members
		BSScrapArray<std::uint64_t> goalNodeKeys;  // 1B8
		std::uint32_t               unk1D8;        // 1D8
	};
	static_assert(sizeof(NavMeshSearchMultipleGoals) == 0x1E0);

	/**
	 * A BSNavmeshSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchSLPoint :
		public BSNavmeshSearch  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchSLPoint };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchSLPoint };

		// members
		NiPoint3                                     goalPoint;          // 1B8
		NiPoint3                                     rightUnitVector;    // 1C4
		NiPoint3                                     testStartPoint;     // 1D0
		const PathingRequestSafeStraightLine&        request;            // 1E0
		const BSScrapArray<BSFastNavmeshEdgeHandle>& badNodes;           // 1E8
		const BSScrapArray<const BSNavmeshInfo*>&    highLevelSolution;  // 1F0
		float                                        minValidRadius;     // 1F8
		float                                        maxValidRadius;     // 1FC
	};
	static_assert(sizeof(NavMeshSearchSLPoint) == 0x200);

	/**
	 * The game's side of BSPathing: what turns a reference or a place into a location on the navmesh.
	 */
	class __declspec(novtable) Pathing :
		public BSPathing,                            // 00
		public BSPathingCellManager,                 // 38
		public BSTEventSink<CellAttachDetachEvent>,  // 40
		public BSTSingletonSDM<Pathing>,             // 48
		public MovementManager                       // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::Pathing };
		static constexpr auto VTABLE{ VTABLE::Pathing };

		[[nodiscard]] static Pathing* GetSingleton()
		{
			static REL::Relocation<Pathing**> singleton{ REL::RelocationID(358426, 2688746, 358426, 4796010) };  // VR: tested
			return *singleton;
		}

		/**
		 * Where a_ref is, with its cell; the navmesh and triangle aren't looked up yet (BSPathingLocation::ResolveNavMeshInfo).
		 */
		[[nodiscard]] BSPathingLocation MakePathingLocation(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&Pathing::MakePathingLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(689281, 2212578) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Finds the load doors on the way from one place to another. The first argument isn't read. a_restriction and
		 * a_lockDisposition are the engine's TELEPORT_DOOR_PATH_RESTRICTION and DOOR_LOCK_DISPOSITION, whose values
		 * aren't mapped.
		 */
		[[nodiscard]] static bool BuildTeleportDoorPath(void* a_unused, BSPathingLocation& a_from, BSPathingLocation& a_to, TeleportPath* a_path, std::uint32_t a_restriction, float a_range, BSPathingLockData* a_locks, std::uint32_t a_lockDisposition)
		{
			using func_t = decltype(&Pathing::BuildTeleportDoorPath);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112543, 2212598) };  // VR: checked
			return func(a_unused, a_from, a_to, a_path, a_restriction, a_range, a_locks, a_lockDisposition);
		}

		/**
		 * A place in a cell for the path finding, by a position. The engine's name is MakePathingLocation too; this
		 * one is ours, to keep the two apart.
		 */
		[[nodiscard]] BSPathingLocation MakePathingLocationInCell(const NiPoint3& a_position, TESObjectCELL* a_cell)
		{
			using func_t = decltype(&Pathing::MakePathingLocationInCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(595941, 2212579) };  // VR: checked
			return func(this, a_position, a_cell);
		}

		/**
		 * The cell of the pathing data a reference stands in, made when it isn't there. False without one.
		 */
		[[nodiscard]] bool GetPathingCell(const TESObjectREFR* a_ref, BSTSmartPointer<BSPathingCell>& a_cell)
		{
			using func_t = decltype(&Pathing::GetPathingCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(239739, 2212624) };  // VR: checked
			return func(this, a_ref, a_cell);
		}

		// members
		BSSpinLock                                                      cellCacheLock;      // 88
		std::uint8_t                                                    loadedCells[0x30];  // 90 - a hash map of the loaded cells
		BSTArray<BSTTuple<std::uint64_t, BSTSmartPointer<PathingCell>>> recentCells;        // C0 - by the time they were left
	};
	static_assert(sizeof(Pathing) == 0xD8);

	/**
	 * A BSPathingStreamRead of the engine's.
	 */
	class __declspec(novtable) BSPathingStreamSimpleBufferRead :
		public BSPathingStreamRead  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingStreamSimpleBufferRead };
		static constexpr auto VTABLE{ VTABLE::BSPathingStreamSimpleBufferRead };

		// override (BSPathingStreamRead)
		bool DoRead(BSFixedString& a_fixedString) override;                    // 00
		bool DoRead(float& a_value) override;                                  // 01
		bool DoRead(std::uint64_t& a_number) override;                         // 02
		bool DoRead(std::int64_t& a_number) override;                          // 03
		bool DoRead(std::uint32_t& a_number) override;                         // 04
		bool DoRead(std::int32_t& a_number) override;                          // 05
		bool DoRead(std::uint16_t& a_number) override;                         // 06
		bool DoRead(std::int16_t& a_number) override;                          // 07
		bool DoRead(std::uint8_t& a_byte) override;                            // 08
		bool DoRead(char& a_name) override;                                    // 09
		bool DoRead(bool& a_flag) override;                                    // 0A
		bool DoReadNumericID(std::uint32_t& a_number, bool& a_flag) override;  // 0B
		bool DoReadNumericID(std::uint32_t& a_number) override;                // 0C
		void GetType() override;                                               // 11
		void Unk_12() override;                                                // 12
		bool GetDynamicDataVersionNumber() override;                           // 13

		// members
		const char*   buffer;   // 08
		const char*   current;  // 10
		std::uint32_t size;     // 18
	};
	static_assert(sizeof(BSPathingStreamSimpleBufferRead) == 0x20);

	/**
	 * A BSPathingStreamWrite of the engine's.
	 */
	class __declspec(novtable) BSPathingStreamSimpleBufferWrite :
		public BSPathingStreamWrite  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingStreamSimpleBufferWrite };
		static constexpr auto VTABLE{ VTABLE::BSPathingStreamSimpleBufferWrite };

		// override (BSPathingStreamWrite)
		bool DoWrite(BSFixedString& a_fixedString) override;     // 00
		bool DoWrite(float a_value) override;                    // 01
		bool DoWrite(std::uint64_t a_number) override;           // 02
		bool DoWrite(std::int64_t a_number) override;            // 03
		bool DoWrite(std::uint32_t a_number) override;           // 04
		bool DoWrite(std::int32_t a_number) override;            // 05
		bool DoWrite(std::uint16_t a_number) override;           // 06
		bool DoWrite(std::int16_t a_number) override;            // 07
		bool DoWrite(std::uint8_t a_byte) override;              // 08
		bool DoWrite(char a_name) override;                      // 09
		bool DoWrite(bool a_flag) override;                      // 0A
		bool DoWriteNumericID(std::uint32_t a_number) override;  // 0B
		void GetType() override;                                 // 10

		// members
		char*         buffer;   // 08
		char*         current;  // 10
		std::uint32_t size;     // 18
	};
	static_assert(sizeof(BSPathingStreamSimpleBufferWrite) == 0x20);

	/**
	 * An AStarSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchClosePoint :
		public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchClosePoint };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchClosePoint };

		// members
		BSTSmartPointer<PathingRequestClosePoint> request;             // 168
		BSFastNavmeshTriLocation                  startLocation;       // 170
		float                                     minDistance;         // 190 - a random one between the request's two
		std::uint8_t                              unk194[0x18];        // 194
		NiPoint3                                  avoidNodeCenter;     // 1AC
		float                                     distanceUpperBound;  // 1B8
		void*                                     filters;             // 1C0
		bool                                      allowWater;          // 1C8
	};
	static_assert(sizeof(NavMeshSearchClosePoint) == 0x1D0);

	/**
	 * A BSNavmeshSearch of the engine's.
	 */
	class __declspec(novtable) NavMeshSearchHide :
		public BSNavmeshSearch  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshSearchHide };
		static constexpr auto VTABLE{ VTABLE::NavMeshSearchHide };

		// override (BSNavmeshSearch)
		~NavMeshSearchHide() override;  // 00
		bool IsGoalNode() override;     // 02 - PDB: NavMeshSearchHide::IsGoalNode(AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> const *)

		// members
		const PathingRequestHide& hideRequest;         // 1B8
		BSFastNavmeshTriLocation  hideStartNode;       // 1C0
		std::uint64_t             unk1E0;              // 1E0
		std::uint64_t             unk1E8;              // 1E8
		NiPoint3                  avoidNodeCenter;     // 1F0
		float                     distanceUpperBound;  // 1FC
		NiPoint3                  threatLocation;      // 200
	};
	static_assert(sizeof(NavMeshSearchHide) == 0x210);

	/**
	 * A BSPathingStreamRead of the engine's.
	 */
	class __declspec(novtable) PathingStreamLoadGame :
		public BSPathingStreamRead  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingStreamLoadGame };
		static constexpr auto VTABLE{ VTABLE::PathingStreamLoadGame };

		// override (BSPathingStreamRead)
		bool DoRead(BSFixedString& a_fixedString) override;                                      // 00
		bool DoRead(float& a_value) override;                                                    // 01
		bool DoRead(std::uint64_t& a_number) override;                                           // 02
		bool DoRead(std::int64_t& a_number) override;                                            // 03
		bool DoRead(std::uint32_t& a_number) override;                                           // 04
		bool DoRead(std::int32_t& a_number) override;                                            // 05
		bool DoRead(std::uint16_t& a_number) override;                                           // 06
		bool DoRead(std::int16_t& a_number) override;                                            // 07
		bool DoRead(std::uint8_t& a_byte) override;                                              // 08
		bool DoRead(char& a_name) override;                                                      // 09
		bool DoRead(bool& a_flag) override;                                                      // 0A
		bool DoReadNumericID(std::uint32_t& a_number, bool& a_flag) override;                    // 0B
		bool DoReadNumericID(std::uint32_t& a_number) override;                                  // 0C
		void Unk_0D() override;                                                                  // 0D
		void Unk_0E() override;                                                                  // 0E
		void DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult>& a_result) override;  // 0F
		void GetType() override;                                                                 // 11
		void Unk_12() override;                                                                  // 12
		bool GetDynamicDataVersionNumber() override;                                             // 13

		// members
		BGSLoadGameBuffer* buffer;  // 08
	};
	static_assert(sizeof(PathingStreamLoadGame) == 0x10);

	/**
	 * A BSPathingStreamRead of the engine's.
	 */
	class __declspec(novtable) PathingStreamMasterFileRead :
		public BSPathingStreamRead  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingStreamMasterFileRead };
		static constexpr auto VTABLE{ VTABLE::PathingStreamMasterFileRead };

		// override (BSPathingStreamRead)
		bool DoRead(BSFixedString& a_fixedString) override;                    // 00
		bool DoRead(float& a_value) override;                                  // 01
		bool DoRead(std::uint64_t& a_number) override;                         // 02
		bool DoRead(std::int64_t& a_number) override;                          // 03
		bool DoRead(std::uint32_t& a_number) override;                         // 04
		bool DoRead(std::int32_t& a_number) override;                          // 05
		bool DoRead(std::uint16_t& a_number) override;                         // 06
		bool DoRead(std::int16_t& a_number) override;                          // 07
		bool DoRead(std::uint8_t& a_byte) override;                            // 08
		bool DoRead(char& a_name) override;                                    // 09
		bool DoRead(bool& a_flag) override;                                    // 0A
		bool DoReadNumericID(std::uint32_t& a_number, bool& a_flag) override;  // 0B
		bool DoReadNumericID(std::uint32_t& a_number) override;                // 0C
		void GetType() override;                                               // 11
		void Unk_12() override;                                                // 12
		bool GetDynamicDataVersionNumber() override;                           // 13

		// members
		const std::uint8_t* current;  // 08
		TESFile*            file;     // 10
	};
	static_assert(sizeof(PathingStreamMasterFileRead) == 0x18);

	/**
	 * A BSPathingStreamWrite of the engine's.
	 */
	class __declspec(novtable) PathingStreamSaveGame :
		public BSPathingStreamWrite  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingStreamSaveGame };
		static constexpr auto VTABLE{ VTABLE::PathingStreamSaveGame };

		// override (BSPathingStreamWrite)
		bool DoWrite(BSFixedString& a_fixedString) override;     // 00
		bool DoWrite(float a_value) override;                    // 01
		bool DoWrite(std::uint64_t a_number) override;           // 02
		bool DoWrite(std::int64_t a_number) override;            // 03
		bool DoWrite(std::uint32_t a_number) override;           // 04
		bool DoWrite(std::int32_t a_number) override;            // 05
		bool DoWrite(std::uint16_t a_number) override;           // 06
		bool DoWrite(std::int16_t a_number) override;            // 07
		bool DoWrite(std::uint8_t a_byte) override;              // 08
		bool DoWrite(char a_name) override;                      // 09
		bool DoWrite(bool a_flag) override;                      // 0A
		bool DoWriteNumericID(std::uint32_t a_number) override;  // 0B
		void Unk_0C() override;                                  // 0C
		void Unk_0D() override;                                  // 0D
		void Unk_0E() override;                                  // 0E
		void GetType() override;                                 // 10

		// members
		BGSSaveGameBuffer* buffer;  // 08
	};
	static_assert(sizeof(PathingStreamSaveGame) == 0x10);

	/**
	 * What the AI asks for its paths: it hands the requests to the path server.
	 */
	class BSPathManager
	{
	public:
		/**
		 * The game's one, made when it is first asked for.
		 */
		[[nodiscard]] static BSPathManager* QInstance()
		{
			using func_t = decltype(&BSPathManager::QInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1381662, 2188695) };  // VR: tested
			return func();
		}

		/**
		 * The object behind QInstance, which makes it when it is first asked for: null pointers until then.
		 */
		[[nodiscard]] static BSPathManager* GetSingletonData()
		{
			static REL::Relocation<BSPathManager*> data{ REL::RelocationID(265402, 2688750, 265402, 4796014) };  // VR: tested
			return data.get();
		}

		// members
		PathManagerImpl* impl;            // 00
		std::uint64_t    unk08;           // 08
		std::uint64_t    unk10;           // 10
		std::uint8_t     unk18;           // 18
		bool             forceImmediate;  // 19 - a path is computed at once, not in the queue
	};

	/**
	 * The path server behind BSPathManager: its queues and its thread.
	 */
	class PathManagerImpl
	{
	public:
		/**
		 * A task that is done, or a call to wake up. 0x10 bytes.
		 */
		struct PathManagerMessage;

		/**
		 * Gives the path server a request. The answer comes through the queue.
		 */
		[[nodiscard]] bool BuildPath(const BSTSmartPointer<BSPathingRequest>& a_request, const BSTSmartPointer<BSActorPathingMessageQueue>& a_queue)
		{
			using func_t = decltype(&PathManagerImpl::BuildPath);
			static REL::Relocation<func_t> func{ REL::RelocationID(1214536, 2300926) };  // VR: checked
			return func(this, a_request, a_queue);
		}

		// members
		std::uint8_t                 unk00[0x50];           // 00 - the server's thread
		PathingTaskData*             taskHead;              // 50
		PathingTaskData**            taskTail;              // 58
		BSEventFlag                  haveWork;              // 60
		BSEventFlag                  workComplete;          // 68
		BSNonReentrantSpinLock       taskQueueLock;         // 70
		bool                         paused;                // 74
		bool                         stopping;              // 75
		BSSpinLock                   taskletsCompleteLock;  // 78
		BSTArray<PathManagerMessage> taskletsComplete;      // 80
		std::uint32_t                state;                 // 98
		std::uint32_t                pauseRetryCount;       // 9C
		BSSpinLock                   taskCountLock;         // A0
		std::uint32_t                currentTaskCount;      // A8
		bool                         cancelPaths;           // AC
		BSSpinLock                   updateLock;            // B0
		std::uint32_t                requestPauseCount;     // B8
	};

	/**
	 * One path on its way through the path server: the request, the search, the answer.
	 */
	class PathingTaskData
	{
	public:
		/**
		 * Computes the path when a slot is free: starts the search, or tells the waiting actor that it was cancelled.
		 */
		void Process()
		{
			using func_t = decltype(&PathingTaskData::Process);
			static REL::Relocation<func_t> func{ REL::RelocationID(877770, 2300915) };  // VR: checked
			return func(this);
		}

		// members
		std::uint32_t                               refCount;             // 00
		BSTSmartPointer<BSPathingRequest>           request;              // 08
		BSTSmartPointer<BSPathingSolution>          solution;             // 10
		IPathBuilder*                               pathBuilder;          // 18
		PathingTaskData*                            next;                 // 20 - in the server's queue
		BSSpinLock                                  rayCastLock;          // 28
		BSTArray<void*>                             rayCastRequests;      // 30
		BSTArray<void*>                             rayCastPaths;         // 48
		BSTSmartPointer<BSActorPathingMessageQueue> messageQueue;         // 60 - where the answer goes
		bool                                        waitingForRayCasts;   // 68
		bool                                        waitingForHavokPath;  // 69
		bool                                        running;              // 6A
		bool                                        yielding;             // 6B
	};
	static_assert(sizeof(PathingTaskData) == 0x70);
}
