#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkSecondaryCommandDispatcher.h"

namespace RE
{
	class hknpCommandGrid;
	class hknpModifierManager;
	class hknpShapeTagCodec;
	class hknpWorld;
	class hkTaskGraph;
	struct hknpBodyQuality;
	struct hknpDeactivationThreadData;
	struct hknpMaterial;
	struct hknpMotionProperties;
	struct hknpSolverStepInfo;
	struct hknpSpaceSplitterData;

	/**
	 * One thread's allocator for the block streams, in front of a shared one.
	 */
	class hkThreadLocalBlockStreamAllocator
	{
	public:
		// members
		std::int32_t              threadIndex;    // 00
		std::uint32_t             pad04;          // 04
		hkBlockStreamAllocator*   allocator;      // 08
		std::int32_t              numCached;      // 10 - the free blocks it keeps
		std::uint32_t             pad14;          // 14
		hkBlockStreamBase::Block* freeBlocks[8];  // 18
	};
	static_assert(sizeof(hkThreadLocalBlockStreamAllocator) == 0x58);

	/**
	 * What one thread of a step works with: the first argument of a hknpModifier's callbacks, and
	 * hknpEventHandlerInput::threadContext. It lives for the step.
	 */
	class hknpSimulationThreadContext
	{
	public:
		// members
		hknpWorld*                         world;                      // 000
		const hknpBodyQuality*             qualities;                  // 008 - the library's
		std::int32_t                       numQualities;               // 010
		std::uint32_t                      pad014;                     // 014
		const hknpMaterial*                materials;                  // 018
		std::int32_t                       numMaterials;               // 020
		std::uint32_t                      pad024;                     // 024
		const hknpMotionProperties*        motionProperties;           // 028
		hknpModifierManager*               modifierManager;            // 030
		hknpShapeTagCodec*                 shapeTagCodec;              // 038
		std::uint32_t                      contactSolverType;          // 040 - the world's
		std::uint8_t                       unk044[0xC];                // 044
		std::byte                          triangleShapes[2][0xF0];    // 050 - room for a mesh's triangle, of A and of B
		void*                              triangleShapePointers[2];   // 230
		hknpDeactivationThreadData*        deactivationThreadData;     // 240 - the thread's part of the solver task's deactivation step info
		hknpSolverStepInfo*                solverStepInfo;             // 248 - from the solver task's constructor to the end of the solve
		std::uint64_t                      unk250[2];                  // 250
		hknpSpaceSplitterData*             spaceSplitterData;          // 260 - the thread's sums for hknpDynamicSpaceSplitter
		hkBool                             contactCachingEnabled;      // 268 - the world's
		hkThreadLocalBlockStreamAllocator* stepLocalStreamAllocator;   // 270
		hkThreadLocalBlockStreamAllocator* persistentStreamAllocator;  // 278
		hkThreadLocalBlockStreamAllocator* streamAllocator;            // 280 - the one of the two in use
		void*                              solverTemps[3];             // 288
		hkBlockStreamBase::Stream          commands;                   // 2A0 - the events and commands this thread queued
		hkBlockStreamCommandWriter*        commandWriter;              // 3A0
		hknpCommandGrid*                   commandGrid;                // 3A8
		hkBlockStreamBase::LinkedRange     commandRange;               // 3B0 - of the grid cell whose commands are being queued
		std::uint64_t                      pad3D0[2];                  // 3D0
	};
	static_assert(sizeof(hknpSimulationThreadContext) == 0x3E0);
	static_assert(offsetof(hknpSimulationThreadContext, commands) == 0x2A0);

	/**
	 * A step's threads: hknpWorld::simulationContext, which is made before the collide phase and dropped after the solve.
	 */
	class hknpSimulationContext
	{
	public:
		// members
		hkTaskGraph*                            taskGraph;           // 0000
		std::int32_t                            numThreads;          // 0008 - hknpStepInput::numThreads
		std::int32_t                            numExtraThreads;     // 000C
		hknpSimulationThreadContext             threadContexts[12];  // 0010
		hkArray<hkBlockStreamBase::LinkedRange> commandGrid;         // 2E90 - by cell of the step's grid: the commands queued for it, in the order they are handed out
		hkBlockStreamBase::Stream               mergedCommands;      // 2EA0 - every thread's, in the grid's order: dispatchPostCollideCommands
		hkThreadLocalBlockStreamAllocator*      streamAllocators;    // 2FA0
		std::uint64_t                           unk2FA8;             // 2FA8
	};
	static_assert(sizeof(hknpSimulationContext) == 0x2FB0);
	static_assert(offsetof(hknpSimulationContext, mergedCommands) == 0x2EA0);
}
