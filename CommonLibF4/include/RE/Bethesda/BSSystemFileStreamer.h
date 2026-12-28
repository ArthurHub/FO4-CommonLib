#pragma once

namespace RE
{
	class BSEventFlag;
}

namespace RE::BSSystemFileStreamer
{
	inline void UncacheAll(bool a_block)
	{
		using func_t = decltype(&UncacheAll);
		static REL::Relocation<func_t> func{ REL::RelocationID(40925, 2268797) };
		return func(a_block);
	}

	/**
	 * Gives the calling thread the event its file reads wait on. Returns the one it had. A thread that reads files sets one when it
	 * starts: a job thread, the loading screen's and the one that serves jobs.
	 */
	inline BSEventFlag* SetThreadEventFlag(BSEventFlag* a_flag)
	{
		using func_t = decltype(&SetThreadEventFlag);
		static REL::Relocation<func_t> func{ REL::RelocationID(584048, 2268808) };  // VR: verified
		return func(a_flag);
	}
}
