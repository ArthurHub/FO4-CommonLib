#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class Actor;

	/**
	 * Handles one animation event (a BSAnimationGraphEvent's tag) for a reference; the engine makes one of each kind by
	 * the tag's name from a factory and calls ExecuteHandler with the event's payload.
	 */
	template <class T, class Key>
	class __declspec(novtable) IHandlerFunctor :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		virtual ~IHandlerFunctor();  // 00

		// add
		virtual bool ExecuteHandler(T& a_ref, const Key& a_payload) = 0;  // 01
	};
	static_assert(sizeof(IHandlerFunctor<Actor, BSFixedString>) == 0x10);

	class __declspec(novtable) AddRagdollHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AddRagdollHandler };
		static constexpr auto VTABLE{ VTABLE::AddRagdollHandler };

		~AddRagdollHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(AddRagdollHandler) == 0x10);

	class __declspec(novtable) AttackStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler };

		~AttackStateChangeHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(AttackStateChangeHandler) == 0x10);

	class __declspec(novtable) HitFrameHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HitFrameHandler };
		static constexpr auto VTABLE{ VTABLE::HitFrameHandler };

		~HitFrameHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(HitFrameHandler) == 0x10);

	class __declspec(novtable) PlayerFastEquipSoundHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerFastEquipSoundHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerFastEquipSoundHandler };

		~PlayerFastEquipSoundHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(PlayerFastEquipSoundHandler) == 0x10);

	class __declspec(novtable) RagdollStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RagdollStartHandler };
		static constexpr auto VTABLE{ VTABLE::RagdollStartHandler };

		~RagdollStartHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(RagdollStartHandler) == 0x10);

	class __declspec(novtable) ReloadCompleteHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReloadCompleteHandler };
		static constexpr auto VTABLE{ VTABLE::ReloadCompleteHandler };

		~ReloadCompleteHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(ReloadCompleteHandler) == 0x10);

	class __declspec(novtable) ReloadStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReloadStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::ReloadStateChangeHandler };

		~ReloadStateChangeHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(ReloadStateChangeHandler) == 0x10);

	class __declspec(novtable) StaggeredStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StaggeredStopHandler };
		static constexpr auto VTABLE{ VTABLE::StaggeredStopHandler };

		~StaggeredStopHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(StaggeredStopHandler) == 0x10);

	class __declspec(novtable) WeaponFireHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponFireHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponFireHandler };

		~WeaponFireHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(WeaponFireHandler) == 0x10);

	class __declspec(novtable) WeaponSwingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponSwingHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponSwingHandler };

		~WeaponSwingHandler() override;  // 00

		// override (IHandlerFunctor)
		bool ExecuteHandler(Actor& a_ref, const BSFixedString& a_payload) override;  // 01
	};
	static_assert(sizeof(WeaponSwingHandler) == 0x10);

	/**
	 * A AttackStateChangeHandler of the engine's. It adds no fields to AttackStateChangeHandler.
	 */
	class __declspec(novtable) AttackStateChangeHandler0 :
		public AttackStateChangeHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler0 };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler0 };
	};
	static_assert(sizeof(AttackStateChangeHandler0) == 0x10);

	/**
	 * A AttackStateChangeHandler of the engine's. It adds no fields to AttackStateChangeHandler.
	 */
	class __declspec(novtable) AttackStateChangeHandler1 :
		public AttackStateChangeHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler1 };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler1 };
	};
	static_assert(sizeof(AttackStateChangeHandler1) == 0x10);

	/**
	 * A AttackStateChangeHandler of the engine's. It adds no fields to AttackStateChangeHandler.
	 */
	class __declspec(novtable) AttackStateChangeHandler2 :
		public AttackStateChangeHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler2 };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler2 };
	};
	static_assert(sizeof(AttackStateChangeHandler2) == 0x10);

	/**
	 * A AttackStateChangeHandler of the engine's. It adds no fields to AttackStateChangeHandler.
	 */
	class __declspec(novtable) AttackStateChangeHandler3 :
		public AttackStateChangeHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler3 };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler3 };
	};
	static_assert(sizeof(AttackStateChangeHandler3) == 0x10);

	/**
	 * A AttackStateChangeHandler of the engine's. It adds no fields to AttackStateChangeHandler.
	 */
	class __declspec(novtable) AttackStateChangeHandler4 :
		public AttackStateChangeHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStateChangeHandler4 };
		static constexpr auto VTABLE{ VTABLE::AttackStateChangeHandler4 };
	};
	static_assert(sizeof(AttackStateChangeHandler4) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BedEnterHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BedEnterHandler };
		static constexpr auto VTABLE{ VTABLE::BedEnterHandler };
	};
	static_assert(sizeof(BedEnterHandler) == 0x10);

	/**
	 * A BedEnterHandler of the engine's. It adds no fields to BedEnterHandler.
	 */
	class __declspec(novtable) PlayerBedEnterHandler :
		public BedEnterHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerBedEnterHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerBedEnterHandler };
	};
	static_assert(sizeof(PlayerBedEnterHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ChairEnterHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ChairEnterHandler };
		static constexpr auto VTABLE{ VTABLE::ChairEnterHandler };
	};
	static_assert(sizeof(ChairEnterHandler) == 0x10);

	/**
	 * A ChairEnterHandler of the engine's. It adds no fields to ChairEnterHandler.
	 */
	class __declspec(novtable) PlayerChairEnterHandler :
		public ChairEnterHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerChairEnterHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerChairEnterHandler };
	};
	static_assert(sizeof(PlayerChairEnterHandler) == 0x10);
}
