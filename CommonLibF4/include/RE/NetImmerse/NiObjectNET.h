#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiExtraData.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiStream;

	// An object's extra data. Each entry counts as a reference to it.
	class NiExtraDataContainer : public BSTArray<NiExtraData*>
	{
	public:
		void Add(NiExtraData* a_extra)
		{
			const BSAutoWriteLock locker{ lock };
			if (a_extra) {
				a_extra->IncRefCount();
				push_back(a_extra);
			}
		}

		[[nodiscard]] NiExtraData* FindExtra(const BSFixedString& a_key) const
		{
			const BSAutoReadLock locker{ lock };
			const auto           it = std::find_if(begin(), end(), [&](const NiExtraData* a_extra) { return a_extra && a_extra->name == a_key; });
			return it != end() ? *it : nullptr;
		}

		template <class T>
		[[nodiscard]] T* FindExtra(const BSFixedString& a_key) const
		{
			return static_cast<T*>(FindExtra(a_key));
		}

		// The place of the entry with that name, -1 without one.
		[[nodiscard]] std::int32_t FindIndex(const BSFixedString& a_key) const
		{
			using func_t = decltype(&NiExtraDataContainer::FindIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1017602, 2269897) };  // VR: checked
			return func(this, a_key);
		}

		[[nodiscard]] std::uint32_t GetSize() const
		{
			const BSAutoReadLock locker{ lock };
			return size();
		}

		// Whether there was one. The last entry takes its place.
		bool RemoveExtra(const BSFixedString& a_key)
		{
			using func_t = decltype(&NiExtraDataContainer::RemoveExtra);
			static REL::Relocation<func_t> func{ REL::VariantID(1097280, 2269898, 0x1C15EB0) };  // VR: checked
			return func(this, a_key);
		}

		/**
		 * RemoveExtra by place: releases the entry at a_index under the lock, and the last entry takes its place. False
		 * when there is no such entry.
		 */
		bool Remove(std::uint32_t a_index)
		{
			using func_t = decltype(&NiExtraDataContainer::Remove);
			static REL::Relocation<func_t> func{ REL::VariantID(1110989, 2269896, 0x1C15D90) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The engine's size check of the container, empty on every runtime: it changes nothing.
		 */
		void CheckLargeSize()
		{
			using func_t = decltype(&NiExtraDataContainer::CheckLargeSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1401312, 2721114) };  // VR: tested
			return func(this);
		}

		/**
		 * A new container (the game's heap) holding a clone (CreateClone under a_cloning) of each entry that is
		 * cloneable, under the read lock; null when none is. NiObjectNET's clone takes it as the clone's extra data.
		 */
		[[nodiscard]] NiExtraDataContainer* Clone(NiCloningProcess& a_cloning) const
		{
			using func_t = decltype(&NiExtraDataContainer::Clone);
			static REL::Relocation<func_t> func{ REL::RelocationID(965670, 2269894) };  // VR: tested
			return func(this, a_cloning);
		}

		/**
		 * Under both write locks, appends this container's entries to a_source, then releases every entry of
		 * a_source and empties it: this one keeps its own, a_source ends empty (NiObjectNET::MoveExtraDataFrom's merge).
		 */
		void MoveExtras(NiExtraDataContainer& a_source)
		{
			using func_t = decltype(&NiExtraDataContainer::MoveExtras);
			static REL::Relocation<func_t> func{ REL::RelocationID(1003786, 2269899) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Adds the next a_count objects of a mesh file's links as extra data, while the file loads.
		 */
		void LinkObject(NiStream& a_stream, std::uint32_t a_count)
		{
			using func_t = decltype(&NiExtraDataContainer::LinkObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(19042, 2269901) };  // VR: checked
			return func(this, a_stream, a_count);
		}

		// members
		mutable BSReadWriteLock lock;  // 18
	};
	static_assert(sizeof(NiExtraDataContainer) == 0x20);
	class NiTimeController;

	class __declspec(novtable) NiObjectNET :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiObjectNET };
		static constexpr auto VTABLE{ VTABLE::NiObjectNET };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiObjectNET };

		NiObjectNET();
		virtual ~NiObjectNET();  // NOLINT(modernize-use-override) 00

		F4_HEAP_REDEFINE_NEW(NiObjectNET);

		[[nodiscard]] std::string_view GetName() const { return name; }

		[[nodiscard]] NiExtraData* GetExtraData(BSFixedString a_key) const noexcept;

		template <class T>
		[[nodiscard]] T* GetExtraData(const BSFixedString& a_key) const noexcept
		{
			return static_cast<T*>(GetExtraData(a_key));
		}

		[[nodiscard]] bool          HasExtraData(const BSFixedString& a_key) const { return extra && extra->FindExtra(a_key); }
		[[nodiscard]] std::uint32_t GetExtraDataSize() const { return extra ? extra->GetSize() : 0; }

		void SetName(const BSFixedString& a_name)
		{
			using func_t = void (NiObjectNET::*)(const BSFixedString&);
			static REL::Relocation<func_t> func{ REL::RelocationID(493272, 2269918) };  // VR: tested
			return func(this, a_name);
		}

		// Adds a_extra under a_key, which becomes its name. False when it has another name already, or a_key is empty.
		bool AddExtraData(const BSFixedString& a_key, NiExtraData* a_extra)
		{
			using func_t = bool (NiObjectNET::*)(const BSFixedString&, NiExtraData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370670, 2269920) };  // VR: checked
			return func(this, a_key, a_extra);
		}

		// Adds a_extra under its own name; one without a name gets one made of its class and the number of entries.
		bool AddExtraData(NiExtraData* a_extra)
		{
			using func_t = bool (NiObjectNET::*)(NiExtraData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(573050, 2269921) };  // VR: checked
			return func(this, a_extra);
		}

		// Adds a_extra as it is. The object makes its container with the first one.
		bool InsertExtraData(NiExtraData* a_extra)
		{
			using func_t = decltype(&NiObjectNET::InsertExtraData);
			static REL::Relocation<func_t> func{ REL::RelocationID(956675, 2269929) };  // VR: checked
			return func(this, a_extra);
		}

		// Whether there was one with that name.
		bool RemoveExtraData(const BSFixedString& a_key)
		{
			using func_t = decltype(&NiObjectNET::RemoveExtraData);
			static REL::Relocation<func_t> func{ REL::RelocationID(904664, 2269923) };  // VR: checked
			return func(this, a_key);
		}

		/**
		 * The first controller in the chain whose class is a_rtti or derives from it, null when there is none.
		 */
		[[nodiscard]] NiTimeController* GetController(const NiRTTI* a_rtti) const
		{
			using func_t = decltype(&NiObjectNET::GetController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1036016, 2269930) };  // VR: tested
			return func(this, a_rtti);
		}

		/**
		 * Releases every extra data and frees the container; extra is null after.
		 */
		void RemoveAllExtraData()
		{
			using func_t = decltype(&NiObjectNET::RemoveAllExtraData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1250347, 2269924) };  // VR: tested
			return func(this);
		}

		/**
		 * With no extra data of its own, the object takes a_source's container whole. With some, the engine's merge
		 * copies the wrong way: the object keeps only its own and a_source's are released, lost. a_source has none after.
		 */
		void MoveExtraDataFrom(NiObjectNET& a_source)
		{
			using func_t = decltype(&NiObjectNET::MoveExtraDataFrom);
			static REL::Relocation<func_t> func{ REL::RelocationID(1554569, 2269933) };  // VR: tested
			return func(this, a_source);
		}

		// members
		BSFixedString               name{ "" };        // 10
		NiPointer<NiTimeController> controllers;       // 18
		NiExtraDataContainer*       extra{ nullptr };  // 20
	};
	static_assert(sizeof(NiObjectNET) == 0x28);
}
