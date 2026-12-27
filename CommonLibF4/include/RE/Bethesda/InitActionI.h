#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hknpSurfaceVelocity;
	class NiAVObject;
	class TESObjectREFR;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) InitActionI
	{
	public:
		static constexpr auto RTTI{ RTTI::InitActionI };
		static constexpr auto VTABLE{ VTABLE::InitActionI };

		// add
		virtual ~InitActionI();                              // 00
		virtual void OnInit();                               // 01 - PDB: BGSConveyorBelt::ConveyorBelt::OnInit(TESObjectREFR&)
		virtual void OnDetach();                             // 02 - PDB: BGSConveyorBelt::ConveyorBelt::OnDetach(TESObjectREFR&)
		virtual void SaveGame(BGSSaveFormBuffer* a_buffer);  // 03
		virtual void LoadGame();                             // 04 - PDB: BGSMotorAction::FanMotor::LoadGame(BGSLoadFormBuffer*,ExtraInitActions&)
		virtual void Unk_05();                               // 05
		virtual void Unk_06();                               // 06

		// members
		InitActionI* next;  // 08 - owned
	};
	static_assert(sizeof(InitActionI) == 0x10);

	namespace BGSConveyorBelt
	{
		/**
		 * What makes a reference a conveyor belt, kept in its ExtraInitActions. The velocity is in the space of the node.
		 */
		class __declspec(novtable) ConveyorBelt :
			public InitActionI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSConveyorBelt__ConveyorBelt };
			static constexpr auto VTABLE{ VTABLE::BGSConveyorBelt__ConveyorBelt };

			// members
			hknpSurfaceVelocity* surfaceVelocity;  // 10 - null until the reference has its 3D
			BSFixedString        nodeName;         // 18
			hkVector4f           velocity;         // 20 - in Havok's units a second
			bool                 on;               // 30
			bool                 reversed;         // 31
		};
		static_assert(sizeof(ConveyorBelt) == 0x40);

		/**
		 * Makes the reference a conveyor belt whose node a_node moves what lies on it, or gives the belt it is the new velocity and
		 * state. 0 for a new belt, 4 for one that was there.
		 */
		inline std::uint32_t Add(TESObjectREFR& a_ref, const BSFixedString& a_node, const hkVector4f& a_velocity, bool a_on, bool a_reversed)
		{
			using func_t = decltype(&Add);
			static REL::Relocation<func_t> func{ REL::RelocationID(311089, 2189347) };  // VR: tested
			return func(a_ref, a_node, a_velocity, a_on, a_reversed);
		}

		/**
		 * Takes the belt away; 5 when the reference has none.
		 */
		inline std::uint32_t Remove(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Remove);
			static REL::Relocation<func_t> func{ REL::VariantID(204271, 2189348, 0x57CC0) };  // VR: tested
			return func(a_ref);
		}

		[[nodiscard]] inline bool Has(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Has);
			static REL::Relocation<func_t> func{ REL::VariantID(1426880, 2714306, 0x57D60) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * The belt's own velocity, not reversed; false without a belt.
		 */
		inline bool GetVelocity(TESObjectREFR& a_ref, hkVector4f& a_velocity)
		{
			using func_t = decltype(&GetVelocity);
			static REL::Relocation<func_t> func{ REL::VariantID(190642, 2189350, 0x57DE0) };  // VR: tested
			return func(a_ref, a_velocity);
		}

		/**
		 * Changes how fast the belt moves now; ConveyorBelt::velocity keeps the one it was made with. False without a belt.
		 */
		inline bool SetLinVelLocalSpace(TESObjectREFR& a_ref, const hkVector4f& a_velocity)
		{
			using func_t = decltype(&SetLinVelLocalSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(974457, 2189351) };  // VR: tested
			return func(a_ref, a_velocity);
		}

		/**
		 * Starts or stops the belt; false without one.
		 */
		inline bool SetOn(TESObjectREFR& a_ref, bool a_on)
		{
			using func_t = decltype(&SetOn);
			static REL::Relocation<func_t> func{ REL::VariantID(1493174, 2189352, 0x57F30) };  // VR: tested
			return func(a_ref, a_on);
		}

		[[nodiscard]] inline bool IsOn(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&IsOn);
			static REL::Relocation<func_t> func{ REL::VariantID(695224, 2189353, 0x57FC0) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Turns the belt's direction; false without one.
		 */
		inline bool SetReversed(TESObjectREFR& a_ref, bool a_reversed)
		{
			using func_t = decltype(&SetReversed);
			static REL::Relocation<func_t> func{ REL::VariantID(1040273, 2189354, 0x58040) };  // VR: tested
			return func(a_ref, a_reversed);
		}

		/**
		 * Whether the 3D has a node made for a belt, by its extra data.
		 */
		[[nodiscard]] inline bool ContainsConveyorBelt(NiAVObject& a_object)
		{
			using func_t = decltype(&ContainsConveyorBelt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1468553, 2189345) };  // VR: tested
			return func(a_object);
		}
	}

	namespace BGSMotorAction
	{
		/**
		 * A InitActionI of the engine's.
		 */
		class __declspec(novtable) FanMotor :
			public InitActionI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMotorAction__FanMotor };
			static constexpr auto VTABLE{ VTABLE::BGSMotorAction__FanMotor };

			// members
			void*         action;         // 10 - the counted Havok action, while it is attached
			BSFixedString target;         // 18 - the name of the node it moves
			hkVector4f    velocityForce;  // 20
			bool          on;             // 30
		};
		static_assert(sizeof(FanMotor) == 0x40);
	}
}
