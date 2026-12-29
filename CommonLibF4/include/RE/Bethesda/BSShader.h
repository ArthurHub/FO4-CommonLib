#pragma once

#include "RE/Bethesda/BGSDecalManager.h"
#include "RE/Bethesda/BSDFTiledLighting.h"
#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSShaderUtil.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSGeometry;
	class BSTriShape;

	class BSLight;
	class BSRenderPass;

	class BSIStream;
	struct GroupBatchState;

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
		// a_state is the scene's BSShaderUtil::SceneRenderState, which keeps the shader, the technique and the material that are set
		// up. Only 02 and 03 record a batch and get its GroupBatchState instead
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

		/**
		 * Binds the bone matrices of a skinned geometry for the next draw. For the thread that draws. The game's function
		 * doesn't read the shader it is called on.
		 */
		void SetBoneMatrices(BSGeometry* a_geometry)
		{
			using func_t = decltype(&BSShader::SetBoneMatrices);
			static REL::Relocation<func_t> func{ REL::VariantID(595476, 2318868, 0x2813810) };  // VR: verified
			return func(this, a_geometry);
		}

		/**
		 * Makes the record from what a shader's CreateCommandBuffer has collected on its stack; that data isn't
		 * mapped. The first argument, the shader, isn't read.
		 */
		[[nodiscard]] static BSGraphics::CommandBuffer* BuildCommandBuffer(void* a_unused, void* a_data)
		{
			using func_t = decltype(&BSShader::BuildCommandBuffer);
			static REL::Relocation<func_t> func{ REL::VariantID(833764, 2318870, 0) };  // VR: broken (VR has none)
			return func(a_unused, a_data);
		}

		/**
		 * Finds the shaders of a technique by their IDs in the shader's tables and sets them. False when one is
		 * missing. FO4VR's keeps them in the scene's render state.
		 */
		[[nodiscard]] bool BeginTechnique(std::uint32_t a_vertexShader, std::uint32_t a_hullShader, std::uint32_t a_domainShader, std::uint32_t a_pixelShader)
		{
			using func_t = decltype(&BSShader::BeginTechnique);
			static REL::Relocation<func_t> func{ REL::VariantID(1041640, 2318876, 0) };  // VR: broken (one argument more there)
			return func(this, a_vertexShader, a_hullShader, a_domainShader, a_pixelShader);
		}

		/**
		 * FO4VR's BeginTechnique.
		 */
		[[nodiscard]] bool BeginTechniqueVR(std::uint32_t a_vertexShader, std::uint32_t a_hullShader, std::uint32_t a_domainShader, std::uint32_t a_pixelShader, BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSShader::BeginTechniqueVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2814BE0) };  // VR: checked
			return func(this, a_vertexShader, a_hullShader, a_domainShader, a_pixelShader, a_state);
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

		/**
		 * The shader of shadow maps, depth passes and debug draws; null before the renderer has made it.
		 */
		[[nodiscard]] static BSUtilityShader* GetSingleton()
		{
			static REL::Relocation<BSUtilityShader**> data{ REL::VariantID(562442, 2713259, 0x689B4F0) };  // VR: tested
			return *data;
		}

		/**
		 * Records a pass' draw. Null when the pass can't be recorded.
		 */
		[[nodiscard]] BSGraphics::CommandBuffer* CreateCommandBuffer(BSRenderPass* a_pass)
		{
			using func_t = decltype(&BSUtilityShader::CreateCommandBuffer);
			static REL::Relocation<func_t> func{ REL::VariantID(768994, 2319078, 0) };  // VR: broken (other arguments there)
			return func(this, a_pass);
		}

		/**
		 * FO4VR's CreateCommandBuffer, a virtual there (02): it takes the state of the batch the pass is recorded for.
		 */
		[[nodiscard]] BSGraphics::CommandBuffer* CreateCommandBufferVR(BSRenderPass* a_pass, GroupBatchState* a_state)
		{
			using func_t = decltype(&BSUtilityShader::CreateCommandBufferVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28F4500) };  // VR: checked
			return func(this, a_pass, a_state);
		}

		/**
		 * Makes the utility shader's two compiled shaders of its own, one for vertices and one for pixels, at the
		 * start.
		 */
		static void CreateShaders()
		{
			using func_t = decltype(&BSUtilityShader::CreateShaders);
			static REL::Relocation<func_t> func{ REL::RelocationID(527640, 0) };  // VR: checked
			return func();
		}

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

	class __declspec(novtable) BSLightingShader :
		public BSShader  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShader };
		static constexpr auto VTABLE{ VTABLE::BSLightingShader };

		[[nodiscard]] static BSLightingShader* GetSingleton()
		{
			static REL::Relocation<BSLightingShader**> singleton{ REL::RelocationID(482744, 2713251) };  // VR: tested
			return *singleton;
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Fills in the pixel shader's lights for a pass that is lit as it is drawn: the colors and how many there are, then the places and
		 * radii, for each eye. At most six; sceneLights[0], the sun, isn't one of them. With a_space 1 the matrices, one for each eye, take
		 * them to the shape's own space and the radii are divided by a_scale; otherwise they stay in the world's. The name is ours.
		 */
		static void SetupPointLights(BSGraphics::ConstantGroup& a_constants, const BSShaderUtil::SceneRenderState& a_state, const BSRenderPass* a_pass, const float (*a_worldToModel)[4], const float (*a_worldToModelRight)[4], std::int32_t a_count, std::uint32_t a_unk7, float a_scale, std::uint32_t a_space)
		{
			using func_t = decltype(&BSLightingShader::SetupPointLights);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28B8280) };  // VR: checked
			return func(a_constants, a_state, a_pass, a_worldToModel, a_worldToModelRight, a_count, a_unk7, a_scale, a_space);
		}
#elif !defined(FALLOUT_CROSS_VR)
		/**
		 * Fills in the pixel shader's lights for a pass that is lit as it is drawn: the colors and how many there are, then the places and
		 * radii. At most six; sceneLights[0], the sun, isn't one of them. With a_space 1 a_worldToModel takes them to the shape's own space
		 * and the radii are divided by a_scale; otherwise they stay in the world's. The name is ours.
		 */
		static void SetupPointLights(BSGraphics::ConstantGroup& a_constants, const BSRenderPass* a_pass, const float (*a_worldToModel)[4], std::int32_t a_count, std::uint32_t a_unk5, float a_scale, std::uint32_t a_space)
		{
			using func_t = decltype(&BSLightingShader::SetupPointLights);
			static REL::Relocation<func_t> func{ REL::VariantID(514989, 2319004, 0) };  // VR: broken (other arguments there)
			return func(a_constants, a_pass, a_worldToModel, a_count, a_unk5, a_scale, a_space);
		}
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members, VR's: it has none of flat's 8 bytes at 118, so the others are 8 bytes lower
		std::byte     unk120[0x30];  // 118 - a hash map of 8-byte entries, 0x100 buckets
		std::uint32_t unk150;        // 148
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSLightingShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSLightingShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSLightingShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has neither of the first two and the others 8 bytes lower
		std::uint32_t unk118;              // 118
		std::uint32_t currentTechniqueID;  // 11C - what SetupTechnique was called with last
		std::byte     unk120[0x30];        // 120 - a hash map of 8-byte entries, 0x100 buckets
		std::uint32_t unk150;              // 150

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#	ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR() && offset >= 0x120) {  // VR has none of the 8 bytes at 118
				return offset - 0x8;
			}
#	endif
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShader) == 0x150);
#else
	static_assert(sizeof(BSLightingShader) == 0x158);
#endif

	class __declspec(novtable) BSSkyShader :
		public BSShader  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSkyShader };
		static constexpr auto VTABLE{ VTABLE::BSSkyShader };

		[[nodiscard]] static BSSkyShader* GetSingleton()
		{
			static REL::Relocation<BSSkyShader**> singleton{ REL::VariantID(219912, 2713079, 0x689B8B0) };  // VR: tested
			return *singleton;
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members, VR's: it has none of flat's 8 bytes at 118, so the others are 8 bytes lower
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSSkyShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSSkyShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSSkyShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last: 0 to 8
		std::uint32_t unk11C;              // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSkyShader) == 0x118);
#else
	static_assert(sizeof(BSSkyShader) == 0x120);
#endif

	class __declspec(novtable) BSDFLightShader :
		public BSShader  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDFLightShader };
		static constexpr auto VTABLE{ VTABLE::BSDFLightShader };

		[[nodiscard]] static BSDFLightShader* GetSingleton()
		{
			static REL::Relocation<BSDFLightShader**> singleton{ REL::RelocationID(954428, 2713265) };  // VR: tested
			return *singleton;
		}

		/**
		 * Starts the technique for a point light and sets its place, color, radius and shadow map. False when the
		 * technique can't begin. FO4VR's is SetupPointLightGeometryVR.
		 */
		[[nodiscard]] bool SetupPointLightGeometry(BSLight* a_light, std::uint32_t a_technique, bool a_setState)
		{
			using func_t = decltype(&BSDFLightShader::SetupPointLightGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(212931, 2319153, 0) };  // VR: broken (other arguments there)
			return func(this, a_light, a_technique, a_setState);
		}

		/**
		 * FO4VR's SetupPointLightGeometry, with the scene's render state.
		 */
		[[nodiscard]] bool SetupPointLightGeometryVR(BSLight* a_light, std::uint32_t a_technique, BSShaderUtil::SceneRenderState* a_state, bool a_setState)
		{
			using func_t = decltype(&BSDFLightShader::SetupPointLightGeometryVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x29214E0) };  // VR: checked
			return func(this, a_light, a_technique, a_state, a_setState);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members, VR's: it has none of flat's 8 bytes at 118, so the others are 8 bytes lower
		NiPointer<BSGeometry> screenShape;      // 118 - two triangles over the whole target
		NiPointer<BSGeometry> sphereShape;      // 120 - from here on: the light volumes that are drawn, one for each BSLight::Shape
		NiPointer<BSGeometry> hemisphereShape;  // 128
		NiPointer<BSGeometry> boxShape;         // 130
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSDFLightShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSDFLightShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSDFLightShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has neither of the first two and the others 8 bytes lower
		std::uint32_t         currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t         currentDecl;         // 11C - SetupTechnique clears it
		NiPointer<BSGeometry> screenShape;         // 120 - two triangles over the whole target
		NiPointer<BSGeometry> sphereShape;         // 128 - from here on: the light volumes that are drawn, one for each BSLight::Shape
		NiPointer<BSGeometry> hemisphereShape;     // 130
		NiPointer<BSGeometry> boxShape;            // 138

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#	ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR() && offset >= 0x120) {  // VR has none of the 8 bytes at 118
				return offset - 0x8;
			}
#	endif
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDFLightShader) == 0x138);
#else
	static_assert(sizeof(BSDFLightShader) == 0x140);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSBloodSplatterShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBloodSplatterShader };
		static constexpr auto VTABLE{ VTABLE::BSBloodSplatterShader };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSBloodSplatterShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSBloodSplatterShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSBloodSplatterShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t unk11C;              // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSBloodSplatterShader) == 0x118);
#else
	static_assert(sizeof(BSBloodSplatterShader) == 0x120);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSDFCompositeShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDFCompositeShader };
		static constexpr auto VTABLE{ VTABLE::BSDFCompositeShader };

		/**
		 * Sets the state, the textures and the constants for one deferred decal, the a_index-th of those drawn together.
		 * FO4VR's is SetupDecalGeometryVR.
		 */
		void SetupDecalGeometry(BSDeferredDecal::BSDFDecal* a_decal, std::uint32_t a_index, bool a_flag)
		{
			using func_t = decltype(&BSDFCompositeShader::SetupDecalGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(1107481, 2318629, 0) };  // VR: broken (other arguments there)
			return func(this, a_decal, a_index, a_flag);
		}

		/**
		 * FO4VR's SetupDecalGeometry. a_lastTechnique keeps the technique from one decal to the next, which starts only when
		 * it changes: 0xFFFFFFFF before the first. On flat the shader keeps it.
		 */
		void SetupDecalGeometryVR(BSDeferredDecal::BSDFDecal* a_decal, std::uint32_t a_index, BSShaderUtil::SceneRenderState* a_state, std::uint32_t& a_lastTechnique, bool a_flag)
		{
			using func_t = decltype(&BSDFCompositeShader::SetupDecalGeometryVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x291A4F0) };  // VR: checked
			return func(this, a_decal, a_index, a_state, a_lastTechnique, a_flag);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		NiPointer<BSTriShape> screenTriShape;  // VR 118 - one triangle that covers the whole target
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSDFCompositeShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSDFCompositeShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSDFCompositeShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has neither of the first two and screenTriShape 8 bytes lower
		std::uint32_t         currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t         currentDecl;         // 11C - the lowest three bits of the technique
		NiPointer<BSTriShape> screenTriShape;      // 120 - one triangle that covers the whole target

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#	ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR() && offset >= 0x120) {  // VR has none of the 8 bytes at 118
				return offset - 0x8;
			}
#	endif
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x128 on 1.10.163, 0x1A0 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDFCompositeShader) == 0x120);
#else
	static_assert(sizeof(BSDFCompositeShader) == 0x128);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSDFPrePassShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDFPrePassShader };
		static constexpr auto VTABLE{ VTABLE::BSDFPrePassShader };

		/**
		 * The shader of the deferred pass' geometry.
		 */
		[[nodiscard]] static BSDFPrePassShader* GetSingleton()
		{
			static REL::Relocation<BSDFPrePassShader**> data{ REL::VariantID(363334, 2712985, 0x6886DA0) };  // VR: tested
			return *data;
		}

		/**
		 * Records a pass' draw. Null when the pass can't be recorded.
		 */
		[[nodiscard]] BSGraphics::CommandBuffer* CreateCommandBuffer(BSRenderPass* a_pass)
		{
			using func_t = decltype(&BSDFPrePassShader::CreateCommandBuffer);
			static REL::Relocation<func_t> func{ REL::VariantID(1285447, 2318501, 0) };  // VR: broken (VR has none)
			return func(this, a_pass);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSDFPrePassShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSDFPrePassShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSDFPrePassShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t currentDecl;         // 11C - the part of the technique that says which vertex layout it draws

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDFPrePassShader) == 0x118);
#else
	static_assert(sizeof(BSDFPrePassShader) == 0x120);
#endif

	/**
	 * A BSShader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDistantTreeShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDistantTreeShader };
		static constexpr auto VTABLE{ VTABLE::BSDistantTreeShader };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk118[0x8];  // 118
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSDistantTreeShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSDistantTreeShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSDistantTreeShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last. RENAMED: was the first half of unk118
		std::uint32_t unk11C;              // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
	static_assert(sizeof(BSDistantTreeShader) == 0x120);

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSEffectShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEffectShader };
		static constexpr auto VTABLE{ VTABLE::BSEffectShader };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSEffectShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSEffectShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSEffectShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t unk11C;              // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSEffectShader) == 0x118);
#else
	static_assert(sizeof(BSEffectShader) == 0x120);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSFaceCustomizationShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceCustomizationShader };
		static constexpr auto VTABLE{ VTABLE::BSFaceCustomizationShader };

		/**
		 * The width and the height of the texture the face tints are drawn into, two numbers.
		 */
		[[nodiscard]] static std::uint32_t* GetTintTextureSize()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1307816, 2666739, 0x38AC250) };  // VR: checked
			return data.get();
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		NiPointer<BSTriShape> screenTriShape;  // VR 118 - one triangle that covers the whole target
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSFaceCustomizationShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSFaceCustomizationShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSFaceCustomizationShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has neither of the first two and screenTriShape 8 bytes lower
		std::uint32_t         currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t         currentDecl;         // 11C - SetupTechnique clears it
		NiPointer<BSTriShape> screenTriShape;      // 120 - one triangle that covers the whole target

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#	ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR() && offset >= 0x120) {  // VR has none of the 8 bytes at 118
				return offset - 0x8;
			}
#	endif
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x128 on 1.10.163, 0x1A0 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSFaceCustomizationShader) == 0x120);
#else
	static_assert(sizeof(BSFaceCustomizationShader) == 0x128);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSParticleShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleShader };
		static constexpr auto VTABLE{ VTABLE::BSParticleShader };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSParticleShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSParticleShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSParticleShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t currentTechniqueID;  // 118 - what SetupTechnique was called with last
		std::uint32_t unk11C;              // 11C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSParticleShader) == 0x118);
#else
	static_assert(sizeof(BSParticleShader) == 0x120);
#endif

	/**
	 * A BSShader of the engine's.
	 */
	class __declspec(novtable) BSWaterShader :
		public BSShader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWaterShader };
		static constexpr auto VTABLE{ VTABLE::BSWaterShader };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
#else
		using BSShader::GetMember;

		/**
		 * BSShader::GetMember() for this class's own members, as GetMember(&BSWaterShader::currentTechniqueID).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSWaterShader::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSWaterShader::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.163's offsets; VR has none of them
		std::uint32_t unk118;              // 118
		std::uint32_t currentTechniqueID;  // 11C - what SetupTechnique was called with last

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsNG() && offset >= 0x20 ? 0x78 : 0);
		}
#endif
	};
	// 0x120 on 1.10.163, 0x198 on 1.10.984 and later: BSShader is larger there
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSWaterShader) == 0x118);
#else
	static_assert(sizeof(BSWaterShader) == 0x120);
#endif

	/**
	 * Collects the environment maps the frame's surfaces reflect into one texture array, which the composite shader
	 * reads.
	 */
	namespace BSDFCompositeShaderEnvmapAccumulator
	{
		/**
		 * The place of a texture in the array, which is copied there later when it is new. It must have the size and
		 * the format of the others.
		 */
		[[nodiscard]] inline std::uint32_t AssignUsedTexture(BSGraphics::Texture* a_texture)
		{
			using func_t = decltype(&AssignUsedTexture);
			static REL::Relocation<func_t> func{ REL::VariantID(1396762, 2318986, 0x28B5330) };  // VR: checked
			return func(a_texture);
		}

		/**
		 * Copies the new textures into the array, before the composite is drawn.
		 */
		inline void CopyPendingTexturesToArray()
		{
			using func_t = decltype(&CopyPendingTexturesToArray);
			static REL::Relocation<func_t> func{ REL::VariantID(412278, 2318987, 0x28B54A0) };  // VR: checked
			return func();
		}
	}
}
