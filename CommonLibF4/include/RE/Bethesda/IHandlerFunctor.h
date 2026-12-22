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

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ActionActivateDoneHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActionActivateDoneHandler };
		static constexpr auto VTABLE{ VTABLE::ActionActivateDoneHandler };
	};
	static_assert(sizeof(ActionActivateDoneHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AlertStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AlertStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::AlertStateChangeHandler };
	};
	static_assert(sizeof(AlertStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AllowRotationHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AllowRotationHandler };
		static constexpr auto VTABLE{ VTABLE::AllowRotationHandler };
	};
	static_assert(sizeof(AllowRotationHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimatedCameraDeltaStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimatedCameraDeltaStartHandler };
		static constexpr auto VTABLE{ VTABLE::AnimatedCameraDeltaStartHandler };
	};
	static_assert(sizeof(AnimatedCameraDeltaStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimatedCameraEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimatedCameraEndHandler };
		static constexpr auto VTABLE{ VTABLE::AnimatedCameraEndHandler };
	};
	static_assert(sizeof(AnimatedCameraEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimatedCameraStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimatedCameraStartHandler };
		static constexpr auto VTABLE{ VTABLE::AnimatedCameraStartHandler };
	};
	static_assert(sizeof(AnimatedCameraStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimationDrivenHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationDrivenHandler };
		static constexpr auto VTABLE{ VTABLE::AnimationDrivenHandler };
	};
	static_assert(sizeof(AnimationDrivenHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimationObjectDrawHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationObjectDrawHandler };
		static constexpr auto VTABLE{ VTABLE::AnimationObjectDrawHandler };
	};
	static_assert(sizeof(AnimationObjectDrawHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnimationObjectLoadHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationObjectLoadHandler };
		static constexpr auto VTABLE{ VTABLE::AnimationObjectLoadHandler };
	};
	static_assert(sizeof(AnimationObjectLoadHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AnticipateAttackHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnticipateAttackHandler };
		static constexpr auto VTABLE{ VTABLE::AnticipateAttackHandler };
	};
	static_assert(sizeof(AnticipateAttackHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ArrowAttachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrowAttachHandler };
		static constexpr auto VTABLE{ VTABLE::ArrowAttachHandler };
	};
	static_assert(sizeof(ArrowAttachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ArrowDetachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrowDetachHandler };
		static constexpr auto VTABLE{ VTABLE::ArrowDetachHandler };
	};
	static_assert(sizeof(ArrowDetachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AttachReferenceHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttachReferenceHandler };
		static constexpr auto VTABLE{ VTABLE::AttachReferenceHandler };
	};
	static_assert(sizeof(AttachReferenceHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AttackStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackStopHandler };
		static constexpr auto VTABLE{ VTABLE::AttackStopHandler };
	};
	static_assert(sizeof(AttackStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AttackWinEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackWinEndHandler };
		static constexpr auto VTABLE{ VTABLE::AttackWinEndHandler };
	};
	static_assert(sizeof(AttackWinEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AttackWinStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackWinStartHandler };
		static constexpr auto VTABLE{ VTABLE::AttackWinStartHandler };
	};
	static_assert(sizeof(AttackWinStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AwakeSoundFadeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AwakeSoundFadeHandler };
		static constexpr auto VTABLE{ VTABLE::AwakeSoundFadeHandler };
	};
	static_assert(sizeof(AwakeSoundFadeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AwakeSoundPauseHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AwakeSoundPauseHandler };
		static constexpr auto VTABLE{ VTABLE::AwakeSoundPauseHandler };
	};
	static_assert(sizeof(AwakeSoundPauseHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AwakeSoundResumeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AwakeSoundResumeHandler };
		static constexpr auto VTABLE{ VTABLE::AwakeSoundResumeHandler };
	};
	static_assert(sizeof(AwakeSoundResumeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) AwakeSoundStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AwakeSoundStopHandler };
		static constexpr auto VTABLE{ VTABLE::AwakeSoundStopHandler };
	};
	static_assert(sizeof(AwakeSoundStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BedFurnitureExitHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BedFurnitureExitHandler };
		static constexpr auto VTABLE{ VTABLE::BedFurnitureExitHandler };
	};
	static_assert(sizeof(BedFurnitureExitHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BowDrawnHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BowDrawnHandler };
		static constexpr auto VTABLE{ VTABLE::BowDrawnHandler };
	};
	static_assert(sizeof(BowDrawnHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BowReleaseHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BowReleaseHandler };
		static constexpr auto VTABLE{ VTABLE::BowReleaseHandler };
	};
	static_assert(sizeof(BowReleaseHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BowZoomStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BowZoomStartHandler };
		static constexpr auto VTABLE{ VTABLE::BowZoomStartHandler };
	};
	static_assert(sizeof(BowZoomStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) BowZoomStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BowZoomStopHandler };
		static constexpr auto VTABLE{ VTABLE::BowZoomStopHandler };
	};
	static_assert(sizeof(BowZoomStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) CameraOverrideStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CameraOverrideStartHandler };
		static constexpr auto VTABLE{ VTABLE::CameraOverrideStartHandler };
	};
	static_assert(sizeof(CameraOverrideStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) CameraOverrideStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CameraOverrideStopHandler };
		static constexpr auto VTABLE{ VTABLE::CameraOverrideStopHandler };
	};
	static_assert(sizeof(CameraOverrideStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) CameraShakeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CameraShakeHandler };
		static constexpr auto VTABLE{ VTABLE::CameraShakeHandler };
	};
	static_assert(sizeof(CameraShakeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ChairFurnitureExitHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ChairFurnitureExitHandler };
		static constexpr auto VTABLE{ VTABLE::ChairFurnitureExitHandler };
	};
	static_assert(sizeof(ChairFurnitureExitHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) CullFurnitureBoneHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CullFurnitureBoneHandler };
		static constexpr auto VTABLE{ VTABLE::CullFurnitureBoneHandler };
	};
	static_assert(sizeof(CullFurnitureBoneHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) CullWeaponsHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CullWeaponsHandler };
		static constexpr auto VTABLE{ VTABLE::CullWeaponsHandler };
	};
	static_assert(sizeof(CullWeaponsHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DeathEmoteHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DeathEmoteHandler };
		static constexpr auto VTABLE{ VTABLE::DeathEmoteHandler };
	};
	static_assert(sizeof(DeathEmoteHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DeathStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DeathStopHandler };
		static constexpr auto VTABLE{ VTABLE::DeathStopHandler };
	};
	static_assert(sizeof(DeathStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DesyncInteractionHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DesyncInteractionHandler };
		static constexpr auto VTABLE{ VTABLE::DesyncInteractionHandler };
	};
	static_assert(sizeof(DesyncInteractionHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DisableCharacterBumperHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisableCharacterBumperHandler };
		static constexpr auto VTABLE{ VTABLE::DisableCharacterBumperHandler };
	};
	static_assert(sizeof(DisableCharacterBumperHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DisableCharacterPitchHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisableCharacterPitchHandler };
		static constexpr auto VTABLE{ VTABLE::DisableCharacterPitchHandler };
	};
	static_assert(sizeof(DisableCharacterPitchHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DisableCollisionHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DisableCollisionHandler };
		static constexpr auto VTABLE{ VTABLE::DisableCollisionHandler };
	};
	static_assert(sizeof(DisableCollisionHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) DoNotInterruptAnimationHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DoNotInterruptAnimationHandler };
		static constexpr auto VTABLE{ VTABLE::DoNotInterruptAnimationHandler };
	};
	static_assert(sizeof(DoNotInterruptAnimationHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) EjectShellCasingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EjectShellCasingHandler };
		static constexpr auto VTABLE{ VTABLE::EjectShellCasingHandler };
	};
	static_assert(sizeof(EjectShellCasingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) EnableCharacterBumperHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EnableCharacterBumperHandler };
		static constexpr auto VTABLE{ VTABLE::EnableCharacterBumperHandler };
	};
	static_assert(sizeof(EnableCharacterBumperHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) EnableCharacterPitchHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EnableCharacterPitchHandler };
		static constexpr auto VTABLE{ VTABLE::EnableCharacterPitchHandler };
	};
	static_assert(sizeof(EnableCharacterPitchHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) EnableCollisionHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EnableCollisionHandler };
		static constexpr auto VTABLE{ VTABLE::EnableCollisionHandler };
	};
	static_assert(sizeof(EnableCollisionHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) EndSummonAnimationHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EndSummonAnimationHandler };
		static constexpr auto VTABLE{ VTABLE::EndSummonAnimationHandler };
	};
	static_assert(sizeof(EndSummonAnimationHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FaceEmotionalIdleHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FaceEmotionalIdleHandler };
		static constexpr auto VTABLE{ VTABLE::FaceEmotionalIdleHandler };
	};
	static_assert(sizeof(FaceEmotionalIdleHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightActionEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightActionEndHandler };
		static constexpr auto VTABLE{ VTABLE::FlightActionEndHandler };
	};
	static_assert(sizeof(FlightActionEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightActionEntryEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightActionEntryEndHandler };
		static constexpr auto VTABLE{ VTABLE::FlightActionEntryEndHandler };
	};
	static_assert(sizeof(FlightActionEntryEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightActionGrabHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightActionGrabHandler };
		static constexpr auto VTABLE{ VTABLE::FlightActionGrabHandler };
	};
	static_assert(sizeof(FlightActionGrabHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightActionHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightActionHandler };
		static constexpr auto VTABLE{ VTABLE::FlightActionHandler };
	};
	static_assert(sizeof(FlightActionHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightActionReleaseHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightActionReleaseHandler };
		static constexpr auto VTABLE{ VTABLE::FlightActionReleaseHandler };
	};
	static_assert(sizeof(FlightActionReleaseHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightCrashLandStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightCrashLandStartHandler };
		static constexpr auto VTABLE{ VTABLE::FlightCrashLandStartHandler };
	};
	static_assert(sizeof(FlightCrashLandStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightCruisingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightCruisingHandler };
		static constexpr auto VTABLE{ VTABLE::FlightCruisingHandler };
	};
	static_assert(sizeof(FlightCruisingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightHoveringHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightHoveringHandler };
		static constexpr auto VTABLE{ VTABLE::FlightHoveringHandler };
	};
	static_assert(sizeof(FlightHoveringHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightLandEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightLandEndHandler };
		static constexpr auto VTABLE{ VTABLE::FlightLandEndHandler };
	};
	static_assert(sizeof(FlightLandEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightLandHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightLandHandler };
		static constexpr auto VTABLE{ VTABLE::FlightLandHandler };
	};
	static_assert(sizeof(FlightLandHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightLandingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightLandingHandler };
		static constexpr auto VTABLE{ VTABLE::FlightLandingHandler };
	};
	static_assert(sizeof(FlightLandingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightPerchingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightPerchingHandler };
		static constexpr auto VTABLE{ VTABLE::FlightPerchingHandler };
	};
	static_assert(sizeof(FlightPerchingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) FlightTakeOffHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlightTakeOffHandler };
		static constexpr auto VTABLE{ VTABLE::FlightTakeOffHandler };
	};
	static_assert(sizeof(FlightTakeOffHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) GetUpEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetUpEndHandler };
		static constexpr auto VTABLE{ VTABLE::GetUpEndHandler };
	};
	static_assert(sizeof(GetUpEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) GetUpStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetUpStartHandler };
		static constexpr auto VTABLE{ VTABLE::GetUpStartHandler };
	};
	static_assert(sizeof(GetUpStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) GunDownStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GunDownStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::GunDownStateChangeHandler };
	};
	static_assert(sizeof(GunDownStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) HeadTrackingOffHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HeadTrackingOffHandler };
		static constexpr auto VTABLE{ VTABLE::HeadTrackingOffHandler };
	};
	static_assert(sizeof(HeadTrackingOffHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) HeadTrackingOnHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HeadTrackingOnHandler };
		static constexpr auto VTABLE{ VTABLE::HeadTrackingOnHandler };
	};
	static_assert(sizeof(HeadTrackingOnHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) HeadTrackingRotationOffHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HeadTrackingRotationOffHandler };
		static constexpr auto VTABLE{ VTABLE::HeadTrackingRotationOffHandler };
	};
	static_assert(sizeof(HeadTrackingRotationOffHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) HeadTrackingRotationOnHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HeadTrackingRotationOnHandler };
		static constexpr auto VTABLE{ VTABLE::HeadTrackingRotationOnHandler };
	};
	static_assert(sizeof(HeadTrackingRotationOnHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) HolotapeLoadedHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HolotapeLoadedHandler };
		static constexpr auto VTABLE{ VTABLE::HolotapeLoadedHandler };
	};
	static_assert(sizeof(HolotapeLoadedHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) IdleDialogueEnterHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IdleDialogueEnterHandler };
		static constexpr auto VTABLE{ VTABLE::IdleDialogueEnterHandler };
	};
	static_assert(sizeof(IdleDialogueEnterHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) IdleDialogueExitHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IdleDialogueExitHandler };
		static constexpr auto VTABLE{ VTABLE::IdleDialogueExitHandler };
	};
	static_assert(sizeof(IdleDialogueExitHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) IdleFlavorHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IdleFlavorHandler };
		static constexpr auto VTABLE{ VTABLE::IdleFlavorHandler };
	};
	static_assert(sizeof(IdleFlavorHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) InterruptCastHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::InterruptCastHandler };
		static constexpr auto VTABLE{ VTABLE::InterruptCastHandler };
	};
	static_assert(sizeof(InterruptCastHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) JumpAnimEventHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::JumpAnimEventHandler };
		static constexpr auto VTABLE{ VTABLE::JumpAnimEventHandler };
	};
	static_assert(sizeof(JumpAnimEventHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) KillActorHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::KillActorHandler };
		static constexpr auto VTABLE{ VTABLE::KillActorHandler };
	};
	static_assert(sizeof(KillActorHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) KillMoveEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::KillMoveEndHandler };
		static constexpr auto VTABLE{ VTABLE::KillMoveEndHandler };
	};
	static_assert(sizeof(KillMoveEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) KillMoveStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::KillMoveStartHandler };
		static constexpr auto VTABLE{ VTABLE::KillMoveStartHandler };
	};
	static_assert(sizeof(KillMoveStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) KnockdownHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::KnockdownHandler };
		static constexpr auto VTABLE{ VTABLE::KnockdownHandler };
	};
	static_assert(sizeof(KnockdownHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) KnockdownTargetHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::KnockdownTargetHandler };
		static constexpr auto VTABLE{ VTABLE::KnockdownTargetHandler };
	};
	static_assert(sizeof(KnockdownTargetHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) LeftHandSpellCastHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LeftHandSpellCastHandler };
		static constexpr auto VTABLE{ VTABLE::LeftHandSpellCastHandler };
	};
	static_assert(sizeof(LeftHandSpellCastHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) LeftHandSpellFireHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LeftHandSpellFireHandler };
		static constexpr auto VTABLE{ VTABLE::LeftHandSpellFireHandler };
	};
	static_assert(sizeof(LeftHandSpellFireHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) LoopingActivateHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoopingActivateHandler };
		static constexpr auto VTABLE{ VTABLE::LoopingActivateHandler };
	};
	static_assert(sizeof(LoopingActivateHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) MotionDrivenHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MotionDrivenHandler };
		static constexpr auto VTABLE{ VTABLE::MotionDrivenHandler };
	};
	static_assert(sizeof(MotionDrivenHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) MountDismountEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MountDismountEndHandler };
		static constexpr auto VTABLE{ VTABLE::MountDismountEndHandler };
	};
	static_assert(sizeof(MountDismountEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) NPCAttachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NPCAttachHandler };
		static constexpr auto VTABLE{ VTABLE::NPCAttachHandler };
	};
	static_assert(sizeof(NPCAttachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) NPCDetachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NPCDetachHandler };
		static constexpr auto VTABLE{ VTABLE::NPCDetachHandler };
	};
	static_assert(sizeof(NPCDetachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PairedAttackDialogueHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PairedAttackDialogueHandler };
		static constexpr auto VTABLE{ VTABLE::PairedAttackDialogueHandler };
	};
	static_assert(sizeof(PairedAttackDialogueHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PairedStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PairedStopHandler };
		static constexpr auto VTABLE{ VTABLE::PairedStopHandler };
	};
	static_assert(sizeof(PairedStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PerformActivationHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PerformActivationHandler };
		static constexpr auto VTABLE{ VTABLE::PerformActivationHandler };
	};
	static_assert(sizeof(PerformActivationHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PickNewIdleHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PickNewIdleHandler };
		static constexpr auto VTABLE{ VTABLE::PickNewIdleHandler };
	};
	static_assert(sizeof(PickNewIdleHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PipboyBootSequenceHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyBootSequenceHandler };
		static constexpr auto VTABLE{ VTABLE::PipboyBootSequenceHandler };
	};
	static_assert(sizeof(PipboyBootSequenceHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PitchOverrideEndHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PitchOverrideEndHandler };
		static constexpr auto VTABLE{ VTABLE::PitchOverrideEndHandler };
	};
	static_assert(sizeof(PitchOverrideEndHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PitchOverrideStartHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PitchOverrideStartHandler };
		static constexpr auto VTABLE{ VTABLE::PitchOverrideStartHandler };
	};
	static_assert(sizeof(PitchOverrideStartHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PlayerFurnitureExitHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerFurnitureExitHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerFurnitureExitHandler };
	};
	static_assert(sizeof(PlayerFurnitureExitHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PlayerSightedStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerSightedStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerSightedStateChangeHandler };
	};
	static_assert(sizeof(PlayerSightedStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PlayerSneakStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerSneakStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerSneakStateChangeHandler };
	};
	static_assert(sizeof(PlayerSneakStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) PlayerTerminalEnterHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerTerminalEnterHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerTerminalEnterHandler };
	};
	static_assert(sizeof(PlayerTerminalEnterHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RagdollAndGetUpHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RagdollAndGetUpHandler };
		static constexpr auto VTABLE{ VTABLE::RagdollAndGetUpHandler };
	};
	static_assert(sizeof(RagdollAndGetUpHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ReadyStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReadyStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::ReadyStateChangeHandler };
	};
	static_assert(sizeof(ReadyStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RecoilStopHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RecoilStopHandler };
		static constexpr auto VTABLE{ VTABLE::RecoilStopHandler };
	};
	static_assert(sizeof(RecoilStopHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ReevaluateGraphStateHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReevaluateGraphStateHandler };
		static constexpr auto VTABLE{ VTABLE::ReevaluateGraphStateHandler };
	};
	static_assert(sizeof(ReevaluateGraphStateHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RelaxedStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RelaxedStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::RelaxedStateChangeHandler };
	};
	static_assert(sizeof(RelaxedStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RemoveRagdollHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveRagdollHandler };
		static constexpr auto VTABLE{ VTABLE::RemoveRagdollHandler };
	};
	static_assert(sizeof(RemoveRagdollHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RightHandSpellCastHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RightHandSpellCastHandler };
		static constexpr auto VTABLE{ VTABLE::RightHandSpellCastHandler };
	};
	static_assert(sizeof(RightHandSpellCastHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) RightHandSpellFireHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RightHandSpellFireHandler };
		static constexpr auto VTABLE{ VTABLE::RightHandSpellFireHandler };
	};
	static_assert(sizeof(RightHandSpellFireHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) SandManKillHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SandManKillHandler };
		static constexpr auto VTABLE{ VTABLE::SandManKillHandler };
	};
	static_assert(sizeof(SandManKillHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) SightedStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SightedStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::SightedStateChangeHandler };
	};
	static_assert(sizeof(SightedStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) SneakStateChangeHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SneakStateChangeHandler };
		static constexpr auto VTABLE{ VTABLE::SneakStateChangeHandler };
	};
	static_assert(sizeof(SneakStateChangeHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) StartFloatingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StartFloatingHandler };
		static constexpr auto VTABLE{ VTABLE::StartFloatingHandler };
	};
	static_assert(sizeof(StartFloatingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) StartPCapVoiceHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StartPCapVoiceHandler };
		static constexpr auto VTABLE{ VTABLE::StartPCapVoiceHandler };
	};
	static_assert(sizeof(StartPCapVoiceHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) StopFloatingHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StopFloatingHandler };
		static constexpr auto VTABLE{ VTABLE::StopFloatingHandler };
	};
	static_assert(sizeof(StopFloatingHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) StopMountCameraHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StopMountCameraHandler };
		static constexpr auto VTABLE{ VTABLE::StopMountCameraHandler };
	};
	static_assert(sizeof(StopMountCameraHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) SyncDeferDeathHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SyncDeferDeathHandler };
		static constexpr auto VTABLE{ VTABLE::SyncDeferDeathHandler };
	};
	static_assert(sizeof(SyncDeferDeathHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) SyncEarlyExitHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SyncEarlyExitHandler };
		static constexpr auto VTABLE{ VTABLE::SyncEarlyExitHandler };
	};
	static_assert(sizeof(SyncEarlyExitHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UncullBoneHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UncullBoneHandler };
		static constexpr auto VTABLE{ VTABLE::UncullBoneHandler };
	};
	static_assert(sizeof(UncullBoneHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UncullFurnitureBoneHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UncullFurnitureBoneHandler };
		static constexpr auto VTABLE{ VTABLE::UncullFurnitureBoneHandler };
	};
	static_assert(sizeof(UncullFurnitureBoneHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UncullWeaponsHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UncullWeaponsHandler };
		static constexpr auto VTABLE{ VTABLE::UncullWeaponsHandler };
	};
	static_assert(sizeof(UncullWeaponsHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UpdateSightedHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UpdateSightedHandler };
		static constexpr auto VTABLE{ VTABLE::UpdateSightedHandler };
	};
	static_assert(sizeof(UpdateSightedHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UseStealthBoyHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UseStealthBoyHandler };
		static constexpr auto VTABLE{ VTABLE::UseStealthBoyHandler };
	};
	static_assert(sizeof(UseStealthBoyHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) UseStimpakHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UseStimpakHandler };
		static constexpr auto VTABLE{ VTABLE::UseStimpakHandler };
	};
	static_assert(sizeof(UseStimpakHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) VoiceSpellCastHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VoiceSpellCastHandler };
		static constexpr auto VTABLE{ VTABLE::VoiceSpellCastHandler };
	};
	static_assert(sizeof(VoiceSpellCastHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) VoiceSpellFireHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VoiceSpellFireHandler };
		static constexpr auto VTABLE{ VTABLE::VoiceSpellFireHandler };
	};
	static_assert(sizeof(VoiceSpellFireHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponAttachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponAttachHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponAttachHandler };
	};
	static_assert(sizeof(WeaponAttachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponBeginDrawHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponBeginDrawHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponBeginDrawHandler };
	};
	static_assert(sizeof(WeaponBeginDrawHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponBeginSheatheHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponBeginSheatheHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponBeginSheatheHandler };
	};
	static_assert(sizeof(WeaponBeginSheatheHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponDetachHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponDetachHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponDetachHandler };
	};
	static_assert(sizeof(WeaponDetachHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponDrawHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponDrawHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponDrawHandler };
	};
	static_assert(sizeof(WeaponDrawHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) WeaponSheatheHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponSheatheHandler };
		static constexpr auto VTABLE{ VTABLE::WeaponSheatheHandler };
	};
	static_assert(sizeof(WeaponSheatheHandler) == 0x10);

	/**
	 * A IHandlerFunctor of the engine's. It adds no fields to IHandlerFunctor<Actor, BSFixedString>.
	 */
	class __declspec(novtable) ZeroPitchHandler :
		public IHandlerFunctor<Actor, BSFixedString>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ZeroPitchHandler };
		static constexpr auto VTABLE{ VTABLE::ZeroPitchHandler };
	};
	static_assert(sizeof(ZeroPitchHandler) == 0x10);
}
