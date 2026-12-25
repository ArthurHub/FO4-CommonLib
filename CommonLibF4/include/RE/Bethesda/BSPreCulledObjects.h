#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/Settings.h"
#include "RE/NetImmerse/NiBound.h"

namespace RE
{
	class BSCullingGroup;
	class NiAVObject;

	/**
	 * A set of objects to cull against one camera, which a job each works on. Its fields are not mapped.
	 */
	class BSCullingGroup
	{
	public:
		/**
		 * Adds an object to cull with its bound. a_flags is 0 from the callers that add the precomputed visibility's objects.
		 * Only between the group's StartAdding and Process, in the frame's own draw.
		 */
		void Add(NiAVObject* a_object, const NiBound& a_bound, std::uint32_t a_flags)
		{
			using func_t = decltype(&BSCullingGroup::Add);
			static REL::Relocation<func_t> func{ REL::RelocationID(1175493, 2275917) };  // VR: checked
			return func(this, a_object, a_bound, a_flags);
		}
	};

	struct BSPreCulledObjects
	{
	public:
		// Turns the pre-culled objects off for a while (on again with false). With a_update, and when they were on and
		// bUsePreCulledObjects:Display is set, it updates them at once.
		static void SetTempDisabled(bool a_disabled, bool a_update)
		{
			using func_t = decltype(&BSPreCulledObjects::SetTempDisabled);
			static REL::Relocation<func_t> func{ REL::VariantID(1263609, 2317326, 0x27E0DE0) };  // VR: tested
			return func(a_disabled, a_update);
		}

		/**
		 * Whether the pre-culled objects are in use now: wanted (QWantEnabled), bUsePreCulledObjects:Display set and not
		 * switched off for a while (QTempDisabled).
		 */
		[[nodiscard]] static bool QEnabled()
		{
			using func_t = decltype(&BSPreCulledObjects::QEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(917969, 2317322) };  // VR: checked
			return func();
		}

		/**
		 * Whether SetTempDisabled has switched the pre-culled objects off.
		 */
		[[nodiscard]] static bool QTempDisabled()
		{
			using func_t = decltype(&BSPreCulledObjects::QTempDisabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(824819, 2317325) };  // VR: tested
			return func();
		}

		/**
		 * The flag SetWantEnabled writes: whether the pre-culled objects are wanted, not whether they are in use now.
		 */
		[[nodiscard]] static bool QWantEnabled()
		{
			using func_t = decltype(&BSPreCulledObjects::QWantEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(652211, 2317323) };  // VR: tested
			return func();
		}

		/**
		 * Turns the pre-culled objects on or off: the flag QWantEnabled reads. Unless they are now in use (on,
		 * bUsePreCulledObjects:Display set and not switched off by SetTempDisabled), it then runs the update that
		 * SetTempDisabled's a_update runs.
		 */
		static void SetWantEnabled(bool a_enabled)
		{
			using func_t = decltype(&BSPreCulledObjects::SetWantEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1090712, 2317324) };  // VR: tested
			return func(a_enabled);
		}

		/**
		* FO4VR's value of bUseShadowSplits:Umbra, read in the pre-culled objects' code; the flat games have no such
		* function. The name is ours.
		*/
		[[nodiscard]] static bool QUseShadowSplits()
		{
			using func_t = decltype(&BSPreCulledObjects::QUseShadowSplits);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x27E0DC0) };  // VR: tested
			return func();
		}

		struct ObjectRecord
		{
		public:
			// members
			NiAVObject*   obj{ nullptr };  // 00
			std::uint32_t flags{ 0 };      // 08
		};
		static_assert(sizeof(ObjectRecord) == 0x10);

		/**
		 * bUsePreCulledObjects:Display.
		 */
		[[nodiscard]] static Setting* GetUsePreCulledObjects()
		{
			static REL::Relocation<Setting*> data{ REL::VariantID(1252712, 2677863, 0x391D828, 4784531) };  // VR: checked
			return data.get();
		}

		/**
		 * Adds the objects the precomputed visibility leaves visible for the sun's shadows to a culling group. The sun's culling
		 * calls it.
		 */
		static void AddToShadowCullingGroup(BSCullingGroup* a_group)
		{
			using func_t = decltype(&BSPreCulledObjects::AddToShadowCullingGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(1142692, 2317328, 0x27E0F60) };  // VR: checked
			return func(a_group);
		}

		/**
		 * AddToShadowCullingGroup for the rain's occlusion map.
		 */
		static void AddToRainCullingGroup(BSCullingGroup* a_group)
		{
			using func_t = decltype(&BSPreCulledObjects::AddToRainCullingGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(410310, 2317329, 0x27E12C0) };  // VR: checked
			return func(a_group);
		}

		// Called when an object's visibility changes, with the pointer it was registered with and whether it is visible.
		using VisibilityCallback = BSTTuple<void (*)(void*, bool), void*>;

		/**
		 * The objects the precomputed visibility shows this frame, as the numeric IDs of their references with the object's number
		 * in the high byte. Filled while the frame culls.
		 */
		[[nodiscard]] static BSTArray<std::uint32_t>& GetVisibleObjects()
		{
			static REL::Relocation<BSTArray<std::uint32_t>*> data{ REL::RelocationID(1370583, 2712646) };  // VR: checked
			return *data;
		}

		/**
		 * Adds the visible objects to the camera's culling groups. Hook it to show more: what stands behind an object the game has
		 * lost still counts as hidden by it. FO4VR adds them in jobs of its own.
		 */
		static void AddToCullingGroup(BSCullingGroup* a_group, BSCullingGroup* a_noShadowGroup)
		{
			using func_t = decltype(&BSPreCulledObjects::AddToCullingGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(997287, 2317327, 0) };  // VR: broken (VR has none)
			return func(a_group, a_noShadowGroup);
		}

		/**
		 * Tells the precomputed visibility which 3D an ID of GetVisibleObjects has; null takes it out.
		 */
		static void UpdateIDto3DMap(std::uint32_t a_id, NiAVObject* a_object)
		{
			using func_t = decltype(&BSPreCulledObjects::UpdateIDto3DMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1162647, 2317305) };  // VR: checked
			return func(a_id, a_object);
		}

		/**
		 * Registers a callback for an ID that has no 3D of its own.
		 */
		static void AddVisibilityCallBackForID(std::uint32_t a_id, const VisibilityCallback& a_callback)
		{
			using func_t = decltype(&BSPreCulledObjects::AddVisibilityCallBackForID);
			static REL::Relocation<func_t> func{ REL::RelocationID(350676, 2317306) };  // VR: checked
			return func(a_id, a_callback);
		}

		/**
		 * Registers a callback for an object. Remove it before the object goes.
		 */
		static void AddVisibilityCallBackForObj(NiAVObject* a_object, const VisibilityCallback& a_callback)
		{
			using func_t = decltype(&BSPreCulledObjects::AddVisibilityCallBackForObj);
			static REL::Relocation<func_t> func{ REL::RelocationID(388959, 2317309) };  // VR: checked
			return func(a_object, a_callback);
		}

		/**
		 * Ends AddVisibilityCallBackForID.
		 */
		static void RemoveVisibilityCallBackForID(std::uint32_t a_id)
		{
			using func_t = decltype(&BSPreCulledObjects::RemoveVisibilityCallBackForID);
			static REL::Relocation<func_t> func{ REL::RelocationID(136788, 2317308) };  // VR: checked
			return func(a_id);
		}

		/**
		 * Ends AddVisibilityCallBackForObj.
		 */
		static void RemoveVisibilityCallBackForObj(NiAVObject* a_object)
		{
			using func_t = decltype(&BSPreCulledObjects::RemoveVisibilityCallBackForObj);
			static REL::Relocation<func_t> func{ REL::RelocationID(1080001, 2317310) };  // VR: checked
			return func(a_object);
		}

		/**
		 * Moves an ID's callback to another ID.
		 */
		static void ChangeVisibilityCallBackID(std::uint32_t a_oldID, std::uint32_t a_newID)
		{
			using func_t = decltype(&BSPreCulledObjects::ChangeVisibilityCallBackID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1041766, 2317307) };  // VR: checked
			return func(a_oldID, a_newID);
		}
	};
	static_assert(std::is_empty_v<BSPreCulledObjects>);
}
