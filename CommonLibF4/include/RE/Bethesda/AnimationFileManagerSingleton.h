#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class BSAnimationGraphManager;

	class hkbAnimationBindingWithTriggers;
	class hkbClipGenerator;
	class hkbContext;

	/**
	 * What a behavior graph's clip generators ask for their animations.
	 */
	class __declspec(novtable) IAnimationClipLoaderSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationClipLoaderSingleton };
		static constexpr auto VTABLE{ VTABLE::IAnimationClipLoaderSingleton };

		virtual ~IAnimationClipLoaderSingleton();  // 00

		// add
		virtual hkbAnimationBindingWithTriggers* GetBindingForClipGeneratorImpl(hkbContext& a_context, hkbClipGenerator& a_clip) = 0;  // 01
		virtual hkbAnimationBindingWithTriggers* GetBindingForDynamicClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) = 0;    // 02 - for a clip loaded on demand
		virtual void                             DeactivateDynamicClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) = 0;       // 03
		virtual hkBool                           CheckLoadingClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) = 0;            // 04 - true when the clip's animation is ready
	};
	static_assert(sizeof(IAnimationClipLoaderSingleton) == 0x8);

	/**
	 * The game's clip loader: the loaded behavior graphs' bindings (through BSBehaviorGraphSwapSingleton) and the
	 * animations it loads on demand.
	 */
	class __declspec(novtable) AnimationFileManagerSingleton :
		public IAnimationClipLoaderSingleton,                  // 00
		public BSTSingletonSDM<AnimationFileManagerSingleton>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationFileManagerSingleton };
		static constexpr auto VTABLE{ VTABLE::AnimationFileManagerSingleton };

		~AnimationFileManagerSingleton() override;  // 00

		// override (IAnimationClipLoaderSingleton)
		hkbAnimationBindingWithTriggers* GetBindingForClipGeneratorImpl(hkbContext& a_context, hkbClipGenerator& a_clip) override;  // 01
		hkbAnimationBindingWithTriggers* GetBindingForDynamicClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) override;    // 02
		void                             DeactivateDynamicClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) override;       // 03
		hkBool                           CheckLoadingClipImpl(hkbContext& a_context, hkbClipGenerator& a_clip) override;            // 04

		/**
		 * The game's instance, made the first time an animation graph needs it; null before.
		 */
		[[nodiscard]] static AnimationFileManagerSingleton* GetSingleton()
		{
			static REL::Relocation<AnimationFileManagerSingleton**> singleton{ REL::RelocationID(908588, 2692245, 908588, 4799537) };  // VR: tested
			return *singleton;
		}

		/**
		 * Sees to the animation files a graph manager waits for. The singleton itself isn't read.
		 */
		void UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& a_manager)
		{
			using func_t = decltype(&AnimationFileManagerSingleton::UpdateForManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(1402044, 2257431) };  // VR: checked
			return func(this, a_manager);
		}
	};
	static_assert(sizeof(AnimationFileManagerSingleton) == 0x10);
}
