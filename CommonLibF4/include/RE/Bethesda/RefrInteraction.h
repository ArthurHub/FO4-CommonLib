#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class BGSKeyword;

	class Actor;
	class TESActionData;

	/**
	 * A reference-counted object ProcessLists keeps in its position-sync queue (syncPositionQueue).
	 */
	class __declspec(novtable) SyncQueueObj :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::SyncQueueObj };
		static constexpr auto VTABLE{ VTABLE::SyncQueueObj };

		virtual ~SyncQueueObj();  // 00

		// add
		virtual std::uint32_t QueuedSync() = 0;  // 01
	};
	static_assert(sizeof(SyncQueueObj) == 0x10);

	/**
	 * An interaction between an actor and a reference: riding a mount (MountInteraction) or a vehicle seat
	 * (PassengerInteraction). Its constructor takes the actor's ActorHandle and the reference's ObjectRefHandle.
	 */
	class __declspec(novtable) RefrInteraction :
		public SyncQueueObj  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RefrInteraction };
		static constexpr auto VTABLE{ VTABLE::RefrInteraction };

		~RefrInteraction() override;  // 00

		// override (SyncQueueObj)
		std::uint32_t QueuedSync() override = 0;  // 01

		// add
		virtual ActorHandle   GetTargetActorHandle();                                                  // 02 - an invalid handle here
		virtual std::uint32_t Unk_03() const = 0;                                                      // 03 - 0 for a mount, 1 for a passenger
		virtual bool          Unk_04() = 0;                                                            // 04
		virtual void          InitHavok();                                                             // 05
		virtual std::int32_t  Unk_06();                                                                // 06 - -1 here
		virtual void          AssignInteractionImpl(BSTSmartPointer<RefrInteraction>& a_interaction);  // 07
		virtual bool          CanBeginInteractionImpl(Actor* a_actor);                                 // 08
		virtual bool          Unk_09();                                                                // 09 - sets synced, returns false
		virtual bool          DesyncImpl(bool a_arg1, bool a_arg2);                                    // 0A - clears synced, returns true
		virtual void          Unk_0B();                                                                // 0B
		virtual bool          Unk_0C();                                                                // 0C
		virtual void          FinishLoadGameImpl();                                                    // 0D
		virtual bool          Unk_0E();                                                                // 0E - calls slot 09
		virtual void          EndInteractionFinalizeImpl();                                            // 0F
		virtual std::uint32_t Unk_10() const = 0;                                                      // 10 - 2 for both engine classes
		virtual bool          BeginInteractionImpl(TESActionData& a_action, bool a_arg2) = 0;          // 11
		virtual bool          EndInteractionImpl(TESActionData& a_action, bool a_arg2);                // 12 - calls DesyncImpl(true, true)

		// members
		ActorHandle     actor;   // 10
		ObjectRefHandle target;  // 14
		bool            synced;  // 18
	};
	static_assert(sizeof(RefrInteraction) == 0x20);
	static_assert(offsetof(RefrInteraction, synced) == 0x18);

	/**
	 * The RefrInteraction of an actor riding a mount. Its fields are not mapped.
	 */
	class __declspec(novtable) MountInteraction :
		public RefrInteraction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MountInteraction };
		static constexpr auto VTABLE{ VTABLE::MountInteraction };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(MountInteraction) == 0x38);

	/**
	 * The RefrInteraction of an actor in a vehicle's seat.
	 */
	class __declspec(novtable) PassengerInteraction :
		public RefrInteraction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PassengerInteraction };
		static constexpr auto VTABLE{ VTABLE::PassengerInteraction };

		// members
		const BGSKeyword* seatKeyword;  // 20 - which of the mount's seats it is
	};
	static_assert(sizeof(PassengerInteraction) == 0x28);
}
