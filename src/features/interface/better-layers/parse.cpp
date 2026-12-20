#include <alphalaneous.level-storage-api/LevelStorageAPI.hpp>
#include "include.hpp"

using namespace geode::prelude;

namespace BetterLayers {
    void LayerSettings::importSettings() {
        this->reset();
        
        const auto json = alpha::level_storage::getSavedValue<matjson::Value>(editor::layer(), "layer-settings");

        if (auto res = json.get("focused"); res.isOk() && res.unwrap().isExactlyUInt()) {
            m_focusedLayer = res.unwrap().asUInt().unwrap();
        }
        if (auto res = json.get("opacity"); res.isOk() && res.unwrap().isExactlyUInt()) {
            m_defaultOpacity = res.unwrap().asUInt().unwrap();
        }

        for (const auto& layerObj : json) {
            if (!layerObj.isObject() || !layerObj.getKey().has_value()) {
                continue;
            }

            const auto layer = utils::numFromString<short>(layerObj.getKey().value()).unwrapOrDefault();

            if (const auto& res = layerObj.get("hidden"); res.isOk() && res.unwrap().isBool()) {
                m_layerMap[layer].hidden = res.unwrap().asBool().unwrap();
            }
            if (const auto& res = layerObj.get("opacity"); res.isOk() && res.unwrap().isExactlyUInt()) {
                m_layerMap[layer].opacity = res.unwrap().asUInt().unwrap();
            }
        }
    }

    void LayerSettings::exportSettings() {
        matjson::Value json;

        if (m_focusedLayer.has_value()) {
            json["focused"] = m_focusedLayer.value();
        }
        if (m_defaultOpacity.has_value()) {
            json["opacity"] = m_defaultOpacity.value();
        } 

        for (int i = 0; i < m_layerMap.size(); i++) {
            const auto& state = m_layerMap[i];

            if (!state.hidden && !state.opacity.has_value()) {
                continue;
            }

            auto& layerObj = json[fmt::to_string(i)];

            if (state.hidden) {
                layerObj["hidden"] = state.hidden;
            }
            if (state.opacity.has_value()) {
                layerObj["opacity"] = state.opacity.value();
            }
        }

        alpha::level_storage::setSavedValue(editor::layer(), "layer-settings", json);
    }
}