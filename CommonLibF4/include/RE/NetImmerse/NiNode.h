#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class NiParticles;

	class BSFaceGenAnimationData;
	class __declspec(novtable) NiNode :
		public NiAVObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiNode };
		static constexpr auto VTABLE{ VTABLE::NiNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiNode };

		// Address Library ID of NiNode's GetObjectByName (FO4VR 0x141C18500), which searches
		// the children. See NiAVObject::VR_GetObjectByNameSlot.
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID GetObjectByNameID{ 1068190, 2269960 };

		/// True when FO4VR's NiNode GetObjectByName starts with the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x48, 0x89, 0x74, 0x24, 0x10, 0x57 };
			return REL::code_matches(GetObjectByNameID.address(), code);
		}

		// NOLINTNEXTLINE(modernize-use-equals-default)
		NiNode() :
			NiNode(0)
		{}

		explicit NiNode(std::uint32_t a_numChildren)
		{
			stl::emplace_vtable(this);
			// Built in place over the empty default one (it owns nothing), as the engine's constructor does: a
			// temporary assigned here would free the storage the node keeps.
			std::construct_at(&GetRuntimeData().children, a_numChildren);
			static REL::Relocation<std::uintptr_t> childrenVTable{ REL::ID(390064) };
			reinterpret_cast<std::uintptr_t&>(GetRuntimeData().children) = childrenVTable.address();
		}

		/**
		 * Makes a node as the game does, with room for a_numChildren children: keep it in a NiPointer.
		 */
		[[nodiscard]] static NiNode* Create(std::uint32_t a_numChildren = 0)
		{
			auto* node = static_cast<NiNode*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x180 : 0x140));
			return node ? node->ctor(a_numChildren) : nullptr;
		}

		// add
		// Flat slot in each comment; the FO4VR slot is three higher (see NiAVObject). Of two
		// overloads, the one that returns the removed child comes first in the vtable.
		void AttachChild(NiAVObject* a_child, bool a_firstAvail)  // 3A
		{
			REL::RelocateVirtual<decltype(&NiNode::AttachChild)>(0x3A, 0x3D, this, a_child, a_firstAvail);
		}

		void InsertChildAt(std::uint32_t a_idx, NiAVObject* a_child)  // 3B
		{
			REL::RelocateVirtual<decltype(&NiNode::InsertChildAt)>(0x3B, 0x3E, this, a_idx, a_child);
		}

		void DetachChild(NiAVObject* a_child)  // 3D
		{
			using DetachChild = void (NiNode::*)(NiAVObject*);
			REL::RelocateVirtual<DetachChild>(0x3D, 0x40, this, a_child);
		}

		void DetachChild(NiAVObject* a_child, NiPointer<NiAVObject>& a_avObject)  // 3C
		{
			using DetachChild = void (NiNode::*)(NiAVObject*, NiPointer<NiAVObject>&);
			REL::RelocateVirtual<DetachChild>(0x3C, 0x3F, this, a_child, a_avObject);
		}

		void DetachChildAt(std::uint32_t a_idx)  // 3F
		{
			using DetachChildAt = void (NiNode::*)(std::uint32_t);
			REL::RelocateVirtual<DetachChildAt>(0x3F, 0x42, this, a_idx);
		}

		void DetachChildAt(std::uint32_t a_idx, NiPointer<NiAVObject>& a_avObject)  // 3E
		{
			using DetachChildAt = void (NiNode::*)(std::uint32_t, NiPointer<NiAVObject>&);
			REL::RelocateVirtual<DetachChildAt>(0x3E, 0x41, this, a_idx, a_avObject);
		}

		void SetAt(std::uint32_t a_idx, NiAVObject* a_child)  // 41
		{
			using SetAt = void (NiNode::*)(std::uint32_t, NiAVObject*);
			REL::RelocateVirtual<SetAt>(0x41, 0x44, this, a_idx, a_child);
		}

		void SetAt(std::uint32_t a_idx, NiAVObject* a_child, NiPointer<NiAVObject>& a_avObject)  // 40
		{
			using SetAt = void (NiNode::*)(std::uint32_t, NiAVObject*, NiPointer<NiAVObject>&);
			REL::RelocateVirtual<SetAt>(0x40, 0x43, this, a_idx, a_child, a_avObject);
		}

		void UpdateUpwardPass(NiUpdateData& a_data)  // 42
		{
			REL::RelocateVirtual<decltype(&NiNode::UpdateUpwardPass)>(0x42, 0x45, this, a_data);
		}

		/**
		 * Detaches every child: each one's parent is cleared, the node's scenegraph change is set and the node's
		 * references are dropped.
		 */
		void DetachAllChildren()
		{
			using func_t = decltype(&NiNode::DetachAllChildren);
			static REL::Relocation<func_t> func{ REL::RelocationID(577676, 2269956) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether two trees have the same shape: the same object, or the same Ni class and, for nodes, as many children
		 * with each pair (null or not alike) the same in turn. Names and transforms aren't compared.
		 */
		[[nodiscard]] static bool SameTopology(NiAVObject* a_lhs, NiAVObject* a_rhs)
		{
			using func_t = decltype(&NiNode::SameTopology);
			static REL::Relocation<func_t> func{ REL::RelocationID(944470, 2269970) };  // VR: tested
			return func(a_lhs, a_rhs);
		}

	private:
		NiNode* ctor(std::uint32_t a_numChildren)
		{
			using func_t = decltype(&NiNode::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(20633, 2269948) };  // VR: tested
			return func(this, a_numChildren);
		}

	public:
		F4_HEAP_REDEFINE_ALIGNED_NEW(NiNode);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                 \
	NiTObjectArray<NiPointer<NiAVObject>> children;                  /*120*/ \
	BSTAtomicValue<std::uint32_t>         dirtyState;                /*138*/ \
	float                                 meshLODFadeAmount{ 0.0F }; /*13C*/
            RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x20);

		[[nodiscard]] inline RUNTIME_DATA& GetRuntimeData() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x120, 0x160);
		}

		[[nodiscard]] inline const RUNTIME_DATA& GetRuntimeData() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x120, 0x160);
		}

		// members
#if !defined(ENABLE_FALLOUT_VR)
		RUNTIME_DATA_CONTENT
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
		std::uint32_t pad120[0x10];  // 120
		RUNTIME_DATA_CONTENT
#else
		// All flags enabled ("all" configuration): ensure space for RUNTIME_DATA at 0x120
		RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiNode) == 0x140);
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
	static_assert(sizeof(NiNode) == 0x180);
#else
	// All flags enabled ("all" configuration): same layout as non-VR at compile time
	static_assert(sizeof(NiNode) == 0x140);
#endif

	/**
	 * A NiNode of the engine's.
	 */
	class __declspec(novtable) BSClearZNode :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSClearZNode };
		static constexpr auto VTABLE{ VTABLE::BSClearZNode };

		// members
		std::uint16_t unk140;      // 140, VR 180
		float         clearZFar;   // 144, VR 184
		float         clearZNear;  // 148, VR 188
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSClearZNode) == 0x190);
#else
	static_assert(sizeof(BSClearZNode) == 0x150);
#endif

	/**
	 * A NiNode of the engine's. It adds no fields to NiNode.
	 */
	class __declspec(novtable) BSCombinedNode :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCombinedNode };
		static constexpr auto VTABLE{ VTABLE::BSCombinedNode };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSCombinedNode) == 0x180);
#else
	static_assert(sizeof(BSCombinedNode) == 0x140);
#endif

	/**
	 * A NiNode of the engine's.
	 */
	class __declspec(novtable) BSParticleSystemManager :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleSystemManager };
		static constexpr auto VTABLE{ VTABLE::BSParticleSystemManager };

		struct QueuedMasterParticleSystem;

		/**
		 * The game's particle system manager, which keeps the master particle systems as its children.
		 */
		[[nodiscard]] static BSParticleSystemManager* GetSingleton()
		{
			static REL::Relocation<BSParticleSystemManager**> singleton{ REL::RelocationID(1354247, 2704309) };  // VR: tested
			return *singleton;
		}

		/**
		 * The master particle system in child slot a_index, read under the manager's lock; null for a free slot and past
		 * the last one. Each system sits at its own index, so walk children.capacity() slots, not size().
		 */
		[[nodiscard]] NiAVObject* GetMasterParticleSystem(std::uint32_t a_index)
		{
			using func_t = decltype(&BSParticleSystemManager::GetMasterParticleSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(420620, 2276027) };  // VR: tested
			return func(this, a_index);
		}

		// members
		BSTArray<QueuedMasterParticleSystem*> addQueue;  // 140, VR 180
		std::uint64_t                         unk158;    // 158, VR 198
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSParticleSystemManager) == 0x1A0);
#else
	static_assert(sizeof(BSParticleSystemManager) == 0x160);
#endif

	/**
	 * A NiNode of the engine's.
	 */
	class __declspec(novtable) NiBSPNode :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSPNode };
		static constexpr auto VTABLE{ VTABLE::NiBSPNode };

		// members
		NiPlane modelPlane;  // 140, VR 180
		NiPlane worldPlane;  // 150, VR 190
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiBSPNode) == 0x1A0);
#else
	static_assert(sizeof(NiBSPNode) == 0x160);
#endif

	/**
	 * A NiNode of the engine's.
	 */
	class __declspec(novtable) BSFaceGenNiNode :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenNiNode };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenNiNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSFaceGenNiNode };

		/**
		 * Updates the face's animation data and, when that changed something, the morphs of the shapes below. The node's update
		 * calls it.
		 */
		void UpdateMorphing(NiUpdateData& a_data)
		{
			using func_t = decltype(&BSFaceGenNiNode::UpdateMorphing);
			static REL::Relocation<func_t> func{ REL::RelocationID(317245, 2209487) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Works the face's expression into the vertices of the head shapes; with a_force also when it didn't change.
		 */
		void UpdateAllChildrenMorphData(bool a_force)
		{
			using func_t = decltype(&BSFaceGenNiNode::UpdateAllChildrenMorphData);
			static REL::Relocation<func_t> func{ REL::RelocationID(213436, 2209481) };  // VR: checked
			return func(this, a_force);
		}

		// members
		NiMatrix3               baseRotation;          // 140 (VR 180)
		BSFaceGenAnimationData* faceGenAnimationData;  // 170
		float                   lastTime;              // 178
		std::uint16_t           faceGenFlags;          // 17C
		void*                   resourceEntry;         // 180 - a BSResource::EntryBase
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSFaceGenNiNode) == 0x1D0);
#else
	static_assert(sizeof(BSFaceGenNiNode) == 0x190);
#endif

	/**
	 * Particle systems that many places in the world share, one emitter each.
	 */
	class __declspec(novtable) BSMasterParticleSystem :
		public NiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMasterParticleSystem };
		static constexpr auto VTABLE{ VTABLE::BSMasterParticleSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMasterParticleSystem };

		// members
		BSTArray<NiPointer<NiAVObject>> emitterObjects;        // 140, VR 180
		BSTArray<NiParticles*>          childParticles;        // 158, VR 198
		std::uint32_t                   index;                 // 170, VR 1B0 - its slot in BSParticleSystemManager
		float                           masterTime;            // 174, VR 1B4
		std::uint16_t                   activeEmitterCount;    // 178, VR 1B8
		std::uint16_t                   maxEmitterCount;       // 17A, VR 1BA
		std::uint16_t                   maxParticlesPerFrame;  // 17C, VR 1BC
		bool                            destroyWhenNotInUse;   // 17E, VR 1BE
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMasterParticleSystem) == 0x1C0);
#else
	static_assert(sizeof(BSMasterParticleSystem) == 0x180);
#endif
}
#undef RUNTIME_DATA_CONTENT
