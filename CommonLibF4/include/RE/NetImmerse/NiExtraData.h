#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiTCollection.h"

namespace RE
{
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

		// members
		std::uint8_t unk18[0x68];  // 18
	};
	static_assert(sizeof(BSClothExtraData) == 0x80);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFaceGenAnimationData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenAnimationData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenAnimationData };

		// members
		std::uint8_t unk18[0x2D0];  // 18
	};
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBoneLODExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneLODExtraData };
		static constexpr auto VTABLE{ VTABLE::BSBoneLODExtraData };

		// members
		std::uint8_t unk18[0x18];  // 18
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDismembermentExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDismembermentExtraData };
		static constexpr auto VTABLE{ VTABLE::BSDismembermentExtraData };

		// members
		std::uint8_t unk18[0x180];  // 18
	};
	static_assert(sizeof(BSDismembermentExtraData) == 0x198);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDismembermentLimbExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDismembermentLimbExtraData };
		static constexpr auto VTABLE{ VTABLE::BSDismembermentLimbExtraData };

		// members
		std::uint8_t unk18[0x8];  // 18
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiFloatsExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatsExtraData };
		static constexpr auto VTABLE{ VTABLE::NiFloatsExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1538752, 2209430) };  // VR: tested
			return func(this, a_geometry);
		}

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSFaceGenBaseMorphExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFaceGenModelExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenModelExtraData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenModelExtraData };

		// members
		std::uint8_t unk18[0x408];  // 18
	};
	static_assert(sizeof(BSFaceGenModelExtraData) == 0x420);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFurnitureMarkerNode :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFurnitureMarkerNode };
		static constexpr auto VTABLE{ VTABLE::BSFurnitureMarkerNode };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(BSFurnitureMarkerNode) == 0x30);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSInvMarker :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInvMarker };
		static constexpr auto VTABLE{ VTABLE::BSInvMarker };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSInvMarker) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNonUniformScaleExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNonUniformScaleExtraData };
		static constexpr auto VTABLE{ VTABLE::BSNonUniformScaleExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSNonUniformScaleExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSNonUniformScaleExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPackedCombinedGeomDataExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPackedCombinedGeomDataExtra };
		static constexpr auto VTABLE{ VTABLE::BSPackedCombinedGeomDataExtra };

		// members
		std::uint8_t unk18[0x98];  // 18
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPositionData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPositionData };
		static constexpr auto VTABLE{ VTABLE::BSPositionData };

		// members
		std::uint8_t unk18[0x20];  // 18
	};
	static_assert(sizeof(BSPositionData) == 0x38);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSegmentDataStorage :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSegmentDataStorage };
		static constexpr auto VTABLE{ VTABLE::BSSegmentDataStorage };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BSSegmentDataStorage) == 0x20);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSShaderMaterialExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderMaterialExtraData };
		static constexpr auto VTABLE{ VTABLE::BSShaderMaterialExtraData };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BSShaderMaterialExtraData) == 0x20);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSplatterExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSplatterExtraData };
		static constexpr auto VTABLE{ VTABLE::BSSplatterExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSSplatterExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTransformExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTransformExtra };
		static constexpr auto VTABLE{ VTABLE::BSTransformExtra };

		// members
		std::uint8_t unk18[0x48];  // 18
	};
	static_assert(sizeof(BSTransformExtra) == 0x60);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiIntegersExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiIntegersExtraData };
		static constexpr auto VTABLE{ VTABLE::NiIntegersExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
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
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiStringsExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStringsExtraData };
		static constexpr auto VTABLE{ VTABLE::NiStringsExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(NiStringsExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSwitchStringExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSwitchStringExtraData };
		static constexpr auto VTABLE{ VTABLE::NiSwitchStringExtraData };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(NiSwitchStringExtraData) == 0x30);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiVectorExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiVectorExtraData };
		static constexpr auto VTABLE{ VTABLE::NiVectorExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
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
		 * A NiExtraData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) ChildOrigin :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__ChildOrigin };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__ChildOrigin };

			// members
			std::uint8_t unk18[0x18];  // 18
		};
		static_assert(sizeof(ChildOrigin) == 0x30);
	}

	namespace BSConnectPoint
	{
		/**
		 * A NiExtraData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Children :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__Children };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__Children };

			// members
			std::uint8_t unk18[0x20];  // 18
		};
		static_assert(sizeof(Children) == 0x38);
	}

	namespace BSConnectPoint
	{
		/**
		 * A NiExtraData of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Parents :
			public NiExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSConnectPoint__Parents };
			static constexpr auto VTABLE{ VTABLE::BSConnectPoint__Parents };

			// members
			std::uint8_t unk18[0x18];  // 18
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1280152, 2196439) };  // VR: checked
			return func(a_skin, a_boneName);
		}
	}

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBehaviorGraphExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBehaviorGraphExtraData };
		static constexpr auto VTABLE{ VTABLE::BSBehaviorGraphExtraData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSBehaviorGraphExtraData) == 0x28);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSRetargetOnDeleteExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSRetargetOnDeleteExtraData };
		static constexpr auto VTABLE{ VTABLE::BGSRetargetOnDeleteExtraData };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BGSRetargetOnDeleteExtraData) == 0x20);

	/**
	 * A NiExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSAddonNodeSoundHandleExtra :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAddonNodeSoundHandleExtra };
		static constexpr auto VTABLE{ VTABLE::BGSAddonNodeSoundHandleExtra };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BGSAddonNodeSoundHandleExtra) == 0x20);
}
