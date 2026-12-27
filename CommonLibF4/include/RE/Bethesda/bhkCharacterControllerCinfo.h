#pragma once

namespace RE
{
	/**
	 * What an actor's character controller is made with. Before 70 are the controlled 3D (08), the collision filter (10),
	 * the bhkWorld (18), the gravity (24), the 3D with the shape (30), the step's height (40), the scale (44) and the
	 * capsule's center, height and radius (50, 54, 58); on 1.10.984 and later each of them is 8 bytes further. 16-byte
	 * aligned in the game: allocate it so.
	 */
	class __declspec(novtable) bhkCharacterControllerCinfo
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterControllerCinfo };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterControllerCinfo };

		// add
		virtual ~bhkCharacterControllerCinfo();  // 00
		virtual void Unk_01() = 0;               // 01
		virtual void Unk_02() = 0;               // 02
		virtual void Unk_03() = 0;               // 03
		virtual void Unk_04() = 0;               // 04
		virtual void Unk_05() = 0;               // 05
		virtual void Unk_06() = 0;               // 06

		// members
		std::uint8_t unk08[0x68];                  // 08 - see above
		float        rotationCenter[4];            // 70
		void*        shapes[2];                    // 80 - hkRefPtr<hknpShape>
		bool         init;                         // 90
		bool         collisionBox;                 // 91
		bool         useDefaultShape;              // 92
		bool         hasBumper;                    // 93
		bool         keepScaledCharacterStep;      // 94
		bool         allowCustomControllerShapes;  // 95
		bool         shrinkConvex;                 // 96
		bool         calculateRotationCenter;      // 97
		bool         immobile;                     // 98
		bool         scaleCustomShape;             // 99
		std::uint8_t pad9A[6];                     // 9A
	};
	static_assert(sizeof(bhkCharacterControllerCinfo) == 0xA0);

	/**
	 * A bhkCharacterControllerCinfo of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharProxyControllerCinfo :
		public bhkCharacterControllerCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharProxyControllerCinfo };
		static constexpr auto VTABLE{ VTABLE::bhkCharProxyControllerCinfo };

		// members
		std::uint8_t unkA0[0xB0];  // A0
	};
	static_assert(sizeof(bhkCharProxyControllerCinfo) == 0x150);

	/**
	 * A bhkCharacterControllerCinfo of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharRigidBodyControllerCinfo :
		public bhkCharacterControllerCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharRigidBodyControllerCinfo };
		static constexpr auto VTABLE{ VTABLE::bhkCharRigidBodyControllerCinfo };

		// members
		std::uint8_t unkA0[0xA0];  // A0
	};
	static_assert(sizeof(bhkCharRigidBodyControllerCinfo) == 0x140);
}
