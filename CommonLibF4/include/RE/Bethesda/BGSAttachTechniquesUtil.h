#pragma once

namespace RE
{
	namespace BGSAttachTechniquesUtil
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) ProcessTechniquesFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSAttachTechniquesUtil__ProcessTechniquesFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSAttachTechniquesUtil__ProcessTechniquesFunctor };

			// add
			virtual ~ProcessTechniquesFunctor();  // 00
			virtual void Unk_01();                // 01
		};
		static_assert(sizeof(ProcessTechniquesFunctor) == 0x8);
	}
}
