/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef mozilla_PrecomputedEffectProperties_h
#define mozilla_PrecomputedEffectProperties_h

#include "mozilla/AnimationProperty.h"
#include "nsTArray.h"

namespace mozilla {

namespace dom {
class KeyframeEffect;
}

// An effect of an element whose properties need to be updated, as computed
// from a style worker thread by Gecko_AnimationEffectPropertiesNeedUpdate. A
// list of these is owned by the style system and consumed by
// EffectCompositor::UpdateEffectProperties on the main thread, which must leave
// mProperties empty, since the style system can't run their destructors.
struct PrecomputedEffectProperties {
  // Not a strong reference since this is created off the main thread. This
  // is only compared against the current effects of the element.
  const dom::KeyframeEffect* mEffect = nullptr;
  // The new properties, if mHasProperties is true. Otherwise they need to be
  // computed on the main thread.
  nsTArray<AnimationProperty> mProperties;
  bool mHasProperties = false;
  bool mDependsOnStyle = true;
};

}  // namespace mozilla

#endif  // mozilla_PrecomputedEffectProperties_h
