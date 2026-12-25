#pragma once

namespace RE
{
	class BSCullingGroup;
	class NiAVObject;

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
			static REL::Relocation<func_t> func{ REL::RelocationID(824819, 2317325) };  // VR: checked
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
	};
	static_assert(std::is_empty_v<BSPreCulledObjects>);
}
