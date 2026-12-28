#pragma once

#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiProperty.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	struct BSShaderProperty;

	class NiShadeProperty;
	class BSLeafAnimNode;
	class NiAVObject;
	class NiCloningProcess;

	class BSCombinedTriShape;
	class BSGeometrySegmentData;
	class BSMergeInstancedTriShape;
	class BSMultiIndexTriShape;

	namespace BSGraphics
	{
		struct IndexBuffer;
	}

	namespace BSSkin
	{
		class Instance;
	}

	class __declspec(novtable) BSGeometry :
		public NiAVObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGeometry };
		static constexpr auto VTABLE{ VTABLE::BSGeometry };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSGeometry };

		// Address Library ID of BSGeometry's UpdateWorldData (FO4VR 0x141C31C10).
		// See NiAVObject::VR_UpdateWorldDataSlot.
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID UpdateWorldDataID{ 551661, 2270409 };

		/// True when FO4VR's BSGeometry UpdateWorldData starts with the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x40, 0x53, 0x48, 0x83, 0xEC, 0x20 };
			return REL::code_matches(UpdateWorldDataID.address(), code);
		}

		BSGeometry();
		virtual ~BSGeometry();  // NOLINT(modernize-use-override) 00

		// add
		void UpdatePropertyControllers(NiUpdateData& a_data)  // 3A
		{
			REL::RelocateVirtual<decltype(&BSGeometry::UpdatePropertyControllers)>(0x3A, 0x3D, this, a_data);
		}

		BSGeometrySegmentData* GetSegmentData()  // 3B
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::GetSegmentData)>(0x3B, 0x3E, this);
		}

		void SetSegmentData(BSGeometrySegmentData* a_data)  // 3C
		{
			REL::RelocateVirtual<decltype(&BSGeometry::SetSegmentData)>(0x3C, 0x3F, this, a_data);
		}

		BSGraphics::IndexBuffer* GetCustomIndexBuffer()  // 3D
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::GetCustomIndexBuffer)>(0x3D, 0x40, this);
		}

		BSCombinedTriShape* IsBSCombinedTriShape()  // 3E
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::IsBSCombinedTriShape)>(0x3E, 0x41, this);
		}

		BSMergeInstancedTriShape* IsBSMergeInstancedTriShape()  // 3F
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::IsBSMergeInstancedTriShape)>(0x3F, 0x42, this);
		}

		BSMultiIndexTriShape* IsMultiIndexTriShape()  // 40
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::IsMultiIndexTriShape)>(0x40, 0x43, this);
		}

		std::uint32_t GetRenderableTris(std::uint32_t a_LODMode)  // 41
		{
			return REL::RelocateVirtual<decltype(&BSGeometry::GetRenderableTris)>(0x41, 0x44, this, a_LODMode);
		}

		/**
		 * The shape's vertex layout: its renderer data's when it has renderer data, else its own vertexDesc.
		 */
		[[nodiscard]] BSGraphics::VertexDesc GetVertexDesc() const
		{
			using func_t = std::uint64_t (*)(const BSGeometry*);
			static REL::Relocation<func_t> func{ REL::RelocationID(617238, 2270416) };  // VR: tested
			BSGraphics::VertexDesc         desc;
			desc.desc = func(this);
			return desc;
		}

		/**
		 * Sets the skin instance: a reference on the new one, the old one's dropped.
		 */
		void SetSkinInstance(BSSkin::Instance* a_skin)
		{
			using func_t = decltype(&BSGeometry::SetSkinInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(457872, 2270413) };  // VR: tested
			return func(this, a_skin);
		}

		/**
		 * Sets the renderer data and copies its vertex layout into vertexDesc, as the game's setter (1.10.163 444114,
		 * inlined on later runtimes) does. It takes no reference on a_data.
		 */
		void SetRendererData(BSGraphics::TriShape* a_data) noexcept
		{
			auto& data = GetRuntimeData();
			data.rendererData = a_data;
			if (a_data) {
				data.vertexDesc = a_data->vertexDesc;
			}
		}

		struct RUNTIME_DATA
		{
#define BSGEOMETRY_RUNTIME_DATA_CONTENT                                    \
	NiBound                     modelBound;    /* 120 (flat) / 160 (VR) */ \
	NiPointer<NiProperty>       properties[2]; /* 130 (flat) / 170 (VR) */ \
	NiPointer<BSSkin::Instance> skinInstance;  /* 140 (flat) / 180 (VR) */ \
	void*                       rendererData;  /* 148 (flat) / 188 (VR) */ \
	BSGraphics::VertexDesc      vertexDesc;    /* 150 (flat) / 190 (VR) */ \
	std::uint8_t                type;          /* 158 (flat) / 198 (VR) */ \
	bool                        registered;    /* 159 (flat) / 199 (VR) */
            BSGEOMETRY_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x40);

		[[nodiscard]] inline RUNTIME_DATA& GetRuntimeData() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x120, 0x160);
		}

		[[nodiscard]] inline const RUNTIME_DATA& GetRuntimeData() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x120, 0x160);
		}

		/**
		 * Puts a shader or an alpha property on the geometry, in the place of the one it had. 1.10.984 and later have
		 * it inlined.
		 */
		void AttachProperty(NiShadeProperty* a_property)
		{
			using func_t = decltype(&BSGeometry::AttachProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(940139, 0) };  // VR: checked
			return func(this, a_property);
		}

		/**
		 * The geometry's shader property, null without one. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] NiShadeProperty* QShaderProperty()
		{
			using func_t = decltype(&BSGeometry::QShaderProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(1286348, 0) };  // VR: checked
			return func(this);
		}

		/**
		 * Copies this geometry's members to its clone, as CreateClone does.
		 */
		void CopyMembers(BSGeometry* a_target, NiCloningProcess& a_cloning)
		{
			using func_t = decltype(&BSGeometry::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(343352, 2270391) };  // VR: checked
			return func(this, a_target, a_cloning);
		}

		// members
#if !defined(ENABLE_FALLOUT_VR)
		BSGEOMETRY_RUNTIME_DATA_CONTENT
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
		std::uint8_t pad120[0x40];  // 120
		BSGEOMETRY_RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSGeometry) == 0x160);
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
	static_assert(sizeof(BSGeometry) == 0x1A0);
#endif

	class __declspec(novtable) BSTriShape :
		public BSGeometry  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTriShape };
		static constexpr auto VTABLE{ VTABLE::BSTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSTriShape };

		BSTriShape();
		~BSTriShape() override;  // 00

		// override (BSGeometry)
		const NiRTTI* GetRTTI() const override  // 02
		{
			static REL::Relocation<const NiRTTI*> rtti{ BSTriShape::Ni_RTTI };
			return rtti.get();
		}

		BSTriShape* IsTriShape() override { return this; }  // 0A

		struct TRISHAPE_RUNTIME_DATA
		{
#define BSTRISHAPE_RUNTIME_DATA_CONTENT                     \
	std::uint32_t numTriangles; /* 160 (flat) / 1A0 (VR) */ \
	std::uint16_t numVertices;  /* 164 (flat) / 1A4 (VR) */
			BSTRISHAPE_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(TRISHAPE_RUNTIME_DATA) == 0x8);

		[[nodiscard]] inline TRISHAPE_RUNTIME_DATA& GetTriShapeRuntimeData() noexcept
		{
			return REL::RelocateMember<TRISHAPE_RUNTIME_DATA>(this, 0x160, 0x1A0);
		}

		[[nodiscard]] inline const TRISHAPE_RUNTIME_DATA& GetTriShapeRuntimeData() const noexcept
		{
			return REL::RelocateMember<TRISHAPE_RUNTIME_DATA>(this, 0x160, 0x1A0);
		}

		/**
		 * Copies the shape's own members to a clone of it: CreateClone's part for each class.
		 */
		void CopyMembers(BSTriShape* a_target, NiCloningProcess& a_cloning)
		{
			using func_t = decltype(&BSTriShape::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025408, 2270509) };  // VR: checked
			return func(this, a_target, a_cloning);
		}

		// members
		// Note: no VR pad needed here — the +0x40 gap is already absorbed by BSGeometry
		// being 0x40 larger in VR (0x1A0 vs 0x160), so BSTriShape members follow at
		// 0x1A0 in VR and 0x160 in flat with no additional padding in this class.
		BSTRISHAPE_RUNTIME_DATA_CONTENT
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSTriShape) == 0x170);
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
	static_assert(sizeof(BSTriShape) == 0x1B0);
#endif

	/**
	 * A shape whose vertices are kept on the CPU too (dynamicData), behind its lock.
	 */
	class __declspec(novtable) BSDynamicTriShape :
		public BSTriShape  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDynamicTriShape };
		static constexpr auto VTABLE{ VTABLE::BSDynamicTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSDynamicTriShape };

		/**
		 * Takes the shape's lock and returns dynamicData (dynamicDataSize bytes). UnlockDynamicData gives the lock back.
		 */
		[[nodiscard]] void* LockDynamicData()
		{
			using func_t = decltype(&BSDynamicTriShape::LockDynamicData);
			static REL::Relocation<func_t> func{ REL::RelocationID(899442, 2270749) };  // VR: tested
			return func(this);
		}

		/**
		 * LockDynamicData for reading: on FO4VR the two are the same code.
		 */
		[[nodiscard]] const void* LockDynamicDataForRead()
		{
			using func_t = decltype(&BSDynamicTriShape::LockDynamicDataForRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(633609, 2270750) };  // VR: tested
			return func(this);
		}

		void UnlockDynamicData()
		{
			using func_t = decltype(&BSDynamicTriShape::UnlockDynamicData);
			static REL::Relocation<func_t> func{ REL::RelocationID(367321, 2270751) };  // VR: tested
			return func(this);
		}

		struct DYNAMIC_RUNTIME_DATA
		{
#define BSDYNAMICTRISHAPE_RUNTIME_DATA_CONTENT                                                       \
	std::uint32_t                       dynamicDataSize; /* 170 (flat) / 1B0 (VR) */                 \
	std::uint32_t                       unk174;          /* 174 (flat) / 1B4 (VR) */                 \
	BSSpinLock                          lock;            /* 178 (flat) / 1B8 (VR) */                 \
	void*                               dynamicData;     /* 180 (flat) / 1C0 (VR) */                 \
	NiPointer<BSGeometrySegmentData>    segmentData;     /* 188 (flat) / 1C8 (VR): GetSegmentData */ \
	std::uint64_t                       unk190;          /* 190 (flat) / 1D0 (VR) */                 \
	std::uint32_t                       unk198;          /* 198 (flat) / 1D8 (VR) */                 \
	BSGraphics::DynamicTriShapeDrawData drawData;        /* 1A0 (flat) / 1E0 (VR): the buffer and this frame's offset. RETYPED: was unk1A0, unk1A8 */
			BSDYNAMICTRISHAPE_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(DYNAMIC_RUNTIME_DATA) == 0x40);

		[[nodiscard]] DYNAMIC_RUNTIME_DATA& GetDynamicRuntimeData() noexcept
		{
			return REL::RelocateMember<DYNAMIC_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

		[[nodiscard]] const DYNAMIC_RUNTIME_DATA& GetDynamicRuntimeData() const noexcept
		{
			return REL::RelocateMember<DYNAMIC_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

		/**
		 * Writes the positions of every vertex into dynamicData, under the shape's lock.
		 */
		void UpdateDynamicPositions(const NiPoint3* a_positions, bool a_computeBound)
		{
			using func_t = decltype(&BSDynamicTriShape::UpdateDynamicPositions);
			static REL::Relocation<func_t> func{ REL::RelocationID(446600, 2270753) };  // VR: checked
			return func(this, a_positions, a_computeBound);
		}

		/**
		 * UpdateDynamicPositions with a value of eye data a vertex, for shapes whose vertices have it. Either may be null.
		 */
		void UpdateDynamicPositionsEyeData(const NiPoint3* a_positions, const float* a_eyeData, bool a_computeBound)
		{
			using func_t = decltype(&BSDynamicTriShape::UpdateDynamicPositionsEyeData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1576815, 2270754) };  // VR: checked
			return func(this, a_positions, a_eyeData, a_computeBound);
		}

		/**
		 * Frees dynamicData and makes it anew with a_size bytes, uninitialized, with a new draw buffer.
		 */
		void SetDynamicDataSize(std::uint32_t a_size)
		{
			using func_t = decltype(&BSDynamicTriShape::SetDynamicDataSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(101430, 2270752) };  // VR: checked
			return func(this, a_size);
		}

		// members (none in the cross build, where BSGeometry declares none either)
#if !defined(FALLOUT_CROSS_VR)
		BSDYNAMICTRISHAPE_RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSDynamicTriShape) == 0x1B0);
#elif !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDynamicTriShape) == 0x1F0);
#endif

	/**
	 * A shape whose triangles are split into segments (segmentData), which can draw from its own index buffer.
	 */
	class __declspec(novtable) BSSubIndexTriShape :
		public BSTriShape  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSubIndexTriShape };
		static constexpr auto VTABLE{ VTABLE::BSSubIndexTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSSubIndexTriShape };

		/**
		 * Makes a shape as the game does: a_rendererData becomes its renderer data, and a segment table for
		 * a_numSegments segments of a_numTriangles triangles is made. Keep it in a NiPointer.
		 */
		[[nodiscard]] static BSSubIndexTriShape* Create(BSGraphics::TriShape* a_rendererData, std::uint64_t a_vertexDesc, std::uint16_t a_numVertices, std::uint32_t a_numTriangles, std::uint32_t a_numSegments)
		{
			auto* shape = static_cast<BSSubIndexTriShape*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x1D0 : 0x190));
			return shape ? shape->ctor(a_rendererData, a_vertexDesc, a_numVertices, a_numTriangles, a_numSegments) : nullptr;
		}

		struct SUBINDEX_RUNTIME_DATA
		{
#define BSSUBINDEXTRISHAPE_RUNTIME_DATA_CONTENT                                                           \
	NiPointer<BSGeometrySegmentData> segmentData;       /* 170 (flat) / 1B0 (VR): GetSegmentData */       \
	BSGraphics::IndexBuffer*         customIndexBuffer; /* 178 (flat) / 1B8 (VR): GetCustomIndexBuffer */ \
	std::uint32_t                    numCustomIndices;  /* 180 (flat) / 1C0 (VR) */                       \
	std::uint32_t                    unk184;            /* 184 (flat) / 1C4 (VR) */                       \
	std::uint64_t                    unk188;            /* 188 (flat) / 1C8 (VR) */
            BSSUBINDEXTRISHAPE_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(SUBINDEX_RUNTIME_DATA) == 0x20);

		[[nodiscard]] SUBINDEX_RUNTIME_DATA& GetSubIndexRuntimeData() noexcept
		{
			return REL::RelocateMember<SUBINDEX_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

		[[nodiscard]] const SUBINDEX_RUNTIME_DATA& GetSubIndexRuntimeData() const noexcept
		{
			return REL::RelocateMember<SUBINDEX_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

	private:
		BSSubIndexTriShape* ctor(BSGraphics::TriShape* a_rendererData, std::uint64_t a_vertexDesc, std::uint16_t a_numVertices, std::uint32_t a_numTriangles, std::uint32_t a_numSegments)
		{
			using func_t = decltype(&BSSubIndexTriShape::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1068780, 2275989) };  // VR: tested
			return func(this, a_rendererData, a_vertexDesc, a_numVertices, a_numTriangles, a_numSegments);
		}

	public:
		// members (none in the cross build, where BSGeometry declares none either)
#if !defined(FALLOUT_CROSS_VR)
		BSSUBINDEXTRISHAPE_RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSSubIndexTriShape) == 0x190);
#elif !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSubIndexTriShape) == 0x1D0);
#endif

	/**
	 * A BSTriShape of the engine's. It adds no fields to BSTriShape.
	 */
	class __declspec(novtable) BSInstanceTriShape :
		public BSTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInstanceTriShape };
		static constexpr auto VTABLE{ VTABLE::BSInstanceTriShape };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSInstanceTriShape) == 0x1B0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSInstanceTriShape) == 0x170);
#endif

	/**
	 * A BSInstanceTriShape of the engine's.
	 */
	class __declspec(novtable) BSMultiStreamInstanceTriShape :
		public BSInstanceTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiStreamInstanceTriShape };
		static constexpr auto VTABLE{ VTABLE::BSMultiStreamInstanceTriShape };

		struct InstanceGroup;  // in BSMultiBound.h

		/**
		 * A group of instances, as AddGroup takes it.
		 */
		struct GroupHeader
		{
		public:
			// members
			NiPoint3      center;             // 00
			NiPoint3      halfExtents;        // 0C
			std::uint32_t unk18;              // 18 - AddGroup doesn't read it
			std::uint32_t instanceCount;      // 1C
			std::uint32_t floatsPerInstance;  // 20
		};

		/**
		 * Adds a group of instances, and returns its index.
		 */
		[[nodiscard]] std::uint32_t AddGroup(const GroupHeader& a_header, const std::uint16_t* a_instances)
		{
			using func_t = decltype(&BSMultiStreamInstanceTriShape::AddGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(545341, 2275767) };  // VR: checked
			return func(this, a_header, a_instances);
		}

		/**
		 * Adds instances to the last group. Virtual on every version.
		 */
		void AddInstances(std::uint32_t a_count, const std::uint16_t* a_instances)
		{
			using func_t = decltype(&BSMultiStreamInstanceTriShape::AddInstances);
			static REL::Relocation<func_t> func{ REL::VariantID(572756, 2275764, 0x1D432C0) };  // VR: checked
			return func(this, a_count, a_instances);
		}

		/**
		 * Tests the shape's groups of instances against a_planes, six of them, and marks those that can be seen for the next draw. False
		 * when none can. A shape with a distance to fade at has the second plane moved there.
		 */
		[[nodiscard]] bool CullGroups(const NiPoint4* a_planes, const NiCamera* a_camera) const
		{
			using func_t = decltype(&BSMultiStreamInstanceTriShape::CullGroups);
			static REL::Relocation<func_t> func{ REL::VariantID(324948, 2275776, 0x1D44700) };  // VR: checked
			return func(this, a_planes, a_camera);
		}

		// members
#if !defined(FALLOUT_CROSS_VR)
		BSTArray<InstanceGroup*> groups;                         // 170, VR 1B0
		std::uint32_t            numTrianglesPerInstance;        // 188, VR 1C8
		std::uint32_t            maxInstancesPerGroup;           // 18C, VR 1CC
		float                    maxFar;                         // 190, VR 1D0 - a group further from the camera isn't drawn; 0: no limit
		std::uint16_t*           instanceDataBuffer;             // 198, VR 1D8 - the group that is being added
		std::uint32_t            currentGroupInstanceCount;      // 1A0, VR 1E0
		std::uint32_t            currentGroupFloatsPerInstance;  // 1A4, VR 1E4
		std::uint32_t            activeGroupCount;               // 1A8, VR 1E8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMultiStreamInstanceTriShape) == 0x1F0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSMultiStreamInstanceTriShape) == 0x1B0);
#endif

	/**
	 * A BSTriShape of the engine's.
	 */
	class __declspec(novtable) BSCombinedTriShape :
		public BSTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCombinedTriShape };
		static constexpr auto VTABLE{ VTABLE::BSCombinedTriShape };

		/**
		 * Where one of the shapes put together is.
		 */
		struct WorldData
		{
		public:
			// members
			NiTransform   localTransform;          // 00
			NiTransform   parentWorldTransform;    // 40
			NiTransform   previousWorldTransform;  // 80
			NiBound       localBound;              // C0
			NiBound       worldBound;              // D0
			const NiNode* parentNode;              // E0
			std::uint64_t padE8;                   // E8
		};
		static_assert(sizeof(WorldData) == 0xF0);

		// members
#if !defined(FALLOUT_CROSS_VR)
		void*                          textureFileNames[5];  // 170, VR 1B0 - counted lists: the diffuse, normal, specular, glow and lookup textures
		NiPointer<NiTexture>           textureArrays[5];     // 198, VR 1D8
		BSTArray<WorldData>            worldData;            // 1C0, VR 200
		void*                          combinedData;         // 1D8, VR 218
		void*                          dynamicData;          // 1E0, VR 220
		void*                          materialData;         // 1E8, VR 228
		void*                          localMaterialData;    // 1F0, VR 230
		std::uint32_t                  objectCount;          // 1F8, VR 238
		std::uint32_t                  materialSize;         // 1FC, VR 23C
		BSTArray<BSGraphics::Texture*> envMaps;              // 200, VR 240
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSCombinedTriShape) == 0x260);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSCombinedTriShape) == 0x220);
#endif

	/**
	 * A BSGeometry of the engine's.
	 */
	class __declspec(novtable) BSLines :
		public BSGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLines };
		static constexpr auto VTABLE{ VTABLE::BSLines };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint16_t lineCount;    // 160, VR 1A0
		std::uint16_t vertexCount;  // 162, VR 1A2
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLines) == 0x1B0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSLines) == 0x170);
#endif

	/**
	 * A BSLines of the engine's.
	 */
	class __declspec(novtable) BSDynamicLines :
		public BSLines  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDynamicLines };
		static constexpr auto VTABLE{ VTABLE::BSDynamicLines };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint32_t dynamicDataSize;  // 170, VR 1B0
		BSSpinLock    lock;             // 174, VR 1B4
		void*         dynamicData;      // 180, VR 1C0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDynamicLines) == 0x1D0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSDynamicLines) == 0x190);
#endif

	/**
	 * A BSTriShape of the engine's.
	 */
	class __declspec(novtable) BSMergeInstancedTriShape :
		public BSTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMergeInstancedTriShape };
		static constexpr auto VTABLE{ VTABLE::BSMergeInstancedTriShape };

		/**
		 * One copy of an object at one level of detail, as the vertex shader reads it. The position is relative to the shape's
		 * world position. Zero the scale to hide the copy; write whole records only, the buffer is a structured one.
		 */
		struct InstanceRecord
		{
		public:
			// members
			NiTransform   transform;           // 00
			float         grayscaleToPalette;  // 40
			std::uint32_t pad44[3];            // 44
		};
		static_assert(sizeof(InstanceRecord) == 0x50);

		struct INSTANCE_RUNTIME_DATA
		{
		public:
			// members
			BSGraphics::Buffer* shapeDataBuffer;     // 00 - an InstanceRecord a copy and level of detail
			BSGraphics::Buffer* shapeIdLookupTable;  // 08 - 16 bits a slot of trianglesPerSlot triangles: whose record it uses
			std::uint32_t       normalOffset;        // 10 - these in the vertex, 0 for none
			std::uint32_t       tangentOffset;       // 14
			std::uint32_t       texCoordOffset;      // 18
			std::uint32_t       colorOffset;         // 1C
			std::uint32_t       vertexSize;          // 20
			std::uint32_t       trianglesPerSlot;    // 24 - an object's triangles are padded to a multiple of it
			std::uint64_t       unk28;               // 28
			std::uint32_t       levelTriangles[3];   // 30 - padded, per level of detail
		};
		static_assert(sizeof(INSTANCE_RUNTIME_DATA) == 0x40);

		[[nodiscard]] INSTANCE_RUNTIME_DATA& GetInstanceRuntimeData() noexcept
		{
			return REL::RelocateMember<INSTANCE_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

		[[nodiscard]] const INSTANCE_RUNTIME_DATA& GetInstanceRuntimeData() const noexcept
		{
			return REL::RelocateMember<const INSTANCE_RUNTIME_DATA>(this, 0x170, 0x1B0);
		}

		// members
#if !defined(FALLOUT_CROSS_VR)
		INSTANCE_RUNTIME_DATA instanceData;  // 170, VR 1B0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMergeInstancedTriShape) == 0x1F0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSMergeInstancedTriShape) == 0x1B0);
#endif

	/**
	 * A BSTriShape of the engine's.
	 */
	class __declspec(novtable) BSMeshLODTriShape :
		public BSTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMeshLODTriShape };
		static constexpr auto VTABLE{ VTABLE::BSMeshLODTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMeshLODTriShape };

		/**
		 * How many triangles the shape draws at a LOD mode: the first a_mode levels together, or with bit 7 set that one level alone.
		 */
		[[nodiscard]] std::uint32_t GetNumPrimitivesAtLodMode(std::uint32_t a_mode)
		{
			using func_t = decltype(&BSMeshLODTriShape::GetNumPrimitivesAtLodMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(307173, 2319097) };  // VR: tested
			return func(this, a_mode);
		}

		/**
		 * The first index to draw: 0, or with bit 0x80 in a_mode the start of the level of detail its other bits name.
		 */
		[[nodiscard]] std::uint32_t GetStartIndex(std::uint32_t a_mode) const
		{
			using func_t = decltype(&BSMeshLODTriShape::GetStartIndex);
			static REL::Relocation<func_t> func{ REL::VariantID(759964, 2319094, 0x28F9920) };  // VR: tested
			return func(this, a_mode);
		}

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint32_t numPrimitives[3];  // 170, VR 1B0 - that each level of detail adds
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMeshLODTriShape) == 0x1C0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSMeshLODTriShape) == 0x180);
#endif

	/**
	 * A BSTriShape of the engine's.
	 */
	class __declspec(novtable) BSMultiIndexTriShape :
		public BSTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMultiIndexTriShape };
		static constexpr auto VTABLE{ VTABLE::BSMultiIndexTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSMultiIndexTriShape };

		// members
#if !defined(FALLOUT_CROSS_VR)
		BSGraphics::IndexBuffer*    altIndexBuffer;            // 170, VR 1B0
		std::uint32_t               altPrimCount;              // 178, VR 1B8
		float                       materialProjection[4][4];  // 17C, VR 1BC
		NiPointer<BSShaderProperty> additionalShaderProperty;  // 1C0, VR 200
		bool                        useAdditionalTriList;      // 1C8, VR 208
		NiColorA                    materialParams;            // 1CC, VR 20C
		float                       materialScale;             // 1DC, VR 21C
		float                       normalDampener;            // 1E0, VR 220
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSMultiIndexTriShape) == 0x230);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSMultiIndexTriShape) == 0x1F0);
#endif

	/**
	 * A BSGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSInstanceGroup :
		public BSGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInstanceGroup };
		static constexpr auto VTABLE{ VTABLE::BSInstanceGroup };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSTArray<BSGeometry*> geometries;            // VR 1A0
		bool                  landscape;             // VR 1B8
		std::uint8_t          pad1B9[7];             // VR 1B9
		std::uint8_t          instanceData[0x3840];  // VR 1C0
		std::uint32_t         visibleCount;          // VR 3A00
		std::uint8_t          pad3A04[0xC];          // VR 3A04
#elif !defined(ENABLE_FALLOUT_VR)
		BSTArray<BSGeometry*> geometries;            // 160
		bool                  landscape;             // 178
		std::uint8_t          pad179[7];             // 179
		std::uint8_t          instanceData[0x5460];  // 180
		std::uint32_t         visibleCount;          // 55E0
		std::uint8_t          pad55E4[0xC];          // 55E4
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSInstanceGroup) == 0x3A10);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSInstanceGroup) == 0x55F0);
#endif

	/**
	 * A BSMultiIndexTriShape of the engine's.
	 */
	class __declspec(novtable) BSLODMultiIndexTriShape :
		public BSMultiIndexTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLODMultiIndexTriShape };
		static constexpr auto VTABLE{ VTABLE::BSLODMultiIndexTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSLODMultiIndexTriShape };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint32_t lodPrimitives[3][2];  // 1F0, VR 230 - for each level of detail, of the index buffer and of the other one
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLODMultiIndexTriShape) == 0x250);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSLODMultiIndexTriShape) == 0x210);
#endif

	/**
	 * Puts many shapes together into one.
	 */
	class BSMeshCombiner
	{
	public:
		/**
		 * The shapes of one vertex description, for each level of detail. 0x60 bytes.
		 */
		struct DescEntry;

		/**
		 * Adds a shape, or a part of its triangles for one level of detail. a_leaves is the leaf animation it hangs
		 * under, a_index gets its place among the added ones; both may be null.
		 */
		void AddTriShape(BSTriShape* a_shape, bool a_preserveMarkers, std::uint16_t a_offset, std::uint32_t a_triangleCount, std::uint32_t a_lod, BSLeafAnimNode* a_leaves, std::uint32_t* a_index)
		{
			using func_t = decltype(&BSMeshCombiner::AddTriShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(797154, 2318102) };  // VR: checked
			return func(this, a_shape, a_preserveMarkers, a_offset, a_triangleCount, a_lod, a_leaves, a_index);
		}

		/**
		 * Makes the combined shape of everything that was added, and names it.
		 */
		[[nodiscard]] NiAVObject* DoCombine(const char* a_name)
		{
			using func_t = decltype(&BSMeshCombiner::DoCombine);
			static REL::Relocation<func_t> func{ REL::RelocationID(635091, 2318105) };  // VR: checked
			return func(this, a_name);
		}

		/**
		 * Whether two shapes are drawn alike, so that they can be combined. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] static bool MaterialsCompatible(BSTriShape* a_left, BSTriShape* a_right)
		{
			using func_t = decltype(&BSMeshCombiner::MaterialsCompatible);
			static REL::Relocation<func_t> func{ REL::RelocationID(1546307, 0) };  // VR: checked
			return func(a_left, a_right);
		}

		// members
		BSTArray<DescEntry>                 entries;        // 00
		BSTArray<NiPointer<BSLeafAnimNode>> leafAnimNodes;  // 18
		bool                                generateExtra;  // 30
	};
}

#undef BSGEOMETRY_RUNTIME_DATA_CONTENT
#undef BSTRISHAPE_RUNTIME_DATA_CONTENT
#undef BSDYNAMICTRISHAPE_RUNTIME_DATA_CONTENT
#undef BSSUBINDEXTRISHAPE_RUNTIME_DATA_CONTENT
