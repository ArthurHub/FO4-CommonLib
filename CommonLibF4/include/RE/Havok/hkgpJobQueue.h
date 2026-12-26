#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * The queue Havok's mesh tools run their work on, with threads of its own.
	 */
	class hkgpJobQueue
	{
	public:
		/**
		 * A piece of work. It starts once the jobs it depends on are done, and is deleted after it has run.
		 */
		struct __declspec(novtable) IJob
		{
		public:
			static constexpr auto RTTI{ RTTI::hkgpJobQueue__IJob };
			static constexpr auto VTABLE{ VTABLE::hkgpJobQueue__IJob };

			virtual ~IJob();  // 00

			// add
			virtual void Run() = 0;  // 01

			// members
			std::int32_t                    id;            // 08
			std::int32_t                    multiplicity;  // 0C - how many times it is run
			hkInplaceArray<std::int32_t, 8> dependencies;  // 10 - ids
		};
		static_assert(sizeof(IJob) == 0x40);
	};
}
