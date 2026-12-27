#pragma once

#include "RE/Bethesda/BSPathing.h"

namespace RE
{
	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderFlee
	{
	public:
		class PathBuilderFleePath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlee::PathBuilderFleePath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlee__PathBuilderFleePath };
	};
	static_assert(std::is_empty_v<PathBuilderFlee::PathBuilderFleePath>);

	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderFlight
	{
	public:
		class PathBuilderFlyActionPath;
		class PathBuilderFlyHoverPath;
		class PathBuilderFlyLandPath;
		class PathBuilderFlyOrbitPath;
		class PathBuilderFlyPath;
		class PathBuilderFlyTakeOffPath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyActionPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyActionPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyActionPath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyHoverPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyHoverPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyHoverPath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyLandPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyLandPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyLandPath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyOrbitPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyOrbitPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyOrbitPath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyPath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderFlight::PathBuilderFlyTakeOffPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderFlight__PathBuilderFlyTakeOffPath };
	};
	static_assert(std::is_empty_v<PathBuilderFlight::PathBuilderFlyTakeOffPath>);

	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderHide
	{
	public:
		class PathBuilderHidePath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderHide::PathBuilderHidePath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderHide__PathBuilderHidePath };
	};
	static_assert(std::is_empty_v<PathBuilderHide::PathBuilderHidePath>);

	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderLOS
	{
	public:
		class PathBuilderLOSPath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderLOS::PathBuilderLOSPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderLOS__PathBuilderLOSPath };
	};
	static_assert(std::is_empty_v<PathBuilderLOS::PathBuilderLOSPath>);

	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderOptimalLocation
	{
	public:
		class PathBuilderOptimalLocationPath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderOptimalLocation::PathBuilderOptimalLocationPath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderOptimalLocation__PathBuilderOptimalLocationPath };
	};
	static_assert(std::is_empty_v<PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>);

	/**
	 * Only what is nested in it is declared.
	 */
	class PathBuilderSafeStraightLine
	{
	public:
		class PathBuilderSafeStraightLinePath;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath
	{
	public:
		static constexpr auto RTTI{ RTTI::PathBuilderSafeStraightLine__PathBuilderSafeStraightLinePath };
	};
	static_assert(std::is_empty_v<PathBuilderSafeStraightLine::PathBuilderSafeStraightLinePath>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class PathingRequestClosestGoal::PathBuilder
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingRequestClosestGoal__PathBuilder };
	};
	static_assert(std::is_empty_v<PathingRequestClosestGoal::PathBuilder>);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class QuestPathingRequestBuilder
	{
	public:
		static constexpr auto RTTI{ RTTI::QuestPathingRequestBuilder };
	};
	static_assert(std::is_empty_v<QuestPathingRequestBuilder>);
}
