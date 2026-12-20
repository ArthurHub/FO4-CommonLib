#include "RE/Bethesda/BSVisit.h"

#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiCollisionObject.h"
#include "RE/NetImmerse/NiNode.h"

namespace RE
{
	namespace BSVisit
	{
		BSVisitControl TraverseScenegraphGeometries(NiAVObject* a_object, std::function<BSVisitControl(BSGeometry*)> a_func)
		{
			if (!a_object) {
				return BSVisitControl::kContinue;
			}

			auto geom = a_object->IsGeometry();
			if (geom) {
				return a_func(geom);
			}

			auto result = BSVisitControl::kContinue;
			auto node = a_object->IsNode();
			if (node) {
				for (auto& child : node->GetRuntimeData().children) {
					result = TraverseScenegraphGeometries(child.get(), a_func);
					if (result == BSVisitControl::kStop) {
						break;
					}
				}
			}

			return result;
		}

		BSVisitControl TraverseScenegraphObjects(NiAVObject* a_object, std::function<BSVisitControl(NiAVObject*)> a_func)
		{
			if (!a_object) {
				return BSVisitControl::kContinue;
			}

			auto result = a_func(a_object);
			if (result == BSVisitControl::kStop) {
				return result;
			}

			result = BSVisitControl::kContinue;
			auto node = a_object->IsNode();
			if (node) {
				for (auto& child : node->GetRuntimeData().children) {
					result = TraverseScenegraphObjects(child.get(), a_func);
					if (result == BSVisitControl::kStop) {
						break;
					}
				}
			}

			return result;
		}

		/**
		 * Calls a_func for the collision object of every node under a_object, itself first, until it returns kStop.
		 */
		BSVisitControl TraverseScenegraphCollision(NiAVObject* a_object, std::function<BSVisitControl(bhkNPCollisionObject*)> a_func)
		{
			return TraverseScenegraphObjects(a_object, [&](NiAVObject* a_node) {
				const auto collision = a_node->collisionObject.get();
				const auto collisionNP = collision ? collision->IsbhkNPCollisionObject() : nullptr;
				return collisionNP ? a_func(collisionNP) : BSVisitControl::kContinue;
			});
		}
	}
}
