/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef mozilla_dom_AnimationPerformanceWarning_h
#define mozilla_dom_AnimationPerformanceWarning_h

#include <initializer_list>

#include "nsStringFwd.h"
#include "nsTArray.h"

namespace mozilla {

// Represents the reason why we can't run the CSS property on the compositor.
struct AnimationPerformanceWarning {
  enum class Type : uint8_t {
    None,
    ContentTooLarge,
    ContentTooLargeArea,
    NonScalingStroke,
    TransformSVG,
    TransformFrameInactive,
    TransformIsBlockedByImportantRules,
    OpacityFrameInactive,
    HasRenderingObserver,
    HasCurrentColor,
    MaybeAnchorOrAncestorOf,
  };

  // Represents the absence of a warning.
  AnimationPerformanceWarning() = default;

  explicit AnimationPerformanceWarning(Type aType) : mType(aType) {
    MOZ_ASSERT(mType != Type::None);
  }

  AnimationPerformanceWarning(Type aType,
                              std::initializer_list<int32_t> aParams)
      : mType(aType) {
    MOZ_ASSERT(mType != Type::None);
    mParams.AppendElements(aParams.begin(), aParams.size());
  }

  // Indicates why this property could not be animated on the compositor, or
  // None if there's no warning.
  Type mType = Type::None;

  // Optional parameters that may be used for localization.
  CopyableTArray<int32_t> mParams;

  bool ToLocalizedString(nsAString& aLocalizedString) const;

  bool operator==(const AnimationPerformanceWarning& aOther) const {
    return mType == aOther.mType && mParams == aOther.mParams;
  }
  bool operator!=(const AnimationPerformanceWarning& aOther) const {
    return !(*this == aOther);
  }
};

}  // namespace mozilla

#endif  // mozilla_dom_AnimationPerformanceWarning_h
