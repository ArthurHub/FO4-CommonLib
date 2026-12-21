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
