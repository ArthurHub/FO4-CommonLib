#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSQueuedResourceCollectionBase.h"
#include "RE/Bethesda/BSResource.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Entry.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSArtObject;
	class NiAVObject;
	class QueuedHead;
	class TESBoundObject;
	class TESForm;
	class TESObjectREFR;

	class NiNode;

	class TESModel;

	enum class ENUM_LOD_MULT
	{
		kNone = 0x0,
		kObjects = 0x1,
		kItems = 0x2,
		kActors = 0x3,
		kTrees = 0x4,
		kLandscape = 0x5,
		kDistantLOD = 0x6,
		kActorBodyPart = 0x7,
		kRenderedMenu = 0x8,
		kInvisible = 0x9,
		kSkyCell = 0xa,
	};

	struct BSModelDB
	{
	public:
		class QueuedHandles;
		struct DBTraits
		{
		public:
			using U_Type = NiPointer<NiNode>;

			// how large the database is: the loads its streamer holds, and the queues of its releases
			static constexpr std::uint32_t kMaxRequests = 4096;
			static constexpr std::uint32_t kReleaseBuckets = 512;

			struct ArgsType
			{
			public:
				// members
				REX::EnumSet<ENUM_LOD_MULT, std::int32_t> lodFadeMult;          // 00
				std::uint32_t                             loadLevel;            // 04
				std::uint8_t                              prepareAfterLoad: 1;  // 08:00
				std::uint8_t                              faceGenModel: 1;      // 08:01
				std::uint8_t                              useErrorMarker: 1;    // 08:02
				std::uint8_t                              performProcess: 1;    // 08:03
				std::uint8_t                              createFadeNode: 1;    // 08:04
				std::uint8_t                              loadTextures: 1;      // 08:05
			};
			static_assert(sizeof(ArgsType) == 0x0C);

			/**
			 * Loads the model in a_stream into a_result, outside the database and its cache: a node of the caller's own.
			 * a_name is for the processor, which a_args' performProcess calls and which writes a_typeOut. a_result keeps
			 * what it had when the stream holds no model. Clears the shader resource manager's tri-shape stream flags.
			 */
			static void Create(BSTSmartPointer<BSResource::Stream>& a_stream, const char* a_name, ArgsType& a_args, NiPointer<NiNode>& a_result, std::uint32_t& a_typeOut)
			{
				using func_t = decltype(&DBTraits::Create);
				static REL::Relocation<func_t> func{ REL::RelocationID(817372, 2275145) };  // VR: tested
				return func(a_stream, a_name, a_args, a_result, a_typeOut);
			}

			static BSResource::EntryDB<BSModelDB::DBTraits>* GetSingleton()
			{
				static REL::Relocation<BSResource::EntryDB<BSModelDB::DBTraits>**> singleton{ REL::RelocationID(45807, 2688962, 45807, 4796252) };  // VR: tested
				return *singleton;
			}
		};
		static_assert(std::is_empty_v<DBTraits>);

		// the lock of the streamer's order and the end of the database, as the four exes have them
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(offsetof(BSResource::EntryDB<DBTraits>, streamer.schedProtect) == 0x88400);
		static_assert(sizeof(BSResource::EntryDB<DBTraits>) == 0x8B600);
#else
		static_assert(offsetof(BSResource::EntryDB<DBTraits>, streamer.schedProtect) == 0x88600);
		static_assert(sizeof(BSResource::EntryDB<DBTraits>) == 0x8B800);
#endif

		/**
		 * Post-processes the models the database loads: DBTraits::Create calls the singleton's PostCreate for each model
		 * whose ArgsType has performProcess. The game's is TESModelDB's TESProcessor; a mod that sets its own should keep
		 * the one it replaces and call it.
		 */
		class BSModelProcessor :
			public BSTSingletonExplicit<BSModelProcessor>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSModelDB__BSModelProcessor };
			static constexpr auto VTABLE{ VTABLE::BSModelDB__BSModelProcessor };

			virtual ~BSModelProcessor() = default;  // 00

			// add
			virtual void PostCreate([[maybe_unused]] DBTraits::ArgsType& a_args, [[maybe_unused]] const char* a_filename, [[maybe_unused]] NiPointer<NiNode>& a_model, std::uint32_t& a_typeOut) { a_typeOut = 0; }  // 01

			[[nodiscard]] static BSModelProcessor* GetSingleton()
			{
				return *GetSingletonPtr();
			}

			/**
			 * Makes a_processor the one DBTraits::Create calls; returns the one it replaces.
			 */
			static BSModelProcessor* SetSingleton(BSModelProcessor* a_processor)
			{
				return std::exchange(*GetSingletonPtr(), a_processor);
			}

		private:
			static BSModelProcessor** GetSingletonPtr()
			{
				static REL::Relocation<BSModelProcessor**> singleton{ REL::RelocationID(684147, 2689142, 684147, 4796429) };  // VR: checked
				return singleton.get();
			}
		};
		static_assert(sizeof(BSModelProcessor) == 0x8);

		struct HandleListHead;

		static BSResource::ErrorCode Demand(
			const char*                                                                                                                                                                                               a_name,
			BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>& a_result,
			const DBTraits::ArgsType&                                                                                                                                                                                 a_args)
		{
			using func_t = BSResource::ErrorCode (*)(const char*, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>&, const DBTraits::ArgsType&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1066398, 2275153) };
			return func(a_name, a_result, a_args);
		}

		static BSResource::ErrorCode Demand(
			const char*               a_name,
			NiPointer<NiNode>*        a_result,
			const DBTraits::ArgsType& a_args)
		{
			using func_t = BSResource::ErrorCode (*)(const char*, NiPointer<NiNode>*, const DBTraits::ArgsType&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1225688, 2275154) };  // VR: tested
			return func(a_name, a_result, a_args);
		}

		/**
		 * Asks the model database for a model and returns at once: the handle is filled in when the file is there.
		 */
		[[nodiscard]] static BSResource::ErrorCode Request(const char* a_path, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>& a_handle, const DBTraits::ArgsType& a_args, std::uint32_t a_priority)
		{
			using func_t = decltype(&BSModelDB::Request);
			static REL::Relocation<func_t> func{ REL::RelocationID(202895, 2275152) };  // VR: checked
			return func(a_path, a_handle, a_args, a_priority);
		}
	};

	using ModelDBHandle = BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>;

	// The model handles a loaded reference or biped part holds, in a list of nodes the game allocates, ended by null.
	// Add puts a node after the first; Clear frees them from the first on. BIPOBJECT holds one at 0x38 by value.
	struct BSModelDB::HandleListHead
	{
	public:
		struct HandleList
		{
		public:
			// members
			ModelDBHandle handle;  // 00
			HandleList*   next;    // 08
		};
		static_assert(sizeof(HandleList) == 0x10);

		/**
		 * Releases each node's model handle and frees the nodes (the game's heap), from head on; head ends null.
		 */
		void Clear()
		{
			using func_t = decltype(&HandleListHead::Clear);
			static REL::Relocation<func_t> func{ REL::RelocationID(826837, 2201315) };  // VR: tested
			return func(this);
		}

		// members
		HandleList* head;  // 00
	};
	static_assert(sizeof(BSModelDB::HandleListHead) == 0x8);

	/**
	 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>.
	 */
	class __declspec(novtable) BSModelDB::QueuedHandles :
		public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSModelDB__QueuedHandles };
		static constexpr auto VTABLE{ VTABLE::BSModelDB__QueuedHandles };

		/**
		 * Asks for a model and keeps its handle with the others.
		 */
		[[nodiscard]] BSResource::ErrorCode AddRequest(const char* a_path, const DBTraits::ArgsType& a_args)
		{
			using func_t = decltype(&QueuedHandles::AddRequest);
			static REL::Relocation<func_t> func{ REL::RelocationID(1436314, 2275160) };  // VR: checked
			return func(this, a_path, a_args);
		}
	};
	static_assert(sizeof(BSModelDB::QueuedHandles) == 0xD0);

	namespace BGSCombinedCellGeometryDB::ModelDB
	{
		/**
		 * Adds a model file of a cell's combined geometry to what a_task loads. LoadTask does it for each of the cell's combined meshes and
		 * for its physics. A member of QueuedHandles in the engine: its header can't name the arguments' type.
		 */
		[[nodiscard]] inline BSResource::ErrorCode AddRequest(QueuedHandles* a_task, const char* a_path, const BSModelDB::DBTraits::ArgsType& a_args)
		{
			using func_t = decltype(&AddRequest);
			static REL::Relocation<func_t> func{ REL::VariantID(838348, 2199257, 0x342BA0) };  // VR: checked
			return func(a_task, a_path, a_args);
		}
	}

	namespace TESModelDB
	{
		/**
		 * A BSModelDB::QueuedHandles of the engine's. It adds no fields to BSModelDB::QueuedHandles.
		 */
		class __declspec(novtable) TESQueuedHandles :
			public BSModelDB::QueuedHandles  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TESModelDB__TESQueuedHandles };
			static constexpr auto VTABLE{ VTABLE::TESModelDB__TESQueuedHandles };

			/**
			 * Queues a form's model with its textures and material swap, to load in the background; the handles keep it loaded.
			 */
			void AddRequest(TESModel* a_model, const BSModelDB::DBTraits::ArgsType& a_args)
			{
				using func_t = decltype(&TESQueuedHandles::AddRequest);
				static REL::Relocation<func_t> func{ REL::RelocationID(1227170, 2192612) };  // VR: checked
				return func(this, a_model, a_args);
			}
		};
		static_assert(sizeof(TESQueuedHandles) == 0xD0);

		/**
		 * The game's BSModelDB::BSModelProcessor, the one BSModelProcessor::GetSingleton() gives. Its destructor (the
		 * base's) clears that singleton.
		 */
		class __declspec(novtable) TESProcessor :
			public BSModelDB::BSModelProcessor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TESModelDB____TESProcessor };
			static constexpr auto VTABLE{ VTABLE::TESModelDB____TESProcessor };

			~TESProcessor() override;  // 00
		};
		static_assert(sizeof(TESProcessor) == 0x8);

		/**
		* Whether the model database has a model of that path loaded.
		*/
		[[nodiscard]] inline bool ExistsIn(const char* a_path)
		{
			using func_t = decltype(&ExistsIn);
			static REL::Relocation<func_t> func{ REL::RelocationID(629469, 2192609) };  // VR: tested
			return func(a_path);
		}
	}

	namespace AnimationSystemUtils
	{
		/**
		 * A TESModelDB::TESQueuedHandles of the engine's.
		 */
		class __declspec(novtable) TESModelAndAnimationHandles :
			public TESModelDB::TESQueuedHandles  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::AnimationSystemUtils__TESModelAndAnimationHandles };
			static constexpr auto VTABLE{ VTABLE::AnimationSystemUtils__TESModelAndAnimationHandles };

			// members
			void* arg;       // D0 - for callback
			void* callback;  // D8
		};
		static_assert(sizeof(TESModelAndAnimationHandles) == 0xE0);
	}

	/**
	 * A BSQueuedResourceCollection of the engine's.
	 */
	class __declspec(novtable) BGSArtObjectCloneTask :
		public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSArtObjectCloneTask };
		static constexpr auto VTABLE{ VTABLE::BGSArtObjectCloneTask };

		// members
		BGSArtObject*         artObject;  // B8
		NiPointer<NiAVObject> clone;      // C0
		std::uint32_t         flags;      // C8
	};
	static_assert(sizeof(BGSArtObjectCloneTask) == 0xD0);

	/**
	 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>.
	 */
	class __declspec(novtable) BGSQueuedGrassModelHandles :
		public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedGrassModelHandles };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedGrassModelHandles };
	};
	static_assert(sizeof(BGSQueuedGrassModelHandles) == 0xD0);

	namespace nsInventory3DManager
	{
		/**
		 * A BSQueuedResourceCollection of the engine's.
		 */
		class __declspec(novtable) NewInventoryMenuItemLoadTask :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsInventory3DManager__NewInventoryMenuItemLoadTask };
			static constexpr auto VTABLE{ VTABLE::nsInventory3DManager__NewInventoryMenuItemLoadTask };

			// members
			std::uint64_t   unkB8;                     // B8
			void*           materialSwapMaterialTask;  // C0 - counted
			void*           materialSwapTextureTask;   // C8 - counted
			TESForm*        form;                      // D0
			TESBoundObject* object;                    // D8
			TESObjectREFR*  tempRef;                   // E0
			float           alpha;                     // E8
			std::uint32_t   uniqueID;                  // EC
			std::uint32_t   count;                     // F0
		};
		static_assert(sizeof(NewInventoryMenuItemLoadTask) == 0xF8);
	}

	namespace nsInventory3DManager
	{
		/**
		 * A nsInventory3DManager::NewInventoryMenuItemLoadTask of the engine's. It adds no fields to nsInventory3DManager::NewInventoryMenuItemLoadTask.
		 */
		class __declspec(novtable) WorkshopMenuItemLoadTask :
			public nsInventory3DManager::NewInventoryMenuItemLoadTask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsInventory3DManager__WorkshopMenuItemLoadTask };
			static constexpr auto VTABLE{ VTABLE::nsInventory3DManager__WorkshopMenuItemLoadTask };
		};
		static_assert(sizeof(WorkshopMenuItemLoadTask) == 0xF8);
	}

	/**
	 * A TESModelDB::TESQueuedHandles of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) QueuedModel :
		public TESModelDB::TESQueuedHandles  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedModel };
		static constexpr auto VTABLE{ VTABLE::QueuedModel };

		// add
		virtual void QueueModels();  // 16
		virtual void DoAttach();     // 17

		// members
		std::uint8_t unkD0[0x8];  // D0
	};
	static_assert(sizeof(QueuedModel) == 0xD8);

	/**
	 * A QueuedModel of the engine's.
	 */
	class __declspec(novtable) QueuedReference :
		public QueuedModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedReference };
		static constexpr auto VTABLE{ VTABLE::QueuedReference };

		// add
		virtual void Unk_18();                         // 18
		virtual void AttachDistant3D(NiNode* a_node);  // 19
		virtual void FinishAttach();                   // 1A
		virtual bool BackgroundClone();                // 1B - QueuedReference::BackgroundClone

		// members
		BSStaticStringT<260>  projectsToLoad[2];    // D8 - the animation projects of the reference
		ObjectRefHandle       ref;                  // 308
		NiPointer<NiAVObject> cloned3D;             // 310
		void*                 attachDistant3DTask;  // 318 - counted
		std::uint32_t         waitCount;            // 320 - 1 when made; the task's work is done when it reaches 0
		bool                  queuedAnimations;     // 324
		bool                  queuedSwapTextures;   // 325
	};
	static_assert(sizeof(QueuedReference) == 0x328);

	/**
	 * A QueuedReference of the engine's. It adds no fields to QueuedReference.
	 */
	class __declspec(novtable) QueuedActor :
		public QueuedReference  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedActor };
		static constexpr auto VTABLE{ VTABLE::QueuedActor };
	};
	static_assert(sizeof(QueuedActor) == 0x328);

	/**
	 * A QueuedModel of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) QueuedAnimationObject :
		public QueuedModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedAnimationObject };
		static constexpr auto VTABLE{ VTABLE::QueuedAnimationObject };

		// members
		std::uint8_t unkD8[0x8];  // D8
	};
	static_assert(sizeof(QueuedAnimationObject) == 0xE0);

	/**
	 * A QueuedActor of the engine's.
	 */
	class __declspec(novtable) QueuedCharacter :
		public QueuedActor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedCharacter };
		static constexpr auto VTABLE{ VTABLE::QueuedCharacter };

		// members
		NiPointer<QueuedHead> queuedHead;  // 328
	};
	static_assert(sizeof(QueuedCharacter) == 0x330);

	/**
	 * A QueuedCharacter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) QueuedPlayer :
		public QueuedCharacter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedPlayer };
		static constexpr auto VTABLE{ VTABLE::QueuedPlayer };

		// members
		std::uint8_t unk330[0x8];  // 330
	};
	static_assert(sizeof(QueuedPlayer) == 0x338);

	/**
	 * A QueuedReference of the engine's. It adds no fields to QueuedReference.
	 */
	class __declspec(novtable) QueuedTree :
		public QueuedReference  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedTree };
		static constexpr auto VTABLE{ VTABLE::QueuedTree };
	};
	static_assert(sizeof(QueuedTree) == 0x328);
}
