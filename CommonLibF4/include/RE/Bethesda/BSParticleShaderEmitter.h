#pragma once

#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class BSParticleShaderProperty;

	/**
	 * Moves the particles of a shader geometry (rain, snow, dust), at most 78 of them.
	 */
	class __declspec(novtable) BSParticleShaderEmitter :
		public NiRefObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleShaderEmitter };
		static constexpr auto VTABLE{ VTABLE::BSParticleShaderEmitter };

		enum class EMITTER_TYPE : std::uint16_t
		{
			kSnow = 3,
			kRain = 4
		};

		struct TextureAnimInfo
		{
		public:
			// members
			float         currentFrame;  // 00
			std::uint32_t totalFrames;   // 04 - how many it plays in its life
		};
		static_assert(sizeof(TextureAnimInfo) == 0x8);

		struct ParticleData
		{
		public:
			// members
			NiPoint3     position;       // 00 - FLT_MAX for one that isn't alive
			float        age;            // 0C
			NiPoint3     velocity;       // 10
			float        lifeAdjust;     // 1C - age times this against the property's lifetime
			float        rotationStart;  // 20
			float        rotationSpeed;  // 24
			float        speedMult;      // 28
			std::uint8_t texCoordU;      // 2C - the column and row of the texture's frame
			std::uint8_t texCoordV;      // 2D
			std::uint8_t vertexX;        // 2E
			std::uint8_t vertexY;        // 2F
		};
		static_assert(sizeof(ParticleData) == 0x30);

		// add
		virtual void* Unk_02();                                                                     // 02 - { return nullptr; }
		virtual bool  Unk_03(std::uint8_t a_unk1, NiPoint3& a_position, NiPoint3& a_velocity) = 0;  // 03 - where a new particle starts; false for none

		// members
		BSParticleShaderProperty*                 property;           // 010
		REX::EnumSet<EMITTER_TYPE, std::uint16_t> emitterType;        // 018
		std::uint16_t                             particleCount;      // 01A
		float                                     alpha;              // 01C
		float                                     generateRemainder;  // 020
		float                                     maxParticleRatio;   // 024
		TextureAnimInfo*                          textureAnims;       // 028 - one a particle, null without an animated texture
		ParticleData                              particles[78];      // 030
	};
	static_assert(sizeof(BSParticleShaderEmitter) == 0xED0);

	/**
	 * The emitter of rain and snow: a box of particles around the camera, which wind and gravity move as one. The shader places the
	 * boxes and the particles in them, so the base's particles stay unused.
	 */
	class __declspec(novtable) BSParticleShaderCubeEmitter :
		public BSParticleShaderEmitter  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleShaderCubeEmitter };
		static constexpr auto VTABLE{ VTABLE::BSParticleShaderCubeEmitter };

		// override (BSParticleShaderEmitter)
		bool Unk_03(std::uint8_t a_unk1, NiPoint3& a_position, NiPoint3& a_velocity) override;  // 03 - { return false; }

		// members
		alignas(0x10) float occlusionWorldViewProj[4][4];  // ED0 - the camera of the map of what shelters from the rain
		NiPoint3 cameraOffset;                             // F10 - half a box ahead of the camera
		NiPoint3 offset;                                   // F1C - how far the particles have moved, within a box
		NiPoint3 compositeOffset;                          // F28 - offset from where the camera is
		NiPoint3 frameVelocity;                            // F34 - how far a drop is drawn out
		NiPoint3 windVelocity;                             // F40
		NiPoint3 gravityVelocity;                          // F4C
		float    rotation;                                 // F58
		float    rotationVelocity;                         // F5C
		float    density;                                  // F60 - how many boxes are drawn
		float    envCubeSize;                              // F64 - a box's side, in game units
		NiPoint3 instanceOffsets[40];                      // F68 - of each box, at random
	};
	static_assert(offsetof(BSParticleShaderCubeEmitter, windVelocity) == 0xF40);
	static_assert(offsetof(BSParticleShaderCubeEmitter, instanceOffsets) == 0xF68);
	static_assert(sizeof(BSParticleShaderCubeEmitter) == 0x1150);

	/**
	 * A BSParticleShaderCubeEmitter of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSParticleShaderRainEmitter :
		public BSParticleShaderCubeEmitter  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleShaderRainEmitter };
		static constexpr auto VTABLE{ VTABLE::BSParticleShaderRainEmitter };
	};
	static_assert(sizeof(BSParticleShaderRainEmitter) == 0x1150);

	/**
	 * A BSParticleShaderCubeEmitter of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSParticleShaderSnowEmitter :
		public BSParticleShaderCubeEmitter  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParticleShaderSnowEmitter };
		static constexpr auto VTABLE{ VTABLE::BSParticleShaderSnowEmitter };
	};
	static_assert(sizeof(BSParticleShaderSnowEmitter) == 0x1150);
}
