#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkFreeList.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkOstream;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkTypeManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTypeManager };
		static constexpr auto VTABLE{ VTABLE::hkTypeManager };

		/**
		 * A reflected type as a chain: a pointer, array or tuple of the type at `parent`, down to a terminal type. 0x18:
		 * the manager's free list hands out 0x18-byte types (its constructor, all four runtimes), and the code writes +10.
		 */
		struct Type
		{
		public:
			// the names asText prints for them: "!", "void", "byte", "real", "int", "cstring", "class ", "*", "[]", "{n}"
			enum class SubType : std::int32_t
			{
				kInvalid = 0,
				kVoid = 1,
				kByte = 2,
				kReal = 3,
				kInt = 4,
				kCString = 5,
				kClass = 6,
				kPointer = 7,
				kArray = 8,
				kTuple = 9
			};

			/**
			 * The type as text into a_result, which must be empty: the game constructs the string there.
			 */
			void AsString(hkStringPtr& a_result) const
			{
				using func_t = void (*)(const Type*, hkStringPtr*);
				static REL::Relocation<func_t> func{ REL::VariantID(933712, 2262145, 0x19B7F00) };  // VR: tested
				func(this, std::addressof(a_result));
			}

			/**
			 * Writes the type as text to a_stream.
			 */
			void AsText(hkOstream& a_stream) const
			{
				using func_t = void (Type::*)(hkOstream&) const;
				static REL::Relocation<func_t> func{ REL::VariantID(494854, 2262144, 0x19B7EF0) };  // VR: tested
				func(this, a_stream);
			}

			/**
			 * Writes a_type as text to a_stream (nothing for a null type).
			 */
			static void AsText(const Type* a_type, hkOstream& a_stream)
			{
				using func_t = void (*)(const Type*, hkOstream&);
				static REL::Relocation<func_t> func{ REL::RelocationID(919913, 2262147) };  // VR: tested
				func(a_type, a_stream);
			}

			/**
			 * The hash of the chain, never -1 (0x7AF1F32A in its place).
			 */
			[[nodiscard]] std::uint32_t CalcHash() const
			{
				using func_t = std::uint32_t (Type::*)() const;
				static REL::Relocation<func_t> func{ REL::RelocationID(1199914, 2262143) };  // VR: tested
				return func(this);
			}

			/**
			 * The raw hash of a_type's chain, which may be -1: subtypes and tuple sizes by value, a class node by its own
			 * address.
			 */
			[[nodiscard]] static std::uint32_t CalcHash(const Type* a_type)
			{
				using func_t = std::uint32_t (*)(const Type*);
				static REL::Relocation<func_t> func{ REL::RelocationID(1424287, 2262149) };  // VR: tested
				return func(a_type);
			}

			/**
			 * Whether a_other is the same type node: the same subtype and parent, and for a class the same name, for a tuple
			 * the same size. The parent and the name compare by address, not along the chain: two equal chains built from
			 * separate Types are not equal.
			 */
			[[nodiscard]] hkBool Equals(const Type& a_other) const
			{
				using func_t = hkBool (Type::*)(const Type&) const;
				static REL::Relocation<func_t> func{ REL::RelocationID(453471, 2262150) };  // VR: tested
				return func(this, a_other);
			}

			/**
			 * The last type of the chain: the one with no parent.
			 */
			[[nodiscard]] Type* FindTerminal()
			{
				using func_t = decltype(&Type::FindTerminal);
				static REL::Relocation<func_t> func{ REL::RelocationID(1292990, 2262140) };  // VR: tested
				return func(this);
			}

			// the tuple's size; -1 when it isn't a tuple
			[[nodiscard]] std::int32_t GetTupleSize() const
			{
				using func_t = decltype(&Type::GetTupleSize);
				static REL::Relocation<func_t> func{ REL::RelocationID(1026834, 2262141) };  // VR: tested
				return func(this);
			}

			// the class's name; nullptr when it isn't a class
			[[nodiscard]] const char* GetTypeName() const
			{
				using func_t = decltype(&Type::GetTypeName);
				static REL::Relocation<func_t> func{ REL::RelocationID(322208, 2262142) };  // VR: tested
				return func(this);
			}

			// members
			SubType subType;  // 00
			Type*   parent;   // 08
			union
			{
				const char*  name;  // a class's
				std::int32_t size;  // a tuple's
			} extra;                // 10
		};
		static_assert(sizeof(Type) == 0x18);

		// members
		Type*                     homogeneousClass;  // 10
		Type*                     builtInTypes[10];  // 18 - by SubType
		hkStringMap<Type*>        classes;           // 68 - by name; the map owns its copies of the names
		hkMultiMap<std::uint64_t> typesByHash;       // 80
		hkFreeList                typeFreeList;      // 90
	};
	static_assert(sizeof(hkTypeManager) == 0x100);
}
