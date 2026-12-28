#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hclClothInstance;
	class hclWorldListener;

	/**
	 * What simulates cloths.
	 */
	class __declspec(novtable) hclWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclWorld };
		static constexpr auto VTABLE{ VTABLE::hclWorld };

		/**
		 * Queues the simulation of the world's cloths for a step of a_timeStep seconds.
		 */
		void addClothJobs(void* a_jobQueue, std::int32_t a_unk2, float a_timeStep, void* a_unk4, void* a_jobs)
		{
			using func_t = decltype(&hclWorld::addClothJobs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1469635, 2278751) };  // VR: checked
			return func(this, a_jobQueue, a_unk2, a_timeStep, a_unk4, a_jobs);
		}

		struct Options
		{
		public:
			// members
			bool onTheFlyNotifications{ false };  // 0
		};
		static_assert(sizeof(Options) == 0x1);

		/**
		 * The constructor. The caller gives the memory, 0xA0 bytes.
		 */
		[[nodiscard]] hclWorld* ctor(const Options& a_options)
		{
			using func_t = decltype(&hclWorld::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(90502, 2278744) };  // VR: tested
			return func(this, a_options);
		}

		/**
		 * Adds a cloth, which the world holds a reference to, and tells the listeners of it and of its collidables.
		 */
		void addClothInstance(hclClothInstance* a_instance)
		{
			using func_t = decltype(&hclWorld::addClothInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(301316, 2278747) };  // VR: checked
			return func(this, a_instance);
		}

		/**
		 * How many bytes step needs, with a_threads threads at work.
		 */
		[[nodiscard]] std::int32_t calcStepBufferSize(std::int32_t a_threads)
		{
			using func_t = decltype(&hclWorld::calcStepBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(948136, 2278755) };  // VR: checked
			return func(this, a_threads);
		}

		/**
		 * Simulates every cloth for a_deltaTime seconds on the calling thread. a_buffer has the size calcStepBufferSize(1) says. The name is
		 * ours; the game itself steps with jobs (addClothJobs).
		 */
		void step(float a_deltaTime, void* a_buffer)
		{
			using func_t = decltype(&hclWorld::step);
			static REL::Relocation<func_t> func{ REL::VariantID(1068838, 2278753, 0x1E58410) };  // VR: checked
			return func(this, a_deltaTime, a_buffer);
		}

		// members
		hkArray<hclClothInstance*> clothInstances;         // 10
		std::uint8_t               unk20[0x20];            // 20 - two arrays
		hkArray<hclWorldListener*> listeners;              // 40
		std::uint8_t               unk50[0x20];            // 50 - two arrays
		std::uint8_t               criticalSection[0x28];  // 70 - an hkCriticalSection
		bool                       unk98;                  // 98
		bool                       onTheFlyNotifications;  // 99
		std::uint8_t               unk9A[0x6];             // 9A
	};
	static_assert(sizeof(hclWorld) == 0xA0);

	/**
	 * A hclWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBSWorld :
		public hclWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBSWorld };
		static constexpr auto VTABLE{ VTABLE::hclBSWorld };

		// members
		std::uint8_t unkA0[0x8];  // A0
	};
	static_assert(sizeof(hclBSWorld) == 0xA8);
}
