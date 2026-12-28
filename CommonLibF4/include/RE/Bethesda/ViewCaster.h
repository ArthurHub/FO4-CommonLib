#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class bhkWorld;

	class NiAVObject;
	class hknpShape;

	/**
	 * What a caster publishes with its update event (ViewCasterUpdateEvent, and the wands' own events on VR): only the
	 * first member is mapped. The name is taken from ViewCasterBase::GetViewCasterDataRef.
	 */
	struct ViewCasterData
	{
	public:
		// members
		ObjectRefHandle activatePickRef;     // 00 - what QActivatePickRef returns
		ObjectRefHandle magnetismRef;        // 04 - a null handle by default
		ObjectRefHandle telekinesisPickRef;  // 08 - a null handle by default
		ObjectRefHandle dialoguePickRef;     // 0C - a null handle by default
		NiAVObject*     pickObject;          // 10
		NiAVObject*     shapeCastObject;     // 18
		std::uint32_t   collisionGroup;      // 20
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk24;  // 24
		bool          unk28;  // 28
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ViewCasterData) == 0x30);
#else
	static_assert(sizeof(ViewCasterData) == 0x28);
#endif

	/**
	 * The activation ray's caster: which reference the player's look (flat) or a wand (VR) points at. Flat has no vtable;
	 * Fallout 4 VR adds one, so every member there sits 0x10 later. Read under `lock`.
	 */
	class ViewCasterBase
	{
	public:
		/**
		 * What GetGrabObjectData copies out of a caster.
		 */
		struct GrabObjectData
		{
		public:
			// members
			NiPoint3        unk00;            // 00 - the caster's point (unk50, VR unk60), zero while it has none
			ObjectRefHandle activatePickRef;  // 0C
			void*           unk10;            // 10
			void*           unk18;            // 18
		};
		static_assert(sizeof(GrabObjectData) == 0x20);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// add
		virtual void                  Unk_00();                                                                    // 00 - clears the event value and unk6C
		virtual void                  SetViewCasterData(const ViewCasterData& a_data, const NiPoint3& a_contact);  // 01 - keeps what the caster points at and where the ray met it, under the write lock, and sends the update event when it has changed
		virtual const ViewCasterData& GetViewCasterDataRef();                                                      // 02 - the event value, or a static default
#endif

		/**
		 * The reference the caster's ray is on, or an empty handle. Calls GetViewCasterDataRef under a read lock.
		 */
		[[nodiscard]] ObjectRefHandle QActivatePickRef()
		{
			using func_t = ObjectRefHandle* (*)(ViewCasterBase*, ObjectRefHandle*);
			static REL::Relocation<func_t> func{ REL::RelocationID(345895, 2219544) };  // VR: tested
			ObjectRefHandle                handle;
			func(this, &handle);
			return handle;
		}

		/**
		 * Copies the caster's point and its pick into a_data, under a read lock.
		 */
		void GetGrabObjectData(GrabObjectData& a_data)
		{
			using func_t = void (*)(ViewCasterBase*, GrabObjectData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1462159, 2219549) };  // VR: tested
			func(this, &a_data);
		}

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		// The event value, or a static default while the caster has none. A virtual function on VR.
		[[nodiscard]] const ViewCasterData& GetViewCasterDataRef()
		{
			if (REL::Module::IsVR()) {
				// slot 2 of VR's vtable; the cross build lays the class out as flat's, which has none
				using vfunc_t = const ViewCasterData& (*)(ViewCasterBase*);
				return (*reinterpret_cast<vfunc_t* const*>(this))[2](this);
			}
			using func_t = decltype(&ViewCasterBase::GetViewCasterDataRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1448339, 2219551) };  // VR: broken (a virtual on VR, slot 2: the vtable call above stands in)
			return func(this);
		}
#endif

		/**
		 * Copies what the caster points at into a_data, under a read lock.
		 */
		void GetViewCasterData(ViewCasterData& a_data)
		{
			using func_t = decltype(&ViewCasterBase::GetViewCasterData);
			static REL::Relocation<func_t> func{ REL::VariantID(1116441, 2219548, 0x9D0EA0) };  // VR: checked
			return func(this, a_data);
		}

#if !defined(ENABLE_FALLOUT_VR)
		/**
		 * Keeps what the caster points at and where the ray met it, under the write lock, and sends the update event when it has changed. UpdatePickRef's
		 * last step; 1.10.163 has it inlined there. A virtual function on VR.
		 */
		void SetViewCasterData(const ViewCasterData& a_data, const NiPoint3& a_contact)
		{
			using func_t = decltype(&ViewCasterBase::SetViewCasterData);
			static REL::Relocation<func_t> func{ REL::VariantID(664226, 2219550, 0) };  // VR: broken (a virtual on VR, slot 1)
			return func(this, a_data, a_contact);
		}
#endif

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte       updateEventSource[0x58];  // 08 - BSTValueEventSource<ViewCasterUpdateEvent>; its value is 0x40 here
		NiPoint3        pickContactPoint;         // 60
		bool            hasPickContactPoint;      // 6C
		BSReadWriteLock lock;                     // 70
#else
		std::byte       updateEventSource[0x50];  // 00 - BSTValueEventSource<ViewCasterUpdateEvent>; its value is 0x38
		NiPoint3        pickContactPoint;         // 50
		bool            hasPickContactPoint;      // 5C
		BSReadWriteLock lock;                     // 60
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(ViewCasterBase, lock) == 0x70);
	static_assert(sizeof(ViewCasterBase) == 0x78);
#else
	static_assert(offsetof(ViewCasterBase, lock) == 0x60);
	static_assert(sizeof(ViewCasterBase) == 0x68);
#endif

	/**
	 * The look caster, a singleton on every runtime. On VR the wands have casters of their own (ViewCasterPrimaryWand,
	 * ViewCasterSecondaryWand), which the wand prompts and activation read.
	 */
	class ViewCaster :
		public ViewCasterBase,              // 00
		public BSTSingletonSDM<ViewCaster>  // 68, VR 78
	{
	public:
		[[nodiscard]] static ViewCaster* GetSingleton()
		{
			static REL::Relocation<ViewCaster**> singleton{ REL::RelocationID(1261078, 2690449, 1261078, 4797738) };  // VR: checked
			return *singleton;
		}

		/**
		 * Casts the ray and keeps what it meets. PlayerCharacter::UpdatePickRef does it once a frame. FO4VR's is UpdatePickRefVR.
		 */
		void UpdatePickRef(bhkWorld* a_world, const NiPoint3& a_origin, const NiPoint3& a_direction, std::uint32_t a_collisionGroup)
		{
			using func_t = decltype(&ViewCaster::UpdatePickRef);
			static REL::Relocation<func_t> func{ REL::VariantID(795749, 2219554, 0) };  // VR: broken (one argument more there)
			return func(this, a_world, a_origin, a_direction, a_collisionGroup);
		}

		/**
		 * FO4VR's UpdatePickRef. With a_extended the ray is 30 times as long, unless the player is commanding an actor: the game
		 * casts again so when the first ray met nothing. What the long ray meets is in magnetismRef or the objects of
		 * ViewCasterData: further away than fActivatePickLength:Interface nothing is picked for activation.
		 */
		void UpdatePickRefVR(bhkWorld* a_world, const NiPoint3& a_origin, const NiPoint3& a_direction, std::uint32_t a_collisionGroup, bool a_extended)
		{
			using func_t = decltype(&ViewCaster::UpdatePickRefVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x9D13C0) };  // VR: checked
			return func(this, a_world, a_origin, a_direction, a_collisionGroup, a_extended);
		}

		/**
		 * Whether a reference may be what the player's look activates: it has a name, and what else its kind asks for (an actor that isn't in
		 * furniture that forbids it, a power armor that stands, the player on the right side of a marker).
		 */
		[[nodiscard]] bool IsActivatable(const TESObjectREFR* a_ref) const
		{
			using func_t = decltype(&ViewCaster::IsActivatable);
			static REL::Relocation<func_t> func{ REL::VariantID(1263461, 2219555, 0x9D2E30) };  // VR: checked
			return func(this, a_ref);
		}

		// members
		hkRefPtr<hknpShape> sphereShape;  // 70, VR 80 - an hknpSphereShape the constructor makes
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(ViewCaster, sphereShape) == 0x80);
	static_assert(sizeof(ViewCaster) == 0x88);
#else
	static_assert(offsetof(ViewCaster, sphereShape) == 0x70);
	static_assert(sizeof(ViewCaster) == 0x78);
#endif

#ifdef ENABLE_FALLOUT_VR
	/**
	 * VR only: a wand's caster. Its own update event source (PrimaryWandViewCasterUpdateEvent or
	 * SecondaryWandViewCasterUpdateEvent) holds the value GetViewCasterDataRef returns; the base's stays unused. The
	 * cross build lays ViewCasterBase out as flat's: there the wand casters have only GetSingleton and the base's
	 * functions (QActivatePickRef, GetGrabObjectData), which work on VR's object.
	 */
	class ViewCasterWandBase :
		public ViewCasterBase  // 00
	{
	public:
#	ifndef FALLOUT_CROSS_VR
		// add
		virtual std::uint32_t Unk_03() = 0;  // 03 - the player's id for the wand: PlayerCharacter VR 8CC (primary), 8D0 (secondary)

		// members
		hkRefPtr<hknpShape> sphereShape;  // 78 - an hknpSphereShape the constructor makes
		std::uint64_t       unk80;        // 80
#	endif
	};
#	ifndef FALLOUT_CROSS_VR
	static_assert(sizeof(ViewCasterWandBase) == 0x88);
#	endif

	/**
	 * VR only: the primary wand's caster, a static object the player's constructor builds. It replaces VRViewCaster:
	 * GetSingleton() for GetPrimary(), QActivatePickRef() for GetActivatePickRef().
	 */
	class ViewCasterPrimaryWand :
		public ViewCasterWandBase  // 00
	{
	public:
		// Null before the player exists, or off VR.
		[[nodiscard]] static ViewCasterPrimaryWand* GetSingleton()
		{
			static REL::Relocation<ViewCasterPrimaryWand**> singleton{ REL::VariantOffset(0, 0, 0x5AC72B0) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}

#	ifndef FALLOUT_CROSS_VR
		// members
		std::byte updateEventSource[0x58];  // 88 - BSTValueEventSource<PrimaryWandViewCasterUpdateEvent>
#	endif
	};
#	ifndef FALLOUT_CROSS_VR
	static_assert(sizeof(ViewCasterPrimaryWand) == 0xE0);
#	endif

	/**
	 * VR only: the secondary wand's caster, a static object the player's constructor builds.
	 */
	class ViewCasterSecondaryWand :
		public ViewCasterWandBase  // 00
	{
	public:
		// Null before the player exists, or off VR.
		[[nodiscard]] static ViewCasterSecondaryWand* GetSingleton()
		{
			static REL::Relocation<ViewCasterSecondaryWand**> singleton{ REL::VariantOffset(0, 0, 0x5AC7F10) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}

#	ifndef FALLOUT_CROSS_VR
		// members
		std::byte updateEventSource[0x58];  // 88 - BSTValueEventSource<SecondaryWandViewCasterUpdateEvent>
#	endif
	};
#	ifndef FALLOUT_CROSS_VR
	static_assert(sizeof(ViewCasterSecondaryWand) == 0xE0);
#	endif

	/**
	 * VR only: the reference the primary wand's activation points at, sent when it changes; no value while it points
	 * at none. HUDRolloverModelPrimary keeps the current value. Null off VR.
	 */
	class PrimaryPlayerActivatePickRefEvent :
		public BSTValueEvent<ObjectRefHandle>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PrimaryPlayerActivatePickRefEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC7FC0) };  // VR: tested
			if (!singleton.address()) {
				return nullptr;
			}
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PrimaryPlayerActivatePickRefEvent) == 0x08);

	/**
	 * VR only: the reference the secondary wand's activation points at, sent when it changes; no value while it points
	 * at none. HUDRolloverModelSecondary keeps the current value. Null off VR.
	 */
	class SecondaryPlayerActivatePickRefEvent :
		public BSTValueEvent<ObjectRefHandle>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SecondaryPlayerActivatePickRefEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC7FD0) };  // VR: tested
			if (!singleton.address()) {
				return nullptr;
			}
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SecondaryPlayerActivatePickRefEvent) == 0x08);
#endif

	/**
	 * What ViewCasterUpdateEvent carries: the caster's ViewCasterData and 0x10 bytes more that aren't mapped.
	 */
	struct ViewCasterUpdateData
	{
	public:
		/**
		 * The constructor: a_data, and what follows from its reference. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] ViewCasterUpdateData* ctor(const ViewCasterData& a_data)
		{
			using func_t = decltype(&ViewCasterUpdateData::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1423597, 0, 0x9D0B00) };  // VR: tested
			return func(this, a_data);
		}

		// members
		ViewCasterData data;                  // 00
		bool           playerShouldActivate;  // 28, VR 30 - close enough for it
		std::uint32_t  actorLifeState;        // 2C, VR 34 - an ACTOR_LIFE_STATE, when there is one
		bool           hasActorLifeState;     // 30, VR 38
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ViewCasterUpdateData) == 0x40);
#else
	static_assert(sizeof(ViewCasterUpdateData) == 0x38);
#endif

	/**
	 * The look caster's update, sent when what it points at changes. The caster's BSTValueEventSource keeps the
	 * current value (ViewCasterBase::updateEventSource).
	 */
	class ViewCasterUpdateEvent :
		public BSTValueEvent<ViewCasterUpdateData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(1536643, 2694310, 0x5AC0420, 4801601) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ViewCasterUpdateEvent) == 0x48);
#else
	static_assert(sizeof(ViewCasterUpdateEvent) == 0x40);
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the primary wand caster's update, sent when what it points at changes. The wand's BSTValueEventSource
	 * keeps the current value (ViewCasterPrimaryWand::updateEventSource). Not in the cross build, whose
	 * ViewCasterUpdateData has flat's size.
	 */
	class PrimaryWandViewCasterUpdateEvent :
		public BSTValueEvent<ViewCasterUpdateData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PrimaryWandViewCasterUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC0430) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PrimaryWandViewCasterUpdateEvent) == 0x48);

	/**
	 * VR only: the secondary wand caster's update, as PrimaryWandViewCasterUpdateEvent is the primary's.
	 */
	class SecondaryWandViewCasterUpdateEvent :
		public BSTValueEvent<ViewCasterUpdateData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SecondaryWandViewCasterUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC0428) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SecondaryWandViewCasterUpdateEvent) == 0x48);
#endif
}
