#pragma once

#include "RE/Bethesda/HookSites.h"

#if defined(ENABLE_FALLOUT_F4) || defined(ENABLE_FALLOUT_NG)
// The names HookSites' sites had when flat's were in this header, for code written with them. New code takes a site from
// HookSites, and a new site goes there. Every address here is 0 on VR.
namespace RE::FlatHookSites
{
	using HookSites::CallSite;
	using HookSites::PatchSite;

	namespace detail
	{
		/**
		 * A site of every runtime as this header had it: with no address and no callee on VR.
		 */
		consteval CallSite OnFlat(CallSite a_site)
		{
			a_site.function = a_site.function.flat_only();
			a_site.target = a_site.target.flat_only();
			return a_site;
		}

		consteval PatchSite OnFlat(PatchSite a_site)
		{
			a_site.function = a_site.function.flat_only();
			return a_site;
		}
	}

	inline constexpr CallSite MainUpdateFrameTick = detail::OnFlat(HookSites::OnIdleDemoteQueuedActors);

	inline constexpr PatchSite HandleEntryPointStart = detail::OnFlat(HookSites::HandleEntryPointStart);
	inline constexpr PatchSite AppendNavmeshLoopEnd = detail::OnFlat(HookSites::AppendNavmeshLoopEnd);
}
#endif
