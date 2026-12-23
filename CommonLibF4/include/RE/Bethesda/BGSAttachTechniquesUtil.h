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

	namespace BGSAttachTechniquesUtil
	{
		/**
		 * A BGSAttachTechniquesUtil::ProcessTechniquesFunctor of the engine's. It adds no fields to BGSAttachTechniquesUtil::ProcessTechniquesFunctor.
		 */
		struct __declspec(novtable) AttachTechniquesFunctor :
			public BGSAttachTechniquesUtil::ProcessTechniquesFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSAttachTechniquesUtil__AttachTechniquesFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSAttachTechniquesUtil__AttachTechniquesFunctor };
		};
		static_assert(sizeof(AttachTechniquesFunctor) == 0x8);
	}

	namespace BGSAttachTechniquesUtil
	{
		/**
		 * A BGSAttachTechniquesUtil::ProcessTechniquesFunctor of the engine's. It adds no fields to BGSAttachTechniquesUtil::ProcessTechniquesFunctor.
		 */
		struct __declspec(novtable) DetachTechniquesFunctor :
			public BGSAttachTechniquesUtil::ProcessTechniquesFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSAttachTechniquesUtil__DetachTechniquesFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSAttachTechniquesUtil__DetachTechniquesFunctor };
		};
		static_assert(sizeof(DetachTechniquesFunctor) == 0x8);
	}
}
