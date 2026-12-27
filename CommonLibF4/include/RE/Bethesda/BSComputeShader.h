#pragma once

#include "RE/Bethesda/BSShader.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class BSIStream;

	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSComputeShader :
		public NiRefObject,     // 00
		public BSReloadShaderI  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BSComputeShader };
		static constexpr auto VTABLE{ VTABLE::BSComputeShader };

		// add
		virtual void Run();  // 02 - PDB: BSComputeShader::Run(uint,uint,uint,uint)

		/**
		 * Reads the shader's techniques from the open shader package.
		 */
		void LoadTechniquesFromStream(BSIStream* a_stream)
		{
			using func_t = decltype(&BSComputeShader::LoadTechniquesFromStream);
			static REL::Relocation<func_t> func{ REL::RelocationID(166975, 2319682) };  // VR: checked
			return func(this, a_stream);
		}

		// members
		std::uint8_t unk18[0x38];  // 18
	};
	static_assert(sizeof(BSComputeShader) == 0x50);
}
