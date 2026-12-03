#include <utils/include.hpp>
#include "include.hpp"

enum class HideWithPlaytestType {
    Default,
    DBlock
};

static constexpr auto createTypeArray() {
    std::array<HideWithPlaytestType, editor::constants::MAX_OBJECT_ID + 1> arr;
    arr.fill(HideWithPlaytestType::Default);

    arr[ObjectID::AllowWaveDragModifier] = HideWithPlaytestType::DBlock;
    arr[ObjectID::StopJumpBufferModifier] = HideWithPlaytestType::DBlock;
    arr[ObjectID::StopDashModifier] = HideWithPlaytestType::DBlock;
    arr[ObjectID::AllowHeadCollisionModifier] = HideWithPlaytestType::DBlock;
    arr[ObjectID::GravityFlipModifier] = HideWithPlaytestType::DBlock;

    return arr;
}

namespace sillyedit::shared {
    unsigned char hideWithPlaytestOpacityForObject(unsigned char opacity, GameObject* obj) {
        static auto arr = createTypeArray();

        if (HideWithPlaytest::hideTriggers.get() && sillyedit::utils::isTriggerFast(obj)) {
            return sillyedit::utils::modifyOpacity(opacity, HideWithPlaytest::triggerOpacity.get());
        }
        
        switch (arr[obj->m_objectID]) {
            case HideWithPlaytestType::Default: {
                return opacity;
            }
            case HideWithPlaytestType::DBlock: {
                return sillyedit::utils::modifyOpacity(opacity, HideWithPlaytest::specialBlockOpacity.get());
            }
        }
    }
};