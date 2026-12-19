#pragma once

#include "RE/Bethesda/BSGraphics.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class BSIStream;

	struct __declspec(novtable) BSReloadShaderI
	{
	public:
		static constexpr auto RTTI{ RTTI::BSReloadShaderI };
		static constexpr auto VTABLE{ VTABLE::BSReloadShaderI };

		// add
		virtual void ReloadShaders(BSIStream* a_stream) = 0;  // 00
	};
	static_assert(sizeof(BSReloadShaderI) == 0x8);

	class __declspec(novtable) BSShader :
		public NiRefObject,     // 000
		public BSReloadShaderI  // 010
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShader };
		static constexpr auto VTABLE{ VTABLE::BSShader };

		// add
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// a_state is the draw state of the thread: it keeps the shader (38), the technique (40) and the material (48) set up
		virtual void* unk02([[maybe_unused]] BSRenderPass* a_pass, [[maybe_unused]] void* a_state) { return nullptr; }                // 02 - makes the pass's command buffer
		virtual void  unk03(BSRenderPass* a_pass, void* a_commandBuffer, void* a_state);                                              // 03
		virtual bool  SetupTechnique(std::uint32_t a_currentPass, void* a_state) = 0;                                                 // 04
		virtual void  RestoreTechnique(std::uint32_t a_currentPass) = 0;                                                              // 05
		virtual void  SetupMaterial([[maybe_unused]] const BSShaderMaterial* a_material, [[maybe_unused]] void* a_state) { return; }  // 06
		virtual void  RestoreMaterial([[maybe_unused]] const BSShaderMaterial* a_material) { return; }                                // 07
		virtual void  SetupMaterialSecondary([[maybe_unused]] const BSShaderMaterial* a_material) { return; }                         // 08
		virtual void  SetupGeometry(BSRenderPass* a_currentPass, void* a_state) = 0;                                                  // 09
		virtual void  RestoreGeometry(BSRenderPass* a_currentPass) = 0;                                                               // 0A
		virtual void  GetTechniqueName(std::uint32_t a_techniqueID, char* a_buffer, std::uint32_t a_bufferSize);                      // 0B
		virtual void  ReloadShaders(bool a_clear);                                                                                    // 0C
#else
		virtual bool          SetupTechnique(std::uint32_t a_currentPass) = 0;                                            // 02
		virtual void          RestoreTechnique(std::uint32_t a_currentPass) = 0;                                          // 03
		virtual void          SetupMaterial([[maybe_unused]] const BSShaderMaterial* a_material) { return; }              // 04
		virtual void          RestoreMaterial([[maybe_unused]] const BSShaderMaterial* a_material) { return; }            // 05
		virtual void          SetupMaterialSecondary([[maybe_unused]] const BSShaderMaterial* a_material) { return; }     // 06
		virtual void          SetupGeometry(BSRenderPass* a_currentPass) = 0;                                             // 07
		virtual void          RestoreGeometry(BSRenderPass* a_currentPass) = 0;                                           // 08
		virtual void          GetTechniqueName(std::uint32_t a_techniqueID, char* a_buffer, std::uint32_t a_bufferSize);  // 09
		virtual void          RecreateRendererData() { return; }                                                          // 0A
		virtual void          ReloadShaders(bool a_clear);                                                                // 0B
		virtual std::uint32_t GetBonesVertexConstant() const { return 0; }                                                // 0C
#endif

		/**
		 * A member on the running game, as GetMember(&BSShader::vertexShaders). 1.10.984 and later have three locks ahead of
		 * vertexShaders, so from there on a member read directly is 1.10.163's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's and VR's offsets
		std::int32_t                                                shaderType;      // 018
		BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*>  vertexShaders;   // 020
		BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*>    hullShaders;     // 050
		BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*>  domainShaders;   // 080
		BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*>   pixelShaders;    // 0B0
		BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> computeShaders;  // 0E0
		const char*                                                 fxpFilename;     // 110

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
	};
	static_assert(sizeof(BSShader) == 0x118);

	class __declspec(novtable) BSUtilityShader :
		public BSShader  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSUtilityShader };
		static constexpr auto VTABLE{ VTABLE::BSUtilityShader };

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSUtilityShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSUtilityShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSUtilityShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, none on VR, at 1.10.163's offsets
		std::uint32_t currentTechniqueID;  // 118
		std::uint32_t currentDecl;         // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSUtilityShader) == 0x118);
#else
	static_assert(sizeof(BSUtilityShader) == 0x120);
#endif
}
