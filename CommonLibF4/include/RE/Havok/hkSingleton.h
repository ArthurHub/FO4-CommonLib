#pragma once

namespace RE
{
	/**
	 * Havok's singleton base: an empty class whose instantiation holds the class's static instance pointer. It takes
	 * no room where a class derives from it after another base (hkFileSystem has it at 0x10 and no own bytes).
	 */
	template <class T>
	class hkSingleton
	{
	public:
		using value_type = T;
	};
}
