#pragma once

#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class NiAVObject;

	/**
	 * A ray cast at what is drawn: it goes through the scene graph below a node and hits the triangles of the meshes, not
	 * their collision. The console's click on a reference uses it (Console::CalculateConsolePickRefs, UIUtils::PickScreen).
	 * It is slower than a physics ray and finds things that have no collision.
	 */
	class NiPick
	{
	public:
		/**
		 * One hit. The memory is the thread's scrap heap: use it on the thread that picked, and not after its NiPick is gone.
		 */
		class Record
		{
		public:
			// members
			NiPointer<NiAVObject> object;       // 00 - the mesh
			NiPoint3              position;     // 08 - in the world
			NiPoint3              unk14;        // 14
			float                 distance;     // 20 - from the ray's start
			std::uint8_t          unk24[0x2C];  // 24
		};
		static_assert(sizeof(Record) == 0x50);

		/**
		 * The hits. Only the first `count` entries are of the last pick: the array keeps the records of earlier ones to use again.
		 */
		class __declspec(novtable) Results :
			public NiTScrapArray<Record*>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::NiPick__Results };
			static constexpr auto VTABLE{ VTABLE::NiPick__Results };

			~Results() override;  // 00

			// members
			std::uint32_t count;  // 18
		};
		static_assert(sizeof(Results) == 0x20);

		/**
		 * An empty pick over triangles that returns every hit, the closest first. `root` has to be set before PickObjects.
		 * `a_capacity` is the room for hits it starts with and `a_growth` how much it adds when that is full: the engine passes 0 and 8.
		 */
		NiPick(std::uint32_t a_capacity = 0, std::uint32_t a_growth = 8) { ctor(a_capacity, a_growth); }

		NiPick(const NiPick&) = delete;
		NiPick& operator=(const NiPick&) = delete;

		~NiPick() { dtor(); }

		/**
		 * Finds what the ray from `a_origin` along `a_direction`, of length 1, hits below `root`. The ray has no end. Returns
		 * whether there is a hit. `a_append` keeps the hits of the pick before. The object's bounds are the drawn ones, so only call it
		 * on the thread that updates the scene.
		 */
		bool PickObjects(const NiPoint3& a_origin, const NiPoint3& a_direction, bool a_append = false)
		{
			using func_t = decltype(&NiPick::PickObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(980041, 2271377) };  // VR: checked
			return func(this, a_origin, a_direction, a_append);
		}

		// members
		std::uint32_t closestOnly;  // 00 - 0 every hit, 1 the closest
		std::uint32_t unsorted;     // 04 - 0 the closest first, 1 in the order they are found; with closestOnly 1 it stops at the first
		std::uint32_t triangles;    // 08 - 0 the objects' bounding spheres, 1 their triangles
		std::uint32_t unk0C;        // 0C
		bool          unk10;        // 10
		bool          skipHidden;   // 11 - leave out objects that are culled by the application (NiAVObject's flag 1)
		std::uint16_t unk12;        // 12
		std::uint32_t unk14;        // 14
		union
		{
			NiPointer<NiAVObject> root;  // 18 - where the search starts, for example Main::GetWorldRootNode
		};
		union
		{
			Results results;  // 20
		};
		std::uint64_t unk40;  // 40
		std::uint32_t unk48;  // 48
		std::uint32_t unk4C;  // 4C

	private:
		NiPick* ctor(std::uint32_t a_capacity, std::uint32_t a_growth)
		{
			using func_t = decltype(&NiPick::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(728374, 2271375) };  // VR: checked
			return func(this, a_capacity, a_growth);
		}

		void dtor()
		{
			using func_t = decltype(&NiPick::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(807690, 2271376) };  // VR: checked
			return func(this);
		}
	};
	static_assert(sizeof(NiPick) == 0x50);
}
