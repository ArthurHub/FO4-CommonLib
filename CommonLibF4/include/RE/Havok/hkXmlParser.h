#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkXmlParser :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser };

		struct Characters;
		struct EndElement;
		struct Node;
		struct StartElement;

		// add
		virtual void NextNode();  // 04 - PDB: hkXmlParser::nextNode(hkXmlParser::Node**,hkStreamReader*)
		virtual void PutBack();   // 05 - PDB: hkXmlParser::putBack(hkXmlParser::Node*)
		virtual void Unk_06();    // 06

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkXmlParser) == 0x28);

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkXmlParser::Node :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__Node };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__Node };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkXmlParser::Node) == 0x18);

	/**
	 * A hkXmlParser::Node of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkXmlParser::Characters :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__Characters };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__Characters };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hkXmlParser::Characters) == 0x20);

	/**
	 * A hkXmlParser::Node of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkXmlParser::EndElement :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__EndElement };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__EndElement };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hkXmlParser::EndElement) == 0x20);

	/**
	 * A hkXmlParser::Node of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkXmlParser::StartElement :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__StartElement };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__StartElement };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(hkXmlParser::StartElement) == 0x30);
}
