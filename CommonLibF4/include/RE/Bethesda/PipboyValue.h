#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace Json
	{
		class Value;
	}

	class BSBinarySerializer;
	class PipboyObject;

	class __declspec(novtable) PipboyValue
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyValue };
		static constexpr auto VTABLE{ VTABLE::PipboyValue };

		enum SERIALIZATION_DATA_TYPE : std::uint8_t
		{
			kBool = 0x0,
			kInt8 = 0x1,
			kUint8 = 0x2,
			kInt32 = 0x3,
			kUint32 = 0x4,
			kFloat = 0x5,
			kString = 0x6,
			kArray = 0x7,
			kObject = 0x8,
		};

		// Gives the value the next ID of the game's, and marks it as changed.
		explicit PipboyValue(PipboyValue* a_parent)
		{
			ctor(a_parent);
		}

		virtual ~PipboyValue() = default;  // 00

		// add
		virtual void                    CleanDirtyToGame();                                                        // 01
		virtual void                    Serialize(Json::Value* a_json) = 0;                                        // 02
		virtual void                    SerializeChanges(BSBinarySerializer& a_serializer, bool a_fullSerialize);  // 03
		virtual SERIALIZATION_DATA_TYPE GetType() = 0;                                                             // 04

		F4_HEAP_REDEFINE_NEW(PipboyValue);

		// members
		std::uint32_t id;                  // 08
		bool          isDirtyGame;         // 0C
		bool          isDirtyToCompanion;  // 0D
		PipboyValue*  parentValue;         // 10

	private:
		PipboyValue* ctor(PipboyValue* a_parent)
		{
			using func_t = decltype(&PipboyValue::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(531562, 2225915) };  // VR: tested
			return func(this, a_parent);
		}
	};
	static_assert(sizeof(PipboyValue) == 0x18);

	namespace detail
	{
		// The game's vtable of a PipboyPrimitiveValue, for the types it has one for.
		template <class T>
		[[nodiscard]] consteval auto PipboyPrimitiveValueVTable()
		{
			if constexpr (std::is_same_v<T, bool>) {
				return RE::VTABLE::PipboyPrimitiveValue_bool_;
			} else if constexpr (std::is_same_v<T, std::int8_t>) {
				return RE::VTABLE::PipboyPrimitiveValue_char_;
			} else if constexpr (std::is_same_v<T, std::uint8_t>) {
				return RE::VTABLE::PipboyPrimitiveValue_unsignedchar_;
			} else if constexpr (std::is_same_v<T, std::int32_t>) {
				return RE::VTABLE::PipboyPrimitiveValue_int_;
			} else if constexpr (std::is_same_v<T, std::uint32_t>) {
				return RE::VTABLE::PipboyPrimitiveValue_unsignedint_;
			} else if constexpr (std::is_same_v<T, float>) {
				return RE::VTABLE::PipboyPrimitiveValue_float_;
			} else if constexpr (std::is_same_v<T, RE::BSFixedString>) {
				return RE::VTABLE::PipboyPrimitiveValue_BSFixedString_;
			} else if constexpr (std::is_same_v<T, RE::BSFixedStringCS>) {
				return RE::VTABLE::PipboyPrimitiveValue_BSFixedStringCS_;
			} else if constexpr (std::is_same_v<T, RE::BGSLocalizedString>) {
				return RE::VTABLE::PipboyPrimitiveValue_BGSLocalizedString_;
			} else {
				static_assert(std::is_same_v<T, RE::BSStringT<char>>, "the game has no PipboyPrimitiveValue of this type");
				return RE::VTABLE::PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol__;
			}
		}
	}

	// A bool, number or text of the Pip-Boy's data model.
	template <class T>
	class __declspec(novtable) PipboyPrimitiveValue :
		public PipboyValue  // 00
	{
	public:
		static constexpr auto VTABLE{ detail::PipboyPrimitiveValueVTable<T>() };

		explicit PipboyPrimitiveValue(T a_value, PipboyValue* a_parent = nullptr) :
			PipboyValue(a_parent), value(std::move(a_value))
		{
			stl::emplace_vtable(this);
		}

		virtual ~PipboyPrimitiveValue() = default;  // 00

		// override (PipboyValue)
		virtual void                    Serialize(Json::Value* a_json) override;                                            // 02
		virtual void                    SerializeChanges(BSBinarySerializer& a_serializer, bool a_fullSerialize) override;  // 03
		virtual SERIALIZATION_DATA_TYPE GetType() override;                                                                 // 04

		// members
		T value;  // 18
	};
	static_assert(sizeof(PipboyPrimitiveValue<bool>) == 0x20);
	static_assert(sizeof(PipboyPrimitiveValue<std::uint32_t>) == 0x20);

	class __declspec(novtable) PipboyArray :
		public PipboyValue  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyArray };
		static constexpr auto VTABLE{ VTABLE::PipboyArray };

		virtual ~PipboyArray();  // 00

		// override (PipboyValue)
		virtual void                    CleanDirtyToGame() override;                                                        // 01
		virtual void                    Serialize(Json::Value* a_json) override;                                            // 02
		virtual void                    SerializeChanges(BSBinarySerializer& a_serializer, bool a_fullSerialize) override;  // 03
		virtual SERIALIZATION_DATA_TYPE GetType() override;                                                                 // 04

		/**
		 * A new, empty array with a_parent as its parent, which it isn't added to. Delete it, or give it to a value that owns it.
		 */
		[[nodiscard]] static PipboyArray* Create(PipboyValue* a_parent = nullptr)
		{
			using func_t = PipboyArray* (*)(void*, PipboyValue*);
			static REL::Relocation<func_t> func{ REL::RelocationID(918953, 2225124) };  // VR: tested
			return func(RE::malloc(sizeof(PipboyArray)), a_parent);
		}

		/**
		 * Adds an element at the end. The array owns it: it has to be made with new.
		 */
		void AddElement(PipboyValue* a_element)
		{
			using func_t = decltype(&PipboyArray::AddElement);
			static REL::Relocation<func_t> func{ REL::RelocationID(1569008, 2225132) };  // VR: tested
			return func(this, a_element);
		}

		/**
		 * Adds an element before the one at a_index, as AddElement does at the end.
		 */
		void InsertElement(PipboyValue* a_element, std::uint32_t a_index)
		{
			using func_t = decltype(&PipboyArray::InsertElement);
			static REL::Relocation<func_t> func{ REL::RelocationID(1195840, 2225133) };  // VR: tested
			return func(this, a_element, a_index);
		}

		/**
		 * Makes an empty object, adds it at the end and returns it.
		 */
		PipboyObject* CreateObjectElement()
		{
			using func_t = decltype(&PipboyArray::CreateObjectElement);
			static REL::Relocation<func_t> func{ REL::RelocationID(475029, 2225291) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<PipboyValue*>  elements;           // 18
		BSTSet<std::uint32_t>   addedElementIDs;    // 30
		BSTArray<std::uint32_t> removedElementIDs;  // 60
		bool                    newlyCreated;       // 78
	};
	static_assert(sizeof(PipboyArray) == 0x80);

	class __declspec(novtable) PipboyObject :
		public PipboyValue
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyObject };
		static constexpr auto VTABLE{ VTABLE::PipboyObject };

		virtual ~PipboyObject();  // 00

		// override
		virtual void                    CleanDirtyToGame() override;                                                        // 01
		virtual void                    Serialize(Json::Value* a_json) override;                                            // 02
		virtual void                    SerializeChanges(BSBinarySerializer& a_serializer, bool a_fullSerialize) override;  // 03
		virtual SERIALIZATION_DATA_TYPE GetType() override;                                                                 // 04

		// The member of a name, null when there is none. T is what the caller knows it to be.
		template <class T = PipboyValue>
		[[nodiscard]] T* GetMember(const BSFixedString& a_name) const
		{
			const auto it = memberMap.find(a_name);
			return it != memberMap.end() ? static_cast<T*>(it->second) : nullptr;
		}

		// Adds a member, in place of the one that has its name. The object owns it: it has to be made with new.
		void AddMember(const BSFixedString& a_name, PipboyValue* a_member)
		{
			using func_t = decltype(&PipboyObject::AddMember);
			static REL::Relocation<func_t> func{ REL::RelocationID(1499797, 2225699) };  // VR: tested
			return func(this, a_name, a_member);
		}

		/**
		 * A new, empty object with a_parent as its parent, which it isn't added to. Delete it, or give it to a value that owns it.
		 */
		[[nodiscard]] static PipboyObject* Create(PipboyValue* a_parent = nullptr)
		{
			using func_t = PipboyObject* (*)(void*, PipboyValue*);
			static REL::Relocation<func_t> func{ REL::RelocationID(625100, 2225692) };  // VR: tested
			return func(RE::malloc(sizeof(PipboyObject)), a_parent);
		}

		/**
		 * Makes a member of a_value and adds it, in place of the one that has its name. The engine has this for these types;
		 * its function returns the new PipboyPrimitiveValue, which isn't handed on here.
		 */
		template <class T>
		void CreateMember(const BSFixedString& a_name, const T& a_value)
			requires(std::is_same_v<T, bool> || std::is_same_v<T, float> || std::is_same_v<T, std::uint32_t> || std::is_same_v<T, BSFixedStringCS>)
		{
			using func_t = void (*)(PipboyObject*, const BSFixedString&, const T&);
			if constexpr (std::is_same_v<T, bool>) {
				static REL::Relocation<func_t> func{ REL::RelocationID(1563865, 2225298) };  // VR: verified
				return func(this, a_name, a_value);
			} else if constexpr (std::is_same_v<T, float>) {
				static REL::Relocation<func_t> func{ REL::RelocationID(965774, 2225296) };  // VR: tested
				return func(this, a_name, a_value);
			} else if constexpr (std::is_same_v<T, std::uint32_t>) {
				static REL::Relocation<func_t> func{ REL::RelocationID(1324885, 2225295) };  // VR: tested
				return func(this, a_name, a_value);
			} else {
				static REL::Relocation<func_t> func{ REL::RelocationID(1045281, 2225297) };  // VR: tested
				return func(this, a_name, a_value);
			}
		}

		// members
		BSTHashMap<BSFixedString, PipboyValue*> memberMap;         // 18
		BSTSet<std::uint32_t>                   addedMemberIDs;    // 48
		BSTArray<std::uint32_t>                 removedMemberIDs;  // 78
		bool                                    newlyCreated;      // 90
	};
	static_assert(sizeof(PipboyObject) == 0x98);
}
