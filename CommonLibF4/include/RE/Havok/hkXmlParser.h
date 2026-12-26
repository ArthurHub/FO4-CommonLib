#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkStreamReader;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkXmlParser :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser };

		struct Tree;

		struct Characters;
		struct EndElement;
		struct Node;
		struct StartElement;

		// add
		virtual hkResult NextNode(Node** a_nodeOut, hkStreamReader* a_reader);                       // 04
		virtual void     PutBack(Node* a_node);                                                      // 05
		virtual hkResult ExpandNode(StartElement* a_start, Tree& a_tree, hkStreamReader* a_reader);  // 06

		// members
		hkArray<Node*> pendingNodes;  // 10 - put back
		hkStringPtr    lastError;     // 20
	};
	static_assert(sizeof(hkXmlParser) == 0x28);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hkXmlParser::Node :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__Node };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__Node };

		enum class Type : std::int32_t
		{
			kInvalid = 0,
			kStartElement = 1,
			kEndElement = 2,
			kCharacters = 3
		};

		// members
		Type          type;   // 10
		std::uint32_t pad14;  // 14
	};
	static_assert(sizeof(hkXmlParser::Node) == 0x18);

	/**
	 * A hkXmlParser::Node of the engine's.
	 */
	struct __declspec(novtable) hkXmlParser::Characters :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__Characters };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__Characters };

		// members
		hkStringPtr text;  // 18
	};
	static_assert(sizeof(hkXmlParser::Characters) == 0x20);

	/**
	 * A hkXmlParser::Node of the engine's.
	 */
	struct __declspec(novtable) hkXmlParser::EndElement :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__EndElement };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__EndElement };

		// members
		hkStringPtr name;  // 18
	};
	static_assert(sizeof(hkXmlParser::EndElement) == 0x20);

	/**
	 * A hkXmlParser::Node of the engine's.
	 */
	struct __declspec(novtable) hkXmlParser::StartElement :
		public hkXmlParser::Node  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlParser__StartElement };
		static constexpr auto VTABLE{ VTABLE::hkXmlParser__StartElement };

		struct Attribute
		{
		public:
			// members
			hkStringPtr name;   // 00
			hkStringPtr value;  // 08
		};
		static_assert(sizeof(Attribute) == 0x10);

		// members
		hkStringPtr        name;        // 18
		hkArray<Attribute> attributes;  // 20
	};
	static_assert(sizeof(hkXmlParser::StartElement) == 0x30);
}
