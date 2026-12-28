#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSShaderProperty.h"
#include "RE/Bethesda/BSVisit.h"
#include "RE/Bethesda/Main.h"

namespace RE
{
	class NiTexture;

	class NiAVObject;

	/**
	 * A TextureUpdateStage of the engine's.
	 */
	class __declspec(novtable) ProcessObjects :
		public TextureUpdateStage,               // 00
		public BSShaderProperty::ForEachVisitor  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjects };
		static constexpr auto VTABLE{ VTABLE::ProcessObjects };

		// add
		virtual BSContainer::ForEachResult operator()(NiTexture* a_texture);  // 01

		/**
		 * Works out how sharp the textures of an object and everything below it have to be: the stage's step for one object.
		 */
		BSVisit::BSVisitControl UpdateRec(NiAVObject* a_object)
		{
			using func_t = decltype(&ProcessObjects::UpdateRec);
			static REL::Relocation<func_t> func{ REL::RelocationID(145470, 2229528) };  // VR: checked
			return func(this, a_object);
		}

		// members
		NiAVObject*   player3D;              // 10
		NiAVObject*   player3D1stPerson;     // 18
		std::uint32_t wantedState;           // 20
		bool          degradeAll;            // 24
		bool          forceUpgrade;          // 25
		bool          noUpgrade;             // 26
		bool          calculateWantedState;  // 27
		std::uint32_t additionalDegrade;     // 28
	};
	static_assert(sizeof(ProcessObjects) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjects1 :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjects1 };
		static constexpr auto VTABLE{ VTABLE::ProcessObjects1 };
	};
	static_assert(sizeof(ProcessObjects1) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjects2 :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjects2 };
		static constexpr auto VTABLE{ VTABLE::ProcessObjects2 };
	};
	static_assert(sizeof(ProcessObjects2) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjects3 :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjects3 };
		static constexpr auto VTABLE{ VTABLE::ProcessObjects3 };
	};
	static_assert(sizeof(ProcessObjects3) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjects4 :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjects4 };
		static constexpr auto VTABLE{ VTABLE::ProcessObjects4 };
	};
	static_assert(sizeof(ProcessObjects4) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjectsDecals :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjectsDecals };
		static constexpr auto VTABLE{ VTABLE::ProcessObjectsDecals };
	};
	static_assert(sizeof(ProcessObjectsDecals) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjectsDetached :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjectsDetached };
		static constexpr auto VTABLE{ VTABLE::ProcessObjectsDetached };
	};
	static_assert(sizeof(ProcessObjectsDetached) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjectsGrass :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjectsGrass };
		static constexpr auto VTABLE{ VTABLE::ProcessObjectsGrass };
	};
	static_assert(sizeof(ProcessObjectsGrass) == 0x30);

	/**
	 * A ProcessObjects of the engine's. It adds no fields to ProcessObjects.
	 */
	class __declspec(novtable) ProcessObjectsLOD :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjectsLOD };
		static constexpr auto VTABLE{ VTABLE::ProcessObjectsLOD };
	};
	static_assert(sizeof(ProcessObjectsLOD) == 0x30);

	/**
	 * A job that changes the textures of a tree of objects.
	 */
	struct __declspec(novtable) ProcessObjectsLocal :
		public ProcessObjects  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessObjectsLocal };
		static constexpr auto VTABLE{ VTABLE::ProcessObjectsLocal };

		// override (ProcessObjects)
		BSContainer::ForEachResult operator()(NiTexture* a_texture) override;  // 01

		// members
		NiAVObject*  root;         // 30
		std::uint8_t unk38[0x18];  // 38 - the textures to change
		bool         undo;         // 50
		bool         wait;         // 51
	};
	static_assert(sizeof(ProcessObjectsLocal) == 0x58);
}
