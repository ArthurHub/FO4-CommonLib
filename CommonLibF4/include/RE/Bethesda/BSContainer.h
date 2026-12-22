#pragma once

namespace RE::BSContainer
{
	/**
	 * What a visitor answers the engine's walks: 1 goes on, 0 stops. The script VM's ForEachBoundObject goes on while the
	 * functor returns 1 (OG 0x2733EB0), and ArmorRatingVisitorBase's visit returns 1 for every item.
	 */
	enum class ForEachResult
	{
		kStop = 0,
		kContinue = 1  // CHANGED: the values were swapped (kContinue 0, kStop 1), the opposite of the engine's
	};
}
