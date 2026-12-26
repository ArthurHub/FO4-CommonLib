#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCompiledExpressionSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCompiledExpressionSet };
		static constexpr auto VTABLE{ VTABLE::hkbCompiledExpressionSet };

		struct Token
		{
		public:
			enum class TokenType : std::int8_t
			{
				kNone = 0,
				kOperator = 1,
				kNumber = 2,
				kVariableIndex = 3,
				kOpeningParen = 4,
				kClosingParen = 5,
				kComma = 6,
				kCharacterPropertyIndex = 7
			};

			enum class Operator : std::int8_t
			{
				kNop = 0,
				kRand01 = 1,
				kLogicalNot = 2,
				kUnaryMinus = 3,
				kUnaryPlus = 4,
				kSin = 5,
				kCos = 6,
				kAsin = 7,
				kAcos = 8,
				kSqrt = 9,
				kFabs = 10,
				kCeil = 11,
				kFloor = 12,
				kSqrtinv = 13,
				kMul = 14,
				kDiv = 15,
				kAdd = 16,
				kSub = 17,
				kLogicalOr = 18,
				kLogicalAnd = 19,
				kEq = 20,
				kNeq = 21,
				kLt = 22,
				kGt = 23,
				kLeq = 24,
				kGeq = 25,
				kPow = 26,
				kMax2 = 27,
				kMin2 = 28,
				kRandrange = 29,
				kAtan2 = 30,
				kClamp = 31,
				kMod = 32,
				kDeg2rad = 33,
				kRad2deg = 34,
				kCosd = 35,
				kSind = 36,
				kAcosd = 37,
				kAsind = 38,
				kAtan2d = 39,
				kSign = 40,
				kLerp = 41,
				kClerp = 42,
				kCond = 43
			};

			// members
			float                          data;       // 00
			hkEnum<TokenType, std::int8_t> type;       // 04
			hkEnum<Operator, std::int8_t>  operator_;  // 05
		};
		static_assert(sizeof(Token) == 0x8);

		// members
		hkArray<Token>        rpn;                   // 10
		hkArray<std::int32_t> expressionToRpnIndex;  // 20
		std::int8_t           numExpressions;        // 30
	};
	static_assert(sizeof(hkbCompiledExpressionSet) == 0x38);
}
