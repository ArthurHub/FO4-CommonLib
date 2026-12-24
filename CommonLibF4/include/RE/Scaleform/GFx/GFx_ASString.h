#pragma once

#include "RE/Scaleform/Kernel/SF_RefCount.h"

namespace RE::Scaleform::GFx
{
	class ASStringNode;

	class __declspec(novtable) alignas(0x08) ASStringManager :
		public RefCountBase<ASStringManager, 324>  // 00
	{
	public:
		[[nodiscard]] ASStringNode* CreateStringNode(const char* a_str)
		{
			using func_t = ASStringNode* (ASStringManager::*)(const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(419974, 2290014) };
			return func(this, a_str);
		}

		/**
		* A node for the first a_length bytes of a_str.
		*/
		[[nodiscard]] ASStringNode* CreateStringNode(const char* a_str, std::size_t a_length)
		{
			using func_t = ASStringNode* (ASStringManager::*)(const char*, std::size_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1335615, 2290017) };  // VR: checked
			return func(this, a_str, a_length);
		}

		// members
		std::byte pad10[0xA0 - 0x10];  // 10
	};
	static_assert(sizeof(ASStringManager) == 0xA0);

	class ASStringNode
	{
	public:
		// members
		const char*      data;     // 00
		ASStringManager* manager;  // 08
		union
		{
			ASStringNode* lower;
			ASStringNode* next;
		};                        // 10
		std::uint32_t refCount;   // 18
		std::uint32_t hashFlags;  // 1C
		std::uint32_t size;       // 20
	};
	static_assert(sizeof(ASStringNode) == 0x28);

	class ASStringNodeHolder
	{
	public:
		// members
		ASStringNode* node;  // 00
	};
	static_assert(sizeof(ASStringNodeHolder) == 0x08);

	class ASConstString :
		public ASStringNodeHolder
	{
	public:
		const char* ToCStr() const noexcept
		{
			return node->data;
		}

		/**
		* The length in characters (UTF-8 decoded).
		*/
		[[nodiscard]] std::uint32_t GetLength() const
		{
			using func_t = decltype(&ASConstString::GetLength);
			static REL::Relocation<func_t> func{ REL::RelocationID(1121735, 2290022) };  // VR: checked
			return func(this);
		}

		/**
		* The character at a_index.
		*/
		[[nodiscard]] std::uint32_t GetCharAt(std::uint32_t a_index) const
		{
			using func_t = decltype(&ASConstString::GetCharAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1481440, 2290020) };  // VR: checked
			return func(this, a_index);
		}

		/**
		* A node for the characters from a_start to a_end.
		*/
		[[nodiscard]] ASStringNode* SubstringNode(std::int32_t a_start, std::int32_t a_end) const
		{
			using func_t = decltype(&ASConstString::SubstringNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(441318, 2290032) };  // VR: checked
			return func(this, a_start, a_end);
		}
	};
	static_assert(sizeof(ASConstString) == 0x08);

	class ASString :
		public ASConstString
	{
	public:
	};
	static_assert(sizeof(ASString) == 0x08);

	template <class T, std::int32_t STAT>
	class ASStringBuiltinManagerT
	{
	public:
		// members
		ASStringNodeHolder builtins[STAT];  // 00
		ASStringManager*   stringManager;   // ??
		const char**       staticStrings;   // ??+08
	};
	static_assert(sizeof(ASStringBuiltinManagerT<void, 65>) == 0x218);
}
