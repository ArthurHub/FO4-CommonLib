#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class ActorValueInfo;

	namespace ActorUtils
	{
		// Adds the armor rating of inventory items up in rating, as Actor::CalcArmorRating does.
		class __declspec(novtable) ArmorRatingVisitorBase
		{
		public:
			static constexpr auto RTTI{ RTTI::ActorUtils__ArmorRatingVisitorBase };
			static constexpr auto VTABLE{ VTABLE::ActorUtils__ArmorRatingVisitorBase };

			// a_checkEquipped counts worn items only.
			ArmorRatingVisitorBase(const Actor& a_actor, bool a_checkEquipped)
			{
				ctor(a_actor, a_checkEquipped);
			}

			// add
			virtual bool ShouldProcess([[maybe_unused]] TESBoundObject* a_object) { return true; }  // 00
			virtual void PostProcess([[maybe_unused]] TESBoundObject* a_object) { return; }         // 01

			// Adds one item's stack, -1 for the first that counts. An item that is no armor adds nothing.
			BSContainer::ForEachResult operator()(const BGSInventoryItem& a_item, std::uint32_t a_stackID)
			{
				using func_t = BSContainer::ForEachResult (*)(ArmorRatingVisitorBase*, const BGSInventoryItem&, std::uint32_t);
				static REL::Relocation<func_t> func{ REL::RelocationID(1119011, 2227206) };  // VR: tested
				return func(this, a_item, a_stackID);
			}

			// members
			Actor* actor;          // 08
			float  rating;         // 10
			float  armorPerks;     // 14
			bool   checkEquipped;  // 18

		private:
			ArmorRatingVisitorBase* ctor(const Actor& a_actor, bool a_checkEquipped)
			{
				using func_t = decltype(&ArmorRatingVisitorBase::ctor);
				static REL::Relocation<func_t> func{ REL::RelocationID(1212617, 2227205) };  // VR: tested
				return func(this, a_actor, a_checkEquipped);
			}
		};
		static_assert(sizeof(ArmorRatingVisitorBase) == 0x20);

		// The engine's own visitor, which counts an object once. It is made on the stack of Actor::CalcArmorRating.
		class __declspec(novtable) ArmorRatingVisitor :
			public ArmorRatingVisitorBase  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ActorUtils__ArmorRatingVisitor };
			static constexpr auto VTABLE{ VTABLE::ActorUtils__ArmorRatingVisitor };

			// members
			BSScrapArray<TESBoundObject*> foundArmor;  // 20
		};
		static_assert(sizeof(ArmorRatingVisitor) == 0x40);

		// The resistance to a damage type that the actor's worn armor gives. 0 unless a_info is a resistance.
		[[nodiscard]] inline float GetEquippedArmorDamageResistance(const Actor& a_actor, const ActorValueInfo* a_info)
		{
			using func_t = decltype(&ActorUtils::GetEquippedArmorDamageResistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1204866, 2227189) };  // VR: tested
			return func(a_actor, a_info);
		}

		// Whether the player may use a stimpak on the reference, such as a companion that is down.
		[[nodiscard]] inline bool PlayerCanStimpak(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&ActorUtils::PlayerCanStimpak);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037816, 2227168) };  // VR: tested
			return func(a_ref);
		}

		/**
		* Rebuilds the actor's typed resistances from its race, class and worn armor.
		*/
		inline void CalculateDamageTypeResistances(Actor& a_actor)
		{
			using func_t = decltype(&CalculateDamageTypeResistances);
			static REL::Relocation<func_t> func{ REL::RelocationID(886654, 2227187) };  // VR: tested
			return func(a_actor);
		}

		/**
		* The weight of the actor's drawn weapon.
		*/
		[[nodiscard]] inline float GetDrawnWeaponWeight(Actor& a_actor)
		{
			using func_t = decltype(&GetDrawnWeaponWeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(976736, 2227193) };  // VR: tested
			return func(a_actor);
		}

		/**
		 * Replaces the actor's animation archetype keyword, null for none. False when it has that one already.
		 */
		inline bool ChangeAnimArchetype(Actor& a_actor, BGSKeyword* a_archetype)
		{
			using func_t = decltype(&ChangeAnimArchetype);
			static REL::Relocation<func_t> func{ REL::RelocationID(1100772, 2227185) };  // VR: checked
			return func(a_actor, a_archetype);
		}

		/**
		 * The node under a_root that the actor's body part data names for a limb: its nodeName, or its targetName with a_targetNode.
		 */
		[[nodiscard]] inline NiAVObject* GetBodyPart3D(Actor& a_actor, NiAVObject& a_root, const BGSBodyPartDefs::LIMB_ENUM& a_limb, bool a_targetNode)
		{
			using func_t = decltype(&GetBodyPart3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(157573, 2227181) };  // VR: checked
			return func(a_actor, a_root, a_limb, a_targetNode);
		}

		/**
		 * The other actor of the paired animation a_actor plays; null without one.
		 */
		[[nodiscard]] inline Actor* GetSynchronizedAnimationPartner(Actor& a_actor)
		{
			using func_t = decltype(&GetSynchronizedAnimationPartner);
			static REL::Relocation<func_t> func{ REL::RelocationID(217197, 2227199) };  // VR: checked
			return func(a_actor);
		}
	}
}
