#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class NiAVObject;
	class NiTransform;
	class BSClothExtraData;

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclInstantiationUtil :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclInstantiationUtil };
		static constexpr auto VTABLE{ VTABLE::hclInstantiationUtil };

		// add
		virtual void Unk_04();                          // 04
		virtual void Unk_05();                          // 05
		virtual void AddDisplayBuffer();                // 06 - PDB: hclInstantiationUtil::addDisplayBuffer(uint,hclBuffer*)
		virtual void AddStaticBuffer();                 // 07 - PDB: hclInstantiationUtil::addStaticBuffer(uint,hclBuffer*)
		virtual void Unk_08();                          // 08
		virtual void Unk_09();                          // 09
		virtual void HandleBufferVerificationError();   // 0A - PDB: hclInstantiationUtil::handleBufferVerificationError(uint)
		virtual void HandleBufferInstantiationError();  // 0B - PDB: hclInstantiationUtil::handleBufferInstantiationError(uint)

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hclInstantiationUtil) == 0x20);

	namespace BSClothUtils
	{
		/**
		 * A hclInstantiationUtil of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BSInstantiationUtil :
			public hclInstantiationUtil  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSClothUtils__BSInstantiationUtil };
			static constexpr auto VTABLE{ VTABLE::BSClothUtils__BSInstantiationUtil };

			// members
			std::uint8_t unk20[0x48];  // 20
		};
		static_assert(sizeof(BSInstantiationUtil) == 0x68);

		/**
		 * Gives an object that has cloth data a copy of its own and makes its simulation. Null when it has none. The
		 * text isn't read.
		 */
		[[nodiscard]] inline BSClothExtraData* CreateClothFor3d(NiAVObject& a_object, const char* a_unused, const NiTransform& a_transform, NiAVObject* a_root)
		{
			using func_t = decltype(&CreateClothFor3d);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322043, 2278338) };  // VR: checked
			return func(a_object, a_unused, a_transform, a_root);
		}
	}
}
