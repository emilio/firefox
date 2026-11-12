/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef mozilla_PrecomputedEffectProperties_h
#define mozilla_PrecomputedEffectProperties_h

#include "mozilla/Maybe.h"
#include "mozilla/dom/KeyframeEffect.h"
#include "nsTArray.h"

namespace mozilla {

// The effects of an element whose properties need to be updated, as computed
// from a style worker thread by Gecko_AnimationEffectPropertiesNeedUpdate, and
// consumed by EffectCompositor::UpdateEffectProperties on the main thread.
// Effects of the element not listed here don't need to be updated.
struct PrecomputedEffectProperties {
  struct Entry {
    // Not a strong reference since this is created off the main thread. This
    // is only compared against the current effects of the element.
    const dom::KeyframeEffect* mEffect = nullptr;
    // The new properties, if they could be computed off the main thread.
    Maybe<nsTArray<AnimationProperty>> mProperties;
    bool mDependsOnStyle = true;
  };
  nsTArray<Entry> mEntries;
};

}  // namespace mozilla

#endif  // mozilla_PrecomputedEffectProperties_h
