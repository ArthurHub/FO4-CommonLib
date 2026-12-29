#include "RE/Bethesda/BSScript/Stack.h"

#include "RE/Bethesda/BSScript/IFunction.h"
#include "RE/Bethesda/BSScript/IStackCallbackFunctor.h"
#include "RE/Bethesda/BSScript/Internal/CodeTasklet.h"
#include "RE/Bethesda/BSScript/ObjectTypeInfo.h"

namespace RE::BSScript
{
	/**
	 * The engine's destructor pops the frames that are left (their variables hold references) and frees the pages.
	 */
	Stack::~Stack()
	{
		dtor();
		stl::memzero(this);
	}
}
