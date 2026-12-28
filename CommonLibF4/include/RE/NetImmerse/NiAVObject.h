#pragma once

#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiObjectNET.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class NiAlphaProperty;
	class NiCollisionObject;
	class NiCullingProcess;
	class NiNode;
	class NiUpdateData;
	class PerformOpFunc;

	class __declspec(novtable) NiAVObject :
		public NiObjectNET  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAVObject };
		static constexpr auto VTABLE{ VTABLE::NiAVObject };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiAVObject };

		// FO4VR's vtable has three more entries than flat Fallout 4 before UpdateControllers:
		// two casts in NiObject and UpdateWorldFromParent here. The slot numbers in the
		// comments below are flat ones; every FO4VR slot is three higher. The declarations
		// below reach the right slot on each runtime. These are the FO4VR slots for
		// REL::guarded_read_vfunc.
		static constexpr std::size_t VR_GetObjectByNameSlot{ 0x31 };
		static constexpr std::size_t VR_UpdateWorldDataSlot{ 0x37 };

		// Address Library IDs of NiAVObject's own implementations. Compare one with an
		// object's vtable entry to learn whether the object keeps the base behaviour.
		// FO4VR: GetObjectByName 0x141C233F0, UpdateWorldData 0x141C23740.
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID GetObjectByNameID{ 1330146, 2270108 };
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID UpdateWorldDataID{ 850280, 2270113 };

		/// True when FO4VR's NiAVObject GetObjectByName and UpdateWorldData start with the
		/// expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t getObjectByName[]{ 0x48, 0x8B, 0x12, 0x33, 0xC0, 0x48 };
			static constexpr std::uint8_t updateWorldData[]{ 0x40, 0x53, 0x48, 0x83, 0xEC, 0x60 };
			return REL::code_matches(GetObjectByNameID.address(), getObjectByName) &&
			       REL::code_matches(UpdateWorldDataID.address(), updateWorldData);
		}

		NiAVObject();
		virtual ~NiAVObject();  // NOLINT(modernize-use-override) 00

		// add
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR only. Sets the world transform from the parent's and the local one; NiNode
		// then does the same for its children. No bounds, controllers or update data.
		void UpdateWorldFromParent()  // VR 2A
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateWorldFromParent)>(0x2A, 0x2A, this);
		}
#endif

		void UpdateControllers(NiUpdateData& a_data)  // 28
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateControllers)>(0x28, 0x2B, this, a_data);
		}

		void PerformOp(PerformOpFunc& a_operation)  // 29
		{
			REL::RelocateVirtual<decltype(&NiAVObject::PerformOp)>(0x29, 0x2C, this, a_operation);
		}

		void AttachProperty(NiAlphaProperty* a_prop)  // 2A
		{
			REL::RelocateVirtual<decltype(&NiAVObject::AttachProperty)>(0x2A, 0x2D, this, a_prop);
		}

		void SetMaterialNeedsUpdate(bool a_needsUpdate)  // 2B
		{
			REL::RelocateVirtual<decltype(&NiAVObject::SetMaterialNeedsUpdate)>(0x2B, 0x2E, this, a_needsUpdate);
		}

		void SetDefaultMaterialNeedsUpdateFlag(bool a_flag)  // 2C
		{
			REL::RelocateVirtual<decltype(&NiAVObject::SetDefaultMaterialNeedsUpdateFlag)>(0x2C, 0x2F, this, a_flag);
		}

		void SetAppCulled(bool a_appCulled)  // 2D
		{
			REL::RelocateVirtual<decltype(&NiAVObject::SetAppCulled)>(0x2D, 0x30, this, a_appCulled);
		}

		NiAVObject* GetObjectByName(const BSFixedString& a_name)  // 2E
		{
			return REL::RelocateVirtual<decltype(&NiAVObject::GetObjectByName)>(0x2E, 0x31, this, a_name);
		}

		void SetSelectiveUpdateFlags(bool& a_selectiveUpdate, bool a_selectiveUpdateTransforms, bool& a_rigid)  // 2F
		{
			REL::RelocateVirtual<decltype(&NiAVObject::SetSelectiveUpdateFlags)>(0x2F, 0x32, this, a_selectiveUpdate, a_selectiveUpdateTransforms, a_rigid);
		}

		void UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_flags)  // 30
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateDownwardPass)>(0x30, 0x33, this, a_data, a_flags);
		}

		void UpdateSelectedDownwardPass(NiUpdateData& a_data, std::uint32_t a_flags)  // 31
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateSelectedDownwardPass)>(0x31, 0x34, this, a_data, a_flags);
		}

		void UpdateRigidDownwardPass(NiUpdateData& a_data, std::uint32_t a_flags)  // 32
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateRigidDownwardPass)>(0x32, 0x35, this, a_data, a_flags);
		}

		void UpdateWorldBound()  // 33
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateWorldBound)>(0x33, 0x36, this);
		}

		void UpdateWorldData(NiUpdateData* a_data)  // 34
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateWorldData)>(0x34, 0x37, this, a_data);
		}

		void UpdateTransformAndBounds(NiUpdateData& a_data)  // 35
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateTransformAndBounds)>(0x35, 0x38, this, a_data);
		}

		void UpdateTransforms(NiUpdateData& a_data)  // 36
		{
			REL::RelocateVirtual<decltype(&NiAVObject::UpdateTransforms)>(0x36, 0x39, this, a_data);
		}

		void PreAttachUpdate(NiNode* a_eventualParent, NiUpdateData& a_data)  // 37
		{
			REL::RelocateVirtual<decltype(&NiAVObject::PreAttachUpdate)>(0x37, 0x3A, this, a_eventualParent, a_data);
		}

		void PostAttachUpdate()  // 38
		{
			REL::RelocateVirtual<decltype(&NiAVObject::PostAttachUpdate)>(0x38, 0x3B, this);
		}

		void OnVisible(NiCullingProcess& a_culler)  // 39
		{
			REL::RelocateVirtual<decltype(&NiAVObject::OnVisible)>(0x39, 0x3C, this, a_culler);
		}

		/**
		 * Sets bit 29 of flags on the object and on its parents, up to the first that has it already.
		 */
		void SetScenegraphChange()
		{
			using func_t = decltype(&NiAVObject::SetScenegraphChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1206718, 2270124) };  // VR: tested
			return func(this);
		}

		/**
		 * Clears parent and nothing else (the parent keeps the object as a child), as the game's DetachParent does.
		 */
		void DetachParent() noexcept { parent = nullptr; }

		/**
		 * Detaches the object from its parent (the parent's DetachChild) and sets parent to a_parent. It doesn't add the
		 * object to a_parent's children: NiNode::AttachChild does both.
		 */
		void AttachParent(NiNode* a_parent)
		{
			using func_t = decltype(&NiAVObject::AttachParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(954282, 2270119) };  // VR: tested
			return func(this, a_parent);
		}

		/**
		 * Takes the object out of its parent's children (the parent's DetachChild), which clears parent. The parent's
		 * reference is dropped: hold one to keep the object.
		 */
		void DetachFromScenegraph()
		{
			using func_t = decltype(&NiAVObject::DetachFromScenegraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(1566081, 2270120) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a controller of the object (controllers and its next ones) has bit 8 of its flags (byte 0x11, bit 0)
		 * set.
		 */
		[[nodiscard]] bool ShouldMandatoryUpdate() const
		{
			using func_t = decltype(&NiAVObject::ShouldMandatoryUpdate);
			static REL::Relocation<func_t> func{ REL::VariantID(235902, 2270125, 0x1C23E60) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a controller of the object (controllers and its next ones) is a transform controller
		 * (NiTimeController::IsTransformController).
		 */
		[[nodiscard]] bool HasTransformController() const
		{
			using func_t = decltype(&NiAVObject::HasTransformController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1272325, 2270128) };  // VR: verified
			return func(this);
		}

		/**
		 * Copies a_source's local and world transforms (0x30 to 0xAF) into this object.
		 */
		void CopyTransforms(const NiAVObject* a_source)
		{
			using func_t = decltype(&NiAVObject::CopyTransforms);
			static REL::Relocation<func_t> func{ REL::RelocationID(104325, 2270114) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Hands the object to a_culler's process function, unless it is app-culled (flags bit 0).
		 */
		void Cull(NiCullingProcess& a_culler)
		{
			using func_t = decltype(&NiAVObject::Cull);
			static REL::Relocation<func_t> func{ REL::RelocationID(860960, 2270121) };  // VR: checked
			return func(this, a_culler);
		}

		/**
		 * The selective update: UpdateSelectedDownwardPass from this object, then the parent's UpdateUpwardPass unless
		 * a_data's flags have bit 9.
		 */
		void UpdateSelected(NiUpdateData& a_data)
		{
			using func_t = decltype(&NiAVObject::UpdateSelected);
			static REL::Relocation<func_t> func{ REL::RelocationID(1171324, 2270102) };  // VR: tested
			return func(this, a_data);
		}

		F4_HEAP_REDEFINE_ALIGNED_NEW(NiAVObject);

		[[nodiscard]] bool          GetAppCulled() const noexcept { return flags.flags & 1; }
		[[nodiscard]] std::uint64_t GetFlags() const noexcept { return flags.flags; }
		[[nodiscard]] bool          ShadowCaster() const noexcept { return ~(flags.flags >> 40) & 1; }
		void                        CullGeometry(bool a_cull);
		void                        CullNode(bool a_cull);
		void                        Update(NiUpdateData& a_data);

		// members
		NiNode*                             parent{ nullptr };          // 027
		NiTransform                         local;                      // 030
		NiTransform                         world;                      // 070
		NiBound                             worldBound;                 // 0B0
		NiTransform                         previousWorld;              // 0C0
		NiPointer<NiCollisionObject>        collisionObject;            // 100
		NiTFlags<std::uint64_t, NiAVObject> flags;                      // 108
		std::uintptr_t                      userData{ 0 };              // 110
		float                               fadeAmount{ 1.0F };         // 118
		std::int8_t                         multType{ 0 };              // 11C
		std::int8_t                         meshLODFadingLevel{ 0 };    // 11D
		std::int8_t                         currentMeshLODLevel{ 0 };   // 11E
		std::int8_t                         previousMeshLODLevel{ 0 };  // 11F
	};
	static_assert(sizeof(NiAVObject) == 0x120);
}
