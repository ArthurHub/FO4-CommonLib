#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAIWorldLocation
	{
	public:
		static constexpr auto RTTI{ RTTI::IAIWorldLocation };
		static constexpr auto VTABLE{ VTABLE::IAIWorldLocation };

		// add
		virtual ~IAIWorldLocation();                               // 00
		virtual void  Clone();                                     // 01 - PDB: BGSAIWorldLocationInteriorCell::Clone(void)
		virtual void  RecycleChildren() const;                     // 02
		virtual bool  IsInSameSpaceAs(TESObjectREFR* a_ref);       // 03
		virtual float GetRefDistanceSqFrom(TESObjectREFR* a_ref);  // 04
		virtual bool  IsRefAt(TESObjectREFR* a_ref);               // 05
		virtual float GetOrientation();                            // 06
		virtual void  GetLocationCoord();                          // 07 - PDB: BGSAIWorldLocationPrimitive::GetLocationCoord(void)
		virtual void  GetParentCell();                             // 08 - PDB: BGSAIWorldLocationPrimitive::GetParentCell(void)
		virtual void  GetWorldSpace();                             // 09 - PDB: BGSAIWorldLocationPrimitive::GetWorldSpace(void)
		virtual float GetOuterBoundRadius();                       // 0A
		virtual float GetRadius();                                 // 0B
		virtual bool  IsMobile();                                  // 0C
		virtual bool  GetPathingShouldOrientAtEnd();               // 0D
		virtual void  Unk_0E();                                    // 0E
		virtual void  Unk_0F();                                    // 0F
		virtual void  GetWorldLocation();                          // 10 - PDB: BGSAIWorldLocationPrimitive::GetWorldLocation(BGSWorldLocation&)
		virtual void  Unk_11();                                    // 11
		virtual void  Unk_12();                                    // 12
		virtual void  IsValid();                                   // 13 - PDB: BGSAIWorldLocation::IsValid(void)
		virtual bool  IsAirborne();                                // 14
		virtual float GetHeight();                                 // 15
		virtual void  Unk_16();                                    // 16
		virtual void  Unk_17();                                    // 17
		virtual void  SaveGame();                                  // 18 - PDB: BGSAIWorldLocationInteriorCell::SaveGame(BGSSaveFormBuffer*)
		virtual void  LoadGame();                                  // 19 - PDB: BGSAIWorldLocationInteriorCell::LoadGame(BGSLoadFormBuffer*)
		virtual void  Unk_1A();                                    // 1A
	};
	static_assert(sizeof(IAIWorldLocation) == 0x8);

	/**
	 * A IAIWorldLocation of the engine's. It adds no fields to IAIWorldLocation.
	 */
	class __declspec(novtable) BGSAIWorldLocation :
		public IAIWorldLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocation };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocation };
	};
	static_assert(sizeof(BGSAIWorldLocation) == 0x8);
}
