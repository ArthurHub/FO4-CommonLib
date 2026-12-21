#include "RE/Bethesda/MenuCursor.h"

#include "RE/Bethesda/Settings.h"

namespace RE
{
	void MenuCursor::ConstrainForPipboy()
	{
		REL::Relocation<Setting*> tlx{ REL::VariantID(60674, 60674, 0x37B40F8) };        // VR: checked
		REL::Relocation<Setting*> tly{ REL::VariantID(719279, 719279, 0x37B4110) };      // VR: checked
		REL::Relocation<Setting*> width{ REL::VariantID(1376729, 1376729, 0x37B4128) };  // VR: checked
		REL::Relocation<Setting*> height{ REL::VariantID(452591, 452591, 0x37B4140) };   // VR: checked
		SetCursorConstraintsRaw(
			tlx->GetUInt(),
			tly->GetUInt(),
			width->GetUInt(),
			height->GetUInt());
	}

	// VR reads its own set for power armor, uPipboyConstraint*_PowerArmor_VR:VRPipboy (the Pip-Boy manager's
	// readers); its plain _PowerArmor:Pipboy set has no reader there.
	void MenuCursor::ConstrainForPipboyPA()
	{
		REL::Relocation<Setting*> tlx{ REL::VariantID(1110986, 1110986, 0x37B4158) };     // VR: checked
		REL::Relocation<Setting*> tly{ REL::VariantID(187113, 187113, 0x37B4170) };       // VR: checked
		REL::Relocation<Setting*> width{ REL::VariantID(844985, 844985, 0x37B4188) };     // VR: checked
		REL::Relocation<Setting*> height{ REL::VariantID(1503497, 1503497, 0x37B41A0) };  // VR: checked
		SetCursorConstraintsRaw(
			tlx->GetUInt(),
			tly->GetUInt(),
			width->GetUInt(),
			height->GetUInt());
	}
}
