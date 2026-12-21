#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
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

		[[nodiscard]] std::span<const std::byte> GetValue() const noexcept { return { static_cast<const std::byte*>(value), size }; }

		// members
		void*         value;  // 18
		std::uint32_t size;   // 20
	};
	static_assert(sizeof(NiBinaryExtraData) == 0x28);
}
