#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class bhkBlendCollisionObject;
	class bhkLimitedHingeConstraint;
	class bhkNiCollisionObject;
	class bhkNPCollisionObject;
	class bhkRigidBody;
	class BSDynamicTriShape;
	class BSFadeNode;
	class BSGeometry;
	class BSLines;
	class BSMultiBoundNode;
	class BSSegmentedTriShape;
	class BSSubIndexTriShape;
	class BSTriShape;
	class NiCloningProcess;
	class NiControllerManager;
	class NiGeometry;
	class NiLight;
	class NiNode;
	class NiObjectGroup;
	class NiParticles;
	class NiParticleSystem;
	class NiPointLight;
	class NiStream;
	class NiSwitchNode;
	class NiTriBasedGeom;
	class NiTriShape;
	class NiTriStrips;

	template <class T>
	class NiPointer;

	struct NiRTTI;

	class __declspec(novtable) NiObject :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiObject };
		static constexpr auto VTABLE{ VTABLE::NiObject };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiObject };

		NiObject() { stl::emplace_vtable(this); }
		virtual ~NiObject() = default;  // NOLINT(modernize-use-override) 00

		// add
		virtual const NiRTTI*        GetRTTI() const;                           // 02
		virtual NiNode*              IsNode() { return nullptr; }               // 04
		virtual const NiNode*        IsNode() const { return nullptr; }         // 03
		virtual NiSwitchNode*        IsSwitchNode() { return nullptr; }         // 05
		virtual BSFadeNode*          IsFadeNode() { return nullptr; }           // 06
		virtual BSMultiBoundNode*    IsMultiBoundNode() { return nullptr; }     // 07
		virtual BSGeometry*          IsGeometry() { return nullptr; }           // 08
		virtual NiTriStrips*         IsTriStrips() { return nullptr; }          // 09
		virtual BSTriShape*          IsTriShape() { return nullptr; }           // 0A
		virtual BSDynamicTriShape*   IsDynamicTriShape() { return nullptr; }    // 0B
		virtual BSSegmentedTriShape* IsSegmentedTriShape() { return nullptr; }  // 0C
		virtual BSSubIndexTriShape*  IsSubIndexTriShape() { return nullptr; }   // 0D
		virtual NiGeometry*          IsNiGeometry() { return nullptr; }         // 0E
		virtual NiTriBasedGeom*      IsNiTriBasedGeom() { return nullptr; }     // 0F
		virtual NiTriShape*          IsNiTriShape() { return nullptr; }         // 10
		virtual NiParticles*         IsParticlesGeom() { return nullptr; }      // 11
		virtual NiParticleSystem*    IsParticleSystem() { return nullptr; }     // 12
		virtual BSLines*             IsLinesGeom() { return nullptr; }          // 13
		virtual NiLight*             IsLight() { return nullptr; }              // 14
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has two more casts here, so every NiObject slot after IsLight is two higher on
		// FO4VR. Only NiPointLight and NiSpotLight override them, both returning this; the names
		// follow from that.
		NiPointLight* IsPointLight()  // VR 16
		{
			using func_t = NiPointLight* (NiObject::*)();
			return REL::RelocateVirtual<func_t>(0x16, 0x16, this);
		}

		const NiPointLight* IsPointLight() const  // VR 15
		{
			using func_t = const NiPointLight* (NiObject::*)() const;
			return REL::RelocateVirtual<func_t>(0x15, 0x15, this);
		}
#endif

		bhkNiCollisionObject* IsBhkNiCollisionObject()  // 15
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsBhkNiCollisionObject)>(0x15, 0x17, this);
		}

		bhkBlendCollisionObject* IsBhkBlendCollisionObject()  // 16
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsBhkBlendCollisionObject)>(0x16, 0x18, this);
		}

		bhkRigidBody* IsBhkRigidBody()  // 17
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsBhkRigidBody)>(0x17, 0x19, this);
		}

		bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint()  // 18
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsBhkLimitedHingeConstraint)>(0x18, 0x1A, this);
		}

		bhkNPCollisionObject* IsbhkNPCollisionObject()  // 19
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsbhkNPCollisionObject)>(0x19, 0x1B, this);
		}

		NiObject* CreateClone(NiCloningProcess& a_cloneData)  // 1A
		{
			return REL::RelocateVirtual<decltype(&NiObject::CreateClone)>(0x1A, 0x1C, this, a_cloneData);
		}

		void LoadBinary(NiStream& a_stream)  // 1B
		{
			REL::RelocateVirtual<decltype(&NiObject::LoadBinary)>(0x1B, 0x1D, this, a_stream);
		}

		void LinkObject(NiStream& a_stream)  // 1C
		{
			REL::RelocateVirtual<decltype(&NiObject::LinkObject)>(0x1C, 0x1E, this, a_stream);
		}

		bool RegisterStreamables(NiStream& a_stream)  // 1D
		{
			return REL::RelocateVirtual<decltype(&NiObject::RegisterStreamables)>(0x1D, 0x1F, this, a_stream);
		}

		void SaveBinary(NiStream& a_stream)  // 1E
		{
			REL::RelocateVirtual<decltype(&NiObject::SaveBinary)>(0x1E, 0x20, this, a_stream);
		}

		bool IsEqual(NiObject* a_object)  // 1F
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsEqual)>(0x1F, 0x21, this, a_object);
		}

		void ProcessClone(NiCloningProcess& a_cloning)  // 20
		{
			REL::RelocateVirtual<decltype(&NiObject::ProcessClone)>(0x20, 0x22, this, a_cloning);
		}

		void PostLinkObject(NiStream& a_stream)  // 21
		{
			REL::RelocateVirtual<decltype(&NiObject::PostLinkObject)>(0x21, 0x23, this, a_stream);
		}

		bool StreamCanSkip()  // 22
		{
			return REL::RelocateVirtual<decltype(&NiObject::StreamCanSkip)>(0x22, 0x24, this);
		}

		const NiRTTI* GetStreamableRTTI()  // 23
		{
			return REL::RelocateVirtual<decltype(&NiObject::GetStreamableRTTI)>(0x23, 0x25, this);
		}

		std::uint32_t GetBlockAllocationSize() const  // 24
		{
			return REL::RelocateVirtual<decltype(&NiObject::GetBlockAllocationSize)>(0x24, 0x26, this);
		}

		NiObjectGroup* GetGroup() const  // 25
		{
			return REL::RelocateVirtual<decltype(&NiObject::GetGroup)>(0x25, 0x27, this);
		}

		void SetGroup(NiObjectGroup* a_group)  // 26
		{
			REL::RelocateVirtual<decltype(&NiObject::SetGroup)>(0x26, 0x28, this, a_group);
		}

		NiControllerManager* IsNiControllerManager()  // 27
		{
			return REL::RelocateVirtual<decltype(&NiObject::IsNiControllerManager)>(0x27, 0x29, this);
		}

		// A copy of the object and everything under it (CreateClone, then ProcessClone on each), made under
		// a_cloning; a NiNode clone comes back with no parent.
		[[nodiscard]] NiObject* Clone(NiCloningProcess& a_cloning)
		{
			using func_t = NiObject* (NiObject::*)(NiCloningProcess&);
			static REL::Relocation<func_t> func{ REL::RelocationID(418201, 2269855) };  // VR: tested
			return func(this, a_cloning);
		}

		/**
		 * Clone with a cloning process of the game's default settings, made and freed on the stack.
		 */
		[[nodiscard]] NiObject* Clone()
		{
			using func_t = NiObject* (NiObject::*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(604942, 2269854) };  // VR: tested
			return func(this);
		}

		/**
		 * A copy of the object and everything it links to, made by saving it to a stream in memory and loading it back:
		 * a_copy gets the loaded top object (it keeps the reference). The copy shares nothing with the original. Its
		 * class is the stream loader's: a BSFadeNode comes back a NiNode (RegisterBSFadeNode gives it NiNode's loader).
		 */
		void CreateDeepCopy(NiPointer<NiObject>& a_copy)
		{
			using func_t = decltype(&NiObject::CreateDeepCopy);
			static REL::Relocation<func_t> func{ REL::RelocationID(750380, 2269858) };  // VR: tested
			return func(this, a_copy);
		}

		F4_HEAP_REDEFINE_NEW(NiObject);
	};
	static_assert(sizeof(NiObject) == 0x10);

	/**
	 * The objects the main thread releases later. The game puts 3D here that another thread mustn't destroy.
	 */
	namespace NiObjectGarbage
	{
		/**
		 * Keeps an object with at most two references alive until the main thread clears the list; whether it did. a_object keeps
		 * its own reference. The list takes nothing while it is cleared.
		 */
		[[nodiscard]] inline bool Add(NiPointer<NiRefObject>& a_object)
		{
			using func_t = decltype(&Add);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093452, 2270153) };  // VR: checked
			return func(a_object);
		}
	}
}
