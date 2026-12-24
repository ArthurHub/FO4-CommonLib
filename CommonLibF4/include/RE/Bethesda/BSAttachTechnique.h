#pragma once

namespace RE
{
	class RefAttachTechniqueInput;
	namespace BSAttachTechniques
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) BSAttachTechnique
		{
		public:
			static constexpr auto RTTI{ RTTI::BSAttachTechniques__BSAttachTechnique };
			static constexpr auto VTABLE{ VTABLE::BSAttachTechniques__BSAttachTechnique };

			// add
			virtual ~BSAttachTechnique();  // 00
			virtual void Attach();         // 01 - PDB: BGSParticleArrayAttach::Attach(BSAttachTechniques::AttachTechniqueInput&)
			virtual void Detach();         // 02 - PDB: BGSParticleArrayAttach::Detach(BSAttachTechniques::AttachTechniqueInput&)
			virtual void Init();           // 03
		};
		static_assert(sizeof(BSAttachTechnique) == 0x8);
	}

	/**
	 * A BSAttachTechniques::BSAttachTechnique of the engine's. It adds no fields to BSAttachTechniques::BSAttachTechnique.
	 */
	class __declspec(novtable) BGSHavokGeometryAttach :
		public BSAttachTechniques::BSAttachTechnique  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHavokGeometryAttach };
		static constexpr auto VTABLE{ VTABLE::BGSHavokGeometryAttach };

		class ActionPolicy;
		class AttachPolicy;
		class DetachPolicy;
	};
	static_assert(sizeof(BGSHavokGeometryAttach) == 0x8);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BGSHavokGeometryAttach::ActionPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHavokGeometryAttach__ActionPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSHavokGeometryAttach__ActionPolicy };

		// add
		virtual ~ActionPolicy();                                                   // 00
		virtual bool Process(RefAttachTechniqueInput& a_refAttachTechniqueInput);  // 01
	};
	static_assert(sizeof(BGSHavokGeometryAttach::ActionPolicy) == 0x8);

	/**
	 * A BGSHavokGeometryAttach::ActionPolicy of the engine's. It adds no fields to BGSHavokGeometryAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSHavokGeometryAttach::AttachPolicy :
		public BGSHavokGeometryAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHavokGeometryAttach__AttachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSHavokGeometryAttach__AttachPolicy };
	};
	static_assert(sizeof(BGSHavokGeometryAttach::AttachPolicy) == 0x8);

	/**
	 * A BGSHavokGeometryAttach::ActionPolicy of the engine's. It adds no fields to BGSHavokGeometryAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSHavokGeometryAttach::DetachPolicy :
		public BGSHavokGeometryAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHavokGeometryAttach__DetachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSHavokGeometryAttach__DetachPolicy };
	};
	static_assert(sizeof(BGSHavokGeometryAttach::DetachPolicy) == 0x8);

	/**
	 * A BSAttachTechniques::BSAttachTechnique of the engine's. It adds no fields to BSAttachTechniques::BSAttachTechnique.
	 */
	class __declspec(novtable) BGSNamedNodeAttach :
		public BSAttachTechniques::BSAttachTechnique  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNamedNodeAttach };
		static constexpr auto VTABLE{ VTABLE::BGSNamedNodeAttach };

		class ActionPolicy;
		class AttachPolicy;
		class DetachPolicy;
	};
	static_assert(sizeof(BGSNamedNodeAttach) == 0x8);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BGSNamedNodeAttach::ActionPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNamedNodeAttach__ActionPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSNamedNodeAttach__ActionPolicy };

		// add
		virtual ~ActionPolicy();  // 00
		virtual void Process();   // 01 - PDB: BGSNamedNodeAttach::AttachPolicy::Process(RefAttachTechniqueInput&)
	};
	static_assert(sizeof(BGSNamedNodeAttach::ActionPolicy) == 0x8);

	/**
	 * A BGSNamedNodeAttach::ActionPolicy of the engine's. It adds no fields to BGSNamedNodeAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSNamedNodeAttach::AttachPolicy :
		public BGSNamedNodeAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNamedNodeAttach__AttachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSNamedNodeAttach__AttachPolicy };
	};
	static_assert(sizeof(BGSNamedNodeAttach::AttachPolicy) == 0x8);

	/**
	 * A BGSNamedNodeAttach::ActionPolicy of the engine's. It adds no fields to BGSNamedNodeAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSNamedNodeAttach::DetachPolicy :
		public BGSNamedNodeAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNamedNodeAttach__DetachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSNamedNodeAttach__DetachPolicy };
	};
	static_assert(sizeof(BGSNamedNodeAttach::DetachPolicy) == 0x8);

	/**
	 * A BSAttachTechniques::BSAttachTechnique of the engine's. It adds no fields to BSAttachTechniques::BSAttachTechnique.
	 */
	class __declspec(novtable) BGSParticleArrayAttach :
		public BSAttachTechniques::BSAttachTechnique  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSParticleArrayAttach };
		static constexpr auto VTABLE{ VTABLE::BGSParticleArrayAttach };

		class ClearEmitterPolicy;
		class CollectEmitterPolicy;
		class EmitterPolicy;
	};
	static_assert(sizeof(BGSParticleArrayAttach) == 0x8);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BGSParticleArrayAttach::EmitterPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSParticleArrayAttach__EmitterPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSParticleArrayAttach__EmitterPolicy };

		// add
		virtual ~EmitterPolicy();  // 00
		virtual void Process();    // 01 - PDB: BGSParticleArrayAttach::CollectEmitterPolicy::Process(BSPSysArrayEmitter*)
		virtual void Reset();      // 02 - PDB: BGSParticleArrayAttach::CollectEmitterPolicy::Reset(void)
	};
	static_assert(sizeof(BGSParticleArrayAttach::EmitterPolicy) == 0x8);

	/**
	 * A BGSParticleArrayAttach::EmitterPolicy of the engine's. It adds no fields to BGSParticleArrayAttach::EmitterPolicy.
	 */
	class __declspec(novtable) BGSParticleArrayAttach::ClearEmitterPolicy :
		public BGSParticleArrayAttach::EmitterPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSParticleArrayAttach__ClearEmitterPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSParticleArrayAttach__ClearEmitterPolicy };
	};
	static_assert(sizeof(BGSParticleArrayAttach::ClearEmitterPolicy) == 0x8);

	/**
	 * A BGSParticleArrayAttach::EmitterPolicy of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSParticleArrayAttach::CollectEmitterPolicy :
		public BGSParticleArrayAttach::EmitterPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSParticleArrayAttach__CollectEmitterPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSParticleArrayAttach__CollectEmitterPolicy };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSParticleArrayAttach::CollectEmitterPolicy) == 0x20);

	/**
	 * A BSAttachTechniques::BSAttachTechnique of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSMultiTechniqueAttach :
		public BSAttachTechniques::BSAttachTechnique  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMultiTechniqueAttach };
		static constexpr auto VTABLE{ VTABLE::BGSMultiTechniqueAttach };

		class ActionPolicy;
		class AttachPolicy;
		class DetachPolicy;

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(BGSMultiTechniqueAttach) == 0x38);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BGSMultiTechniqueAttach::ActionPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMultiTechniqueAttach__ActionPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSMultiTechniqueAttach__ActionPolicy };

		// add
		virtual ~ActionPolicy();                                                                                               // 00
		virtual bool Process(BSTArray<NiPointer<NiAVObject>>*& a_object, RefAttachTechniqueInput& a_refAttachTechniqueInput);  // 01
	};
	static_assert(sizeof(BGSMultiTechniqueAttach::ActionPolicy) == 0x8);

	/**
	 * A BGSMultiTechniqueAttach::ActionPolicy of the engine's. It adds no fields to BGSMultiTechniqueAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSMultiTechniqueAttach::AttachPolicy :
		public BGSMultiTechniqueAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMultiTechniqueAttach__AttachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSMultiTechniqueAttach__AttachPolicy };
	};
	static_assert(sizeof(BGSMultiTechniqueAttach::AttachPolicy) == 0x8);

	/**
	 * A BGSMultiTechniqueAttach::ActionPolicy of the engine's. It adds no fields to BGSMultiTechniqueAttach::ActionPolicy.
	 */
	class __declspec(novtable) BGSMultiTechniqueAttach::DetachPolicy :
		public BGSMultiTechniqueAttach::ActionPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMultiTechniqueAttach__DetachPolicy };
		static constexpr auto VTABLE{ VTABLE::BGSMultiTechniqueAttach__DetachPolicy };
	};
	static_assert(sizeof(BGSMultiTechniqueAttach::DetachPolicy) == 0x8);
}
