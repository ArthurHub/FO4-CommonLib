#pragma once

namespace RE
{
	/**
	 * What a body is and how it collides: hknpBody::flags, hknpBodyCinfo::flags and a material's flags.
	 */
	enum class hknpCollisionFlagsEnum : std::uint32_t
	{
		kNone = 0,
		kIsStatic = 1u << 0,
		kIsDynamic = 1u << 1,
		kIsKeyframed = 1u << 2,  // with kIsDynamic: infinite mass
		kIsActive = 1u << 3,
		kRaiseTriggerEvents = 1u << 4,
		kRaiseManifoldStatusEvents = 1u << 5,
		kRaiseManifoldProcessedEvents = 1u << 6,
		kRaiseContactImpulseEvents = 1u << 7,
		kDontCollide = 1u << 8,
		kDontBuildContactJacobians = 1u << 9,
		kTempRebuildCollisionCaches = 1u << 10,
		kTempDropNewCvxCvxCollisions = 1u << 11,
		kTempBodyOrAABBIsModified = 1u << 12,
		kTempRebuildContactCaches = 1u << 13,
		kIsNonRuntime = 1u << 14,
		kIsBreakable = 1u << 15,
		kUserFlag0 = 1u << 16,
		kUserFlag1 = 1u << 17,
		kUserFlag2 = 1u << 18,  // the game's: the body waits to be added, which bhkWorld::IsBodyAdded counts as added
		kUserFlag3 = 1u << 19,
		kEnableRestitution = 1u << 20,
		kEnableTriggerModifier = 1u << 21,
		kEnableImpulseClipping = 1u << 22,
		kEnableMassChanger = 1u << 23,
		kEnableSoftContacts = 1u << 24,
		kEnableSurfaceVelocity = 1u << 25,
		kUserFlag4 = 1u << 26,
		kUserFlag5 = 1u << 27,
		kUserFlag6 = 1u << 28,

		kMaskInternalBodyFlags = 0xF,  // EnableBodyFlags and DisableBodyFlags leave these alone
		kMaskTempFlags = 0x3C00,
		kMaskAutoMaterialFlags = 0x3F00000,
		kMaskAllFlags = 0xFFFFFFFF
	};

	using hknpCollisionFlags = REX::EnumSet<hknpCollisionFlagsEnum, std::uint32_t>;
	static_assert(sizeof(hknpCollisionFlags) == 0x4);
}
