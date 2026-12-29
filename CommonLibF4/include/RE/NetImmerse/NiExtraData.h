#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTCollection.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class BSFaceGenModel;
	class BSFurnitureMarker;
	class BSShaderMaterial;

	class TESRace;
	class NiTransform;
	enum class SEX : std::uint32_t;

	class BSGeometrySegmentData;
	class NiAVObject;
	class NiNode;

	class BSFadeNode;
	class BSMergeInstancedTriShape;
	class BSTriShape;
	class BSGeometry;

	class hclBSWorld;

	namespace BSSkin
	{
		class Instance;
	}

	class __declspec(novtable) NiExtraData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiExtraData };
		static constexpr auto VTABLE{ VTABLE::NiExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiExtraData };

		NiExtraData() { stl::emplace_vtable(this); }

		explicit NiExtraData(const BSFixedString& a_name) :
			name(a_name)
		{
			stl::emplace_vtable(this);
		}

		// add
		bool KeepForExport() const  // 28
		{
			return REL::RelocateVirtual<decltype(&NiExtraData::KeepForExport)>(0x28, 0x2A, this);
		}

		bool KeepForExporterOnly() const  // 29
		{
			return REL::RelocateVirtual<decltype(&NiExtraData::KeepForExporterOnly)>(0x29, 0x2B, this);
		}

		bool IsStreamable() const  // 2A
		{
			return REL::RelocateVirtual<decltype(&NiExtraData::IsStreamable)>(0x2A, 0x2C, this);
		}

		bool IsCloneable() const  // 2B
		{
			return REL::RelocateVirtual<decltype(&NiExtraData::IsCloneable)>(0x2B, 0x2D, this);
		}

		[[nodiscard]] const BSFixedString& GetName() const noexcept { return name; }
		void                               SetName(const BSFixedString& a_name) { name = a_name; }

		/**
		 * A new NiExtraData with no name and no reference on it: the factory NiStream registers for the class.
		 */
		[[nodiscard]] static NiExtraData* CreateObject()
		{
			using func_t = decltype(&NiExtraData::CreateObject);
			static REL::Relocation<func_t> func{ REL::VariantID(460910, 2269904, 0x1C15930) };  // VR: tested
			return func();
		}

		// members
		BSFixedString name;  // 10
	};
	static_assert(sizeof(NiExtraData) == 0x18);

	class __declspec(novtable) NiBooleanExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBooleanExtraData };
		static constexpr auto VTABLE{ VTABLE::NiBooleanExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBooleanExtraData };

		NiBooleanExtraData() { stl::emplace_vtable(this); }

		NiBooleanExtraData(const BSFixedString& a_name, bool a_value) :
			NiExtraData(a_name), value(a_value)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] bool GetValue() const noexcept { return value; }
		void               SetValue(bool a_value) noexcept { value = a_value; }

		// members
		bool value{ false };  // 18
	};
	static_assert(sizeof(NiBooleanExtraData) == 0x20);

	class __declspec(novtable) NiIntegerExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiIntegerExtraData };
		static constexpr auto VTABLE{ VTABLE::NiIntegerExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiIntegerExtraData };

		NiIntegerExtraData() { stl::emplace_vtable(this); }

		NiIntegerExtraData(const BSFixedString& a_name, std::int32_t a_value) :
			NiExtraData(a_name), value(a_value)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] std::int32_t GetValue() const noexcept { return value; }
		void                       SetValue(std::int32_t a_value) noexcept { value = a_value; }

		// members
		std::int32_t value{ 0 };  // 18
	};
	static_assert(sizeof(NiIntegerExtraData) == 0x20);

	class __declspec(novtable) NiFloatExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatExtraData };
		static constexpr auto VTABLE{ VTABLE::NiFloatExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiFloatExtraData };

		NiFloatExtraData() { stl::emplace_vtable(this); }

		NiFloatExtraData(const BSFixedString& a_name, float a_value) :
			NiExtraData(a_name), value(a_value)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] float GetValue() const noexcept { return value; }
		void                SetValue(float a_value) noexcept { value = a_value; }

		// members
		float value{ 0.0F };  // 18
	};
	static_assert(sizeof(NiFloatExtraData) == 0x20);

	class __declspec(novtable) NiColorExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorExtraData };
		static constexpr auto VTABLE{ VTABLE::NiColorExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiColorExtraData };

		NiColorExtraData() { stl::emplace_vtable(this); }

		NiColorExtraData(const BSFixedString& a_name, const NiColorA& a_value) :
			NiExtraData(a_name), value(a_value)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] const NiColorA& GetValue() const noexcept { return value; }
		void                          SetValue(const NiColorA& a_value) noexcept { value = a_value; }

		// members
		NiColorA value;  // 18
	};
	static_assert(sizeof(NiColorExtraData) == 0x28);

	// Holds a buffer of the game's heap, which it frees with itself.
	class __declspec(novtable) NiBinaryExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBinaryExtraData };
		static constexpr auto VTABLE{ VTABLE::NiBinaryExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBinaryExtraData };

		NiBinaryExtraData() { stl::emplace_vtable(this); }

		explicit NiBinaryExtraData(const BSFixedString& a_name) :
			NiExtraData(a_name)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] std::span<const std::byte> GetValue() const noexcept { return { static_cast<const std::byte*>(value), size }; }

		/**
		 * Takes a_value, a buffer of NiMalloc's, and frees the one held before with NiFree: the destructor frees the
		 * buffer with NiFree and LoadBinary makes it with NiMalloc, so the object owns it.
		 */
		void SetValue(void* a_value, std::uint32_t a_size)
		{
			if (value && value != a_value) {
				NiFree(value);
			}
			value = a_value;
			size = a_size;
		}

		// members
		void*         value{ nullptr };  // 18
		std::uint32_t size{ 0 };         // 20
	};
	static_assert(sizeof(NiBinaryExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSClothExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSClothExtraData };
		static constexpr auto VTABLE{ VTABLE::BSClothExtraData };

		/**
		* Moves the cloth into a_world.
		*/
		void SetWorld(hclBSWorld* a_world)
		{
			using func_t = decltype(&BSClothExtraData::SetWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(19064, 2278307) };  // VR: tested
			return func(this, a_world);
		}

		/**
		 * Whether the cloth settles before it is simulated again after a pause of the simulation. 1.10.984 and later
		 * have it inlined.
		 */
		void SetSettleOnTransitionToSim(bool a_settle)
		{
			using func_t = decltype(&BSClothExtraData::SetSettleOnTransitionToSim);
			static REL::Relocation<func_t> func{ REL::RelocationID(638869, 0) };  // VR: checked
			return func(this, a_settle);
		}

		/**
		 * Makes the simulated cloths of the extra data for a_object's 3D, unless they are there: a_world is where it stands, a_skeleton the 3D
		 * whose bones move it. Whether there are any now.
		 */
		bool CreateInstance(NiAVObject& a_object, const NiTransform& a_world, NiAVObject* a_skeleton)
		{
			using func_t = decltype(&BSClothExtraData::CreateInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1470471, 2278305) };  // VR: tested
			return func(this, a_object, a_world, a_skeleton);
		}

		// members
		std::uint8_t unk18[0x68];  // 18
	};
	static_assert(sizeof(BSClothExtraData) == 0x80);

	/**
	 * What moves a face: 54 morph weights from 0 to 1, made each frame of the emotion's and the speech's. HighProcessData and the head
	 * node (BSFaceGenNiNode::faceGenAnimationData) hold it.
	 */
	class __declspec(novtable) BSFaceGenAnimationData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenAnimationData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenAnimationData };

		static constexpr std::size_t MORPH_COUNT = 54;

		enum class BLINK_STATE : std::uint32_t
		{
			kWaiting = 0,
			kClosing = 1,
			kOpening = 2,
			kLookingDown = 3,
			kDead = 4,
			kDying = 5
		};

		enum class LIP_SYNCH_STATE : std::uint32_t
		{
			kPlaying = 1,
			kEnding = 2,
			kNone = 3
		};

		/**
		 * Moves the face's expression, speech and blinking on by a_delta seconds, blinking only with a_blink. True when a morph
		 * changed. Takes the data's own lock.
		 */
		[[nodiscard]] bool Update(float a_delta, bool a_blink)
		{
			using func_t = decltype(&BSFaceGenAnimationData::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(3139, 2209139) };  // VR: tested
			return func(this, a_delta, a_blink);
		}

		/**
		 * Gives the face the look of the dead or takes it back: over time, or with a_instantly at once.
		 */
		void SetDead(bool a_dead, bool a_instantly)
		{
			using func_t = decltype(&BSFaceGenAnimationData::SetDead);
			static REL::Relocation<func_t> func{ REL::RelocationID(110770, 2209135) };  // VR: tested
			return func(this, a_dead, a_instantly);
		}

		/**
		 * Zeroes the speech's morphs when a_blend is 0; with another value it changes nothing.
		 */
		void ResetCurrentMorphs(float a_blend)
		{
			using func_t = decltype(&BSFaceGenAnimationData::ResetCurrentMorphs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1174798, 2209133) };  // VR: verified
			return func(this, a_blend);
		}

		/**
		 * How far the upper lids are down with the look of the eyes. It keeps a_amount times the game
		 * setting fLidsFollowingEyesScale, a negative number; the next Update applies it.
		 */
		void SetLidsFollowEyes(float a_amount)
		{
			using func_t = decltype(&BSFaceGenAnimationData::SetLidsFollowEyes);
			static REL::Relocation<func_t> func{ REL::VariantID(269877, 2209138, 0x656D30) };  // VR: tested
			return func(this, a_amount);
		}

		// members
		float                                        currentMorphs[MORPH_COUNT];  // 018 - what the head shows: the greater of the two below
		float                                        speechMorphs[MORPH_COUNT];   // 0F0 - from the lip file; the engine leaves them alone while nobody speaks
		float                                        emotionMorphs[MORPH_COUNT];  // 1C8 - of the face archetype, written each frame
		float                                        speechTime;                  // 2A0 - how far the lip file is, in seconds
		std::uint32_t                                emotionInstance;             // 2A4 - FaceEmotionalIdles::InstanceData
		REX::EnumSet<BLINK_STATE, std::uint32_t>     blinkState;                  // 2A8
		float                                        blinkTimer;                  // 2AC - until the state changes, in seconds
		float                                        lidsFollowEyes;              // 2B0 - scaled, see SetLidsFollowEyes
		BSSpinLock                                   lock;                        // 2B4 - of the morphs; Update takes it
		void*                                        lipSynchEntry;               // 2C0 - BSResource::Entry<LipSynchAnim*>*
		BSSoundHandle                                speechSound;                 // 2C8
		BSFixedString                                archetype;                   // 2D0 - the emotion, "AnimFaceArchetypeNeutral" and the like
		bool                                         morphsChanged;               // 2D8 - what Update gives back
		bool                                         forceUpdate;                 // 2D9
		bool                                         unk2DA;                      // 2DA
		bool                                         isDead;                      // 2DB - see SetDead
		std::uint32_t                                sex;                         // 2DC - as the head node's faceGenFlags have it (2000)
		REX::EnumSet<LIP_SYNCH_STATE, std::uint32_t> lipSynchState;               // 2E0
	};
	static_assert(offsetof(BSFaceGenAnimationData, emotionMorphs) == 0x1C8);
	static_assert(offsetof(BSFaceGenAnimationData, lock) == 0x2B4);
	static_assert(offsetof(BSFaceGenAnimationData, isDead) == 0x2DB);
	static_assert(sizeof(BSFaceGenAnimationData) == 0x2E8);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTextKeyExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTextKeyExtraData };
		static constexpr auto VTABLE{ VTABLE::NiTextKeyExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTextKeyExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(NiTextKeyExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSBoneLODExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneLODExtraData };
		static constexpr auto VTABLE{ VTABLE::BSBoneLODExtraData };

		struct BoneLOD
		{
		public:
			// members
			std::uint32_t distance;  // 00
			BSFixedString boneName;  // 08
		};
		static_assert(sizeof(BoneLOD) == 0x10);

		// members
		BSTArray<BoneLOD> bones;  // 18
	};
	static_assert(sizeof(BSBoneLODExtraData) == 0x30);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBoneMap :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneMap };
		static constexpr auto VTABLE{ VTABLE::BSBoneMap };

		// members
		std::uint8_t unk18[0x30];  // 18
	};
	static_assert(sizeof(BSBoneMap) == 0x48);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSDismembermentExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDismembermentExtraData };
		static constexpr auto VTABLE{ VTABLE::BSDismembermentExtraData };

		// members
		BSTArray<NiPointer<NiAVObject>> limbObjects[16];  // 18 - what each limb was cut into
	};
	static_assert(sizeof(BSDismembermentExtraData) == 0x198);

	/**
	 * On each piece a cut body is made of: which limb it belongs to and which part of the cut it is.
	 */
	class __declspec(novtable) BSDismembermentLimbExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDismembermentLimbExtraData };
		static constexpr auto VTABLE{ VTABLE::BSDismembermentLimbExtraData };

		// members
		std::int32_t  limb;          // 18 - a BGSBodyPartDefs::LIMB_ENUM
		std::uint32_t geometryType;  // 1C
	};
	static_assert(sizeof(BSDismembermentLimbExtraData) == 0x20);

	/**
	 * The vertex positions a BSTriShape was loaded with, kept on it as the extra data "DynPosData" until
	 * BSGraphics::Utility::ConvertBSTriShapeToBSDynamicTriShape copies them into a dynamic shape and removes it.
	 */
	class __declspec(novtable) BSDynPosData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDynPosData };
		static constexpr auto VTABLE{ VTABLE::BSDynPosData };

		// members
		void* positions;  // 18 - 12 bytes a vertex (three floats)
	};
	static_assert(sizeof(BSDynPosData) == 0x20);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) NiFloatsExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatsExtraData };
		static constexpr auto VTABLE{ VTABLE::NiFloatsExtraData };

		// members
		std::uint32_t size;  // 18
		float*        data;  // 20
	};
	static_assert(sizeof(NiFloatsExtraData) == 0x28);

	/**
	 * A NiFloatsExtraData of the engine's. It adds no fields to NiFloatsExtraData.
	 */
	class __declspec(novtable) BSEyeCenterExtraData :
		public NiFloatsExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEyeCenterExtraData };
		static constexpr auto VTABLE{ VTABLE::BSEyeCenterExtraData };
	};
	static_assert(sizeof(BSEyeCenterExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSFaceGenBaseMorphExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenBaseMorphExtraData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenBaseMorphExtraData };

		/**
		 * Constructs in place the base-morph copy of a_geometry's vertices, the extra data face morphs start from; returns
		 * this. The memory (0x28 bytes, MemoryManager) is the caller's.
		 */
		BSFaceGenBaseMorphExtraData* ctor(BSGeometry* a_geometry)
		{
			using func_t = decltype(&BSFaceGenBaseMorphExtraData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1538752, 2209430) };  // VR: verified
			return func(this, a_geometry);
		}

		// members
		NiPoint3*     vertexData;        // 18
		std::uint32_t modelVertexCount;  // 20
		std::uint32_t vertexCount;       // 24 - 0 where the shape isn't a BSDynamicTriShape
	};
	static_assert(sizeof(BSFaceGenBaseMorphExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSFaceGenModelExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenModelExtraData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenModelExtraData };

		// members
		NiPointer<BSFaceGenModel> model;           // 18
		BSFixedString             boneNames[128];  // 20
	};
	static_assert(sizeof(BSFaceGenModelExtraData) == 0x420);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSFurnitureMarkerNode :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFurnitureMarkerNode };
		static constexpr auto VTABLE{ VTABLE::BSFurnitureMarkerNode };

		// members
		BSTArray<BSFurnitureMarker> markers;  // 18
	};
	static_assert(sizeof(BSFurnitureMarkerNode) == 0x30);

	/**
	 * How the inventory shows the model: turned and zoomed.
	 */
	class __declspec(novtable) BSInvMarker :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInvMarker };
		static constexpr auto VTABLE{ VTABLE::BSInvMarker };

		// members
		float         zoom;       // 18
		std::uint16_t rotationX;  // 1C - in thousandths of a radian
		std::uint16_t rotationY;  // 1E
		std::uint16_t rotationZ;  // 20
	};
	static_assert(sizeof(BSInvMarker) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSNonUniformScaleExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNonUniformScaleExtraData };
		static constexpr auto VTABLE{ VTABLE::BSNonUniformScaleExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSNonUniformScaleExtraData };

		// members
		NiPoint3 scale;  // 18
	};
	static_assert(sizeof(BSNonUniformScaleExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSPackedCombinedGeomDataExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPackedCombinedGeomDataExtra };
		static constexpr auto VTABLE{ VTABLE::BSPackedCombinedGeomDataExtra };

		/**
		 * One copy of an object in a combined mesh, in the cell's world space.
		 */
		struct Placement
		{
		public:
			// members
			NiTransform   transform;           // 00
			NiBound       bound;               // 40
			float         grayscaleToPalette;  // 50
			std::uint32_t pad54[3];            // 54
		};
		static_assert(sizeof(Placement) == 0x60);

		/**
		 * One source shape of a combined mesh: its triangles at up to three levels of detail, and where its copies stand.
		 */
		struct ObjectData
		{
		public:
			// members
			BSTAlignedArray<Placement>* placements;     // 00
			std::uint32_t               triangles[3];   // 08 - per level
			std::uint32_t               firstIndex[3];  // 14 - per level, in the source shape's indices
			std::uint32_t               vertices;       // 20
			std::uint32_t               pad24;          // 24
		};
		static_assert(sizeof(ObjectData) == 0x28);

		/**
		 * The name this extra data has on a shape. The builders take it off the shape they make.
		 */
		[[nodiscard]] static const BSFixedString& GetExtraDataName()
		{
			static REL::Relocation<BSFixedString*> name{ REL::RelocationID(1145300, 2712853) };  // VR: checked
			return *name;
		}

		[[nodiscard]] BSTArray<ObjectData>& GetObjects() noexcept { return REL::RelocateMember<BSTArray<ObjectData>>(this, 0x78); }

		// The counts of the whole mesh, every copy's vertices and triangles together.
		[[nodiscard]] std::uint32_t GetVertexCount() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, 0x98); }
		[[nodiscard]] std::uint32_t GetTriangleCount() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, 0x9C); }

		/**
		 * Gives a shape the triangles of every copy, each moved to its place: the copies of an object follow each other, with
		 * their own vertices, level by level. The place to learn which triangles are whose.
		 */
		void BuildTriShapeData(BSTriShape& a_shape, BSFadeNode* a_fadeNode)
		{
			using func_t = decltype(&BSPackedCombinedGeomDataExtra::BuildTriShapeData);
			static REL::Relocation<func_t> func{ REL::RelocationID(503821, 2318210) };  // VR: tested
			return func(this, a_shape, a_fadeNode);
		}

		/**
		 * Gives a shape the triangles of each object once and an instance record per copy and level of detail.
		 */
		void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape& a_shape, BSFadeNode* a_fadeNode)
		{
			using func_t = decltype(&BSPackedCombinedGeomDataExtra::BuildMergeInstancedTriShapeData);
			static REL::Relocation<func_t> func{ REL::RelocationID(657056, 2318211) };  // VR: tested
			return func(this, a_shape, a_fadeNode);
		}

		/**
		 * Which of the two builders the game uses: this one's instances for a mesh of 64 vertices and 96 triangles or more, when an
		 * object has more than one copy.
		 */
		[[nodiscard]] bool ShouldUseMergeInstancedTriShape() const
		{
			using func_t = decltype(&BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancedTriShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(982241, 2318213) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t  unk18[0x60];           // 18
		std::uint8_t  unk78[0x18];           // 78 - an array of 0x20 bytes for each shape
		std::uint64_t vertexDesc;            // 90
		std::uint32_t totalVerts;            // 98
		std::uint32_t totalPrims;            // 9C
		float         extraLeafAnimData[2];  // A0
		bool          ownShapeData;          // A8
	};
	static_assert(sizeof(BSPackedCombinedGeomDataExtra) == 0xB0);

	/**
	 * A BSPackedCombinedGeomDataExtra of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPackedCombinedSharedGeomDataExtra :
		public BSPackedCombinedGeomDataExtra  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPackedCombinedSharedGeomDataExtra };
		static constexpr auto VTABLE{ VTABLE::BSPackedCombinedSharedGeomDataExtra };

		// members
		std::uint8_t unkB0[0x8];  // B0
	};
	static_assert(sizeof(BSPackedCombinedSharedGeomDataExtra) == 0xB8);

	/**
	 * A copy of a mesh's positions and triangles in main memory, for the code that has to read them.
	 */
	class __declspec(novtable) BSPositionData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPositionData };
		static constexpr auto VTABLE{ VTABLE::BSPositionData };

		/**
		 * Where the position is in a vertex and how it is stored. Its fields are not mapped.
		 */
		struct VertexDescInfo;

		/**
		 * Makes the data from a shape's vertices and indices; a_copySkin takes the bone weights too.
		 */
		[[nodiscard]] static BSPositionData* CreateFromVertexIndexData(const void* a_vertices, const std::uint16_t* a_indices, std::uint32_t a_vertexCount, std::uint32_t a_indexCount, const VertexDescInfo& a_desc, bool a_copySkin)
		{
			using func_t = decltype(&BSPositionData::CreateFromVertexIndexData);
			static REL::Relocation<func_t> func{ REL::RelocationID(396524, 2270283) };  // VR: tested
			return func(a_vertices, a_indices, a_vertexCount, a_indexCount, a_desc, a_copySkin);
		}

		// members
		std::uint16_t* data;              // 18 - half floats: the positions, the normals, then the indices
		std::uint16_t* skinningData;      // 20
		std::uint32_t  dataSize;          // 28 - in 16-bit values
		std::uint32_t  skinningDataSize;  // 2C
		std::uint32_t  dataRefCount;      // 30 - the users of the data, not of this object
	};
	static_assert(sizeof(BSPositionData) == 0x38);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSSegmentDataStorage :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSegmentDataStorage };
		static constexpr auto VTABLE{ VTABLE::BSSegmentDataStorage };

		// members
		BSGeometrySegmentData* segmentData;  // 18
	};
	static_assert(sizeof(BSSegmentDataStorage) == 0x20);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSShaderMaterialExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderMaterialExtraData };
		static constexpr auto VTABLE{ VTABLE::BSShaderMaterialExtraData };

		// members
		BSShaderMaterial* material;  // 18 - owned
	};
	static_assert(sizeof(BSShaderMaterialExtraData) == 0x20);

	/**
	 * On the root of the blood on the screen that one hit made.
	 */
	class __declspec(novtable) BSSplatterExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSplatterExtraData };
		static constexpr auto VTABLE{ VTABLE::BSSplatterExtraData };

		struct SplatterData
		{
		public:
			// members
			float         elapsed;   // 00
			float         duration;  // 04
			float         alpha;     // 08
			std::uint32_t count;     // 0C
		};
		static_assert(sizeof(SplatterData) == 0x10);

		// members
		SplatterData data;  // 18
	};
	static_assert(sizeof(BSSplatterExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSTransformExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTransformExtra };
		static constexpr auto VTABLE{ VTABLE::BSTransformExtra };

		// members
		std::uint64_t pad18;      // 18
		NiTransform   transform;  // 20
	};
	static_assert(sizeof(BSTransformExtra) == 0x60);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) NiIntegersExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiIntegersExtraData };
		static constexpr auto VTABLE{ VTABLE::NiIntegersExtraData };

		// members
		std::uint32_t size;  // 18
		std::int32_t* data;  // 20
	};
	static_assert(sizeof(NiIntegersExtraData) == 0x28);

	/**
	 * A NiIntegersExtraData of the engine's. It adds no fields to NiIntegersExtraData.
	 */
	class __declspec(novtable) BSWArray :
		public NiIntegersExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWArray };
		static constexpr auto VTABLE{ VTABLE::BSWArray };
	};
	static_assert(sizeof(BSWArray) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) NiStringsExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStringsExtraData };
		static constexpr auto VTABLE{ VTABLE::NiStringsExtraData };

		// members
		std::uint32_t size;  // 18
		char**        data;  // 20 - C strings the extra data owns
	};
	static_assert(sizeof(NiStringsExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) NiSwitchStringExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSwitchStringExtraData };
		static constexpr auto VTABLE{ VTABLE::NiSwitchStringExtraData };

		// members
		std::uint32_t stringCount;  // 18
		char**        strings;      // 20
		std::int32_t  index;        // 28
	};
	static_assert(sizeof(NiSwitchStringExtraData) == 0x30);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) NiVectorExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiVectorExtraData };
		static constexpr auto VTABLE{ VTABLE::NiVectorExtraData };

		// members
		float vector[4];  // 18
	};
	static_assert(sizeof(NiVectorExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. It adds no fields to NiExtraData.
	 */
	class __declspec(novtable) PArrayPoint :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PArrayPoint };
		static constexpr auto VTABLE{ VTABLE::PArrayPoint };
	};
	static_assert(sizeof(PArrayPoint) == 0x18);

	namespace BSConnectPoint
	{
		/**
		 * A place on a model where another one attaches: a weapon's P-Grip, a workshop piece's snap point.
		 */
		struct Parent :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			F4_HEAP_REDEFINE_NEW(Parent);

			// members
			BSFixedString parent;       // 08 - the node the place is relative to; empty: the root
			BSFixedString name;         // 10
			NiQuaternion  rotation;     // 18
			NiPoint3      translation;  // 28
			float         scale;        // 34
		};
		static_assert(sizeof(Parent) == 0x38);

		/**
		 * A NiExtraData of the engine's.
		 */
		class __declspec(novtable) ChildOrigin :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__ChildOrigin };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__ChildOrigin };

			// members
			bool          isBoneRef;  // 18 - origin isn't counted
			NiNode*       origin;     // 20
			std::uint32_t id;         // 28
			std::uint8_t  index;      // 2C
			bool          keptBones;  // 2D
		};
		static_assert(sizeof(ChildOrigin) == 0x30);

		using AttachCallback = void(NiAVObject* a_node, NiNode* a_parent);

		/**
		 * The node of a connect point (P-...) under a_root, made and placed when it isn't there; null for a point a_root's extra data
		 * doesn't have. a_attached may be null.
		 */
		[[nodiscard]] inline NiNode* FindOrCreateNode(NiNode* a_root, const BSFixedString& a_point, const char* a_name, NiNode* a_parent, AttachCallback* a_attached)
		{
			using func_t = decltype(&FindOrCreateNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(629285, 2277627) };  // VR: tested
			return func(a_root, a_point, a_name, a_parent, a_attached);
		}
	}

	namespace BSConnectPoint
	{
		/**
		 * A NiExtraData of the engine's.
		 */
		class __declspec(novtable) Children :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__Children };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__Children };

			// members
			BSTArray<BSFixedString> childNames;  // 18 - the connect points of the parent it can go to
			bool                    skinned;     // 30
		};
		static_assert(sizeof(Children) == 0x38);
	}

	namespace BSConnectPoint
	{
		/**
		 * A NiExtraData of the engine's.
		 */
		class __declspec(novtable) Parents :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__Parents };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__Parents };

			// members
			BSTArray<BSTSmartPointer<Parent>> points;  // 18 - the model's connect points
		};
		static_assert(sizeof(Parents) == 0x30);
	}

	namespace BSDismember
	{
		/**
		 * A NiExtraData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BSShaderDismembermentExtraData :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSDismember__BSShaderDismembermentExtraData };
			static constexpr auto VTABLE{ VTABLE::BSDismember__BSShaderDismembermentExtraData };

			// members
			std::uint8_t unk18[0x20];  // 18
		};
		static_assert(sizeof(BSShaderDismembermentExtraData) == 0x38);

		/**
		 * The index in a skin of a bone, or of its "<name>_skin" bone; -1 without one.
		 */
		[[nodiscard]] inline std::int32_t FindSkinnedBoneIndex(BSSkin::Instance* a_skin, const BSFixedString& a_boneName)
		{
			using func_t = decltype(&FindSkinnedBoneIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1280152, 2196439) };  // VR: tested
			return func(a_skin, a_boneName);
		}

		/**
		 * Gives a skinned shape a copy of its skin, bound to a_skeleton's bones by name (a_skeleton itself for one it doesn't
		 * find), and attaches it to a_skeleton.
		 */
		inline void AttachSkinPart(BSGeometry* a_geometry, NiNode* a_skeleton)
		{
			using func_t = decltype(&AttachSkinPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(275531, 2196672) };  // VR: tested
			return func(a_geometry, a_skeleton);
		}

		/**
		 * Where a bone is in the reference pose of a race's skeleton. False when the skeleton doesn't have it. No twin
		 * was found on 1.10.984 and later.
		 */
		[[nodiscard]] inline bool GetReferencePoseForBone(TESRace* a_race, const BSFixedString& a_bone, NiTransform& a_transform, SEX a_sex)
		{
			using func_t = decltype(&GetReferencePoseForBone);
			static REL::Relocation<func_t> func{ REL::RelocationID(376742, 0) };  // VR: checked
			return func(a_race, a_bone, a_transform, a_sex);
		}
	}

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BSBehaviorGraphExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBehaviorGraphExtraData };
		static constexpr auto VTABLE{ VTABLE::BSBehaviorGraphExtraData };

		// members
		BSFixedString behaviorGraphFile;     // 18
		bool          controlsBaseSkeleton;  // 20
	};
	static_assert(sizeof(BSBehaviorGraphExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BGSRetargetOnDeleteExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSRetargetOnDeleteExtraData };
		static constexpr auto VTABLE{ VTABLE::BGSRetargetOnDeleteExtraData };

		// members
		ObjectRefHandle ref;     // 18 - its animation graphs are retargeted when the extra data goes
		bool            active;  // 1C
	};
	static_assert(sizeof(BGSRetargetOnDeleteExtraData) == 0x20);

	/**
	 * A NiExtraData of the engine's.
	 */
	class __declspec(novtable) BGSAddonNodeSoundHandleExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAddonNodeSoundHandleExtra };
		static constexpr auto VTABLE{ VTABLE::BGSAddonNodeSoundHandleExtra };

		// members
		BSSoundHandle soundHandle;  // 18
	};
	static_assert(sizeof(BGSAddonNodeSoundHandleExtra) == 0x20);
}
