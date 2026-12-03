#pragma once

#include <nwo5.silly-api/include.hpp>

namespace sillyedit::settings {
    template<typename>
    class Setting;
}

namespace sillyedit::utils {
    constexpr unsigned char modifyOpacity(unsigned char opacity, unsigned char by) {
        return by ? static_cast<unsigned char>(std::clamp(opacity / (255.0f / by), 0.0f, 255.0f)) : 0;
    }

    std::pair<float, float> getChromaSettings();

    template<typename T = cocos2d::ccColor4F, typename U = float>
    auto getChroma(U offset = 0.0f) {
        const auto [speed, saturation] = getChromaSettings();

        return nwo5::utils::getChroma<T, U>(speed, offset, saturation);
    }

    bool isProbablierObjectString(std::string_view str);

    bool triggerHasBodyOffset(int id);

    GEODE_INLINE constexpr float pointDistanceSQFast(float x1, float x2, float y1, float y2) {
        return (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
    }

    // these help *a lot* btw
    inline constexpr auto localTriggerInfoArray = nwo5::editor::trigger::impl::createTriggerInfoArray();
    GEODE_INLINE inline bool isTriggerFast(GameObject* obj) {
        return obj->m_classType == GameObjectClassType::Effect && (obj->m_isTrigger || localTriggerInfoArray[std::min(obj->m_objectID, nwo5::editor::constants::MAX_OBJECT_ID)].isTrigger());
    }
    GEODE_INLINE inline bool canSelectLayerFast(GameObject* obj, int currentLayer) {
        if (currentLayer == nwo5::editor::constants::ALL_LAYERS) {
            return true;
        }

        if (obj->m_editorLayer == currentLayer) {
            return true;
        }
        else if (const auto layer2 = obj->m_editorLayer2; layer2 && layer2 == currentLayer) {
            return true;
        }

        return false;
    }

    // remind me to js move this to selection utils or smth cuz its only used there anyway and its dumb and stupod
    CCTextInputNode* findUITextInputs(cocos2d::CCPoint pos);
}