#pragma once

struct __type_info_node;  // NOLINT(bugprone-reserved-identifier)

namespace RE::msvc
{
	class __declspec(novtable) type_info
	{
	public:
		virtual ~type_info();  // 00

		[[nodiscard]] const char* name() const noexcept
		{
			if (REL::Module::IsNG()) {
				// the import slot of VCRUNTIME140's __std_type_info_name, which takes the type's data, not the type
				using std_func_t = const char* (*)(const void*, __type_info_node*) noexcept;
				static REL::Relocation<std_func_t*> slot{ REL::VariantID(0, 2729709, 0, 4823662) };
				return (*slot)(std::addressof(_data), std::addressof(get_root_node()));
			}
			// the import slot of MSVCR110's type_info::_name_internal_method
			using func_t = const char* (*)(const type_info*, __type_info_node*) noexcept;
			static REL::Relocation<func_t*> func{ REL::VariantID(1419793, 0, 0x2C4C760) };  // VR: checked
			return (*func)(this, std::addressof(get_root_node()));
		}

		[[nodiscard]] const char* mangled_name() const noexcept { return _name; }

	private:
		[[nodiscard]] static __type_info_node& get_root_node() noexcept
		{
			static REL::Relocation<__type_info_node*> root{ REL::VariantID(161235, 2713441, 0x689CAD0) };  // VR: checked
			return *root;
		}

		// members
		void* _data;     // 08
		char  _name[1];  // 10
	};
	static_assert(sizeof(type_info) == 0x18);
}
