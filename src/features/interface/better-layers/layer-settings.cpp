#include "include.hpp"

using namespace geode::prelude;

namespace BetterLayers {
    void LayerSettings::reset() {
        this->unsetFocusedLayer();
        this->unsetDefaultOpacity();

        m_layerMap.fill({std::nullopt, false});
    }
    
    LayerSettings* LayerSettings::get() {
        static LayerSettings inst;
        return &inst;
    }
    
    bool LayerSettings::layerHasState(short layer) const {
        return m_layerMap[layer].hidden || m_layerMap[layer].opacity.has_value();
    }

    void LayerSettings::setFocusedLayer(short layer) {
        m_focusedLayer = layer;
    }
    void LayerSettings::unsetFocusedLayer() {
        m_focusedLayer = std::nullopt;
    }
    std::optional<short> LayerSettings::getFocusedLayer() const {
        return m_focusedLayer;
    }

    void LayerSettings::setDefaultOpacity(unsigned char opacity) {
        m_defaultOpacity = opacity;
    }
    void LayerSettings::unsetDefaultOpacity() {
        m_defaultOpacity = std::nullopt;
    }
    std::optional<unsigned char> LayerSettings::getDefaultOpacity() {
        return m_defaultOpacity;
    }

    void LayerSettings::setLayerHidden(int layer, bool hidden) {
        m_layerMap[layer].hidden = hidden;
    }
    bool LayerSettings::isLayerHidden(int layer) const {
        return m_layerMap[layer].hidden;
    }
    void LayerSettings::setLayerOpacity(int layer, unsigned char opacity) {
        m_layerMap[layer].opacity = opacity;
    }
    void LayerSettings::unsetLayerOpacity(int layer) {
        m_layerMap[layer].opacity = std::nullopt;
    }
    std::optional<unsigned char> LayerSettings::getLayerOpacity(int layer) const {
        return m_layerMap[layer].opacity;
    }

    unsigned char LayerSettings::opacityForObject(unsigned char unmodifiedOpacity, GameObject* obj) {
        if (!unmodifiedOpacity) {
            return unmodifiedOpacity;
        }

        const auto layer = obj->m_editorLayer;
        const auto layer2 = obj->m_editorLayer2;

        if (this->isLayerHidden(layer) || this->isLayerHidden(layer2)) {
            return 0;
        }
        
        float opacity = static_cast<float>(unmodifiedOpacity);
        
        const auto canSelectLayer = sillyedit::utils::canSelectLayerFast(obj, editor::layer()->m_currentLayer);

        // undo robtops thing
        if (!canSelectLayer) {
            opacity *= (255.0f / 50.0f);
        }

        std::optional<float> layerOpacity = std::nullopt;

        // checking first cuz (i atleast) use editor layer 2 as a way of grouping objs from multiple layers into 1 thing
        if (const auto layerOpacityRes2 = this->getLayerOpacity(layer2); layer2 && layerOpacityRes2.has_value()) {
            layerOpacity = layerOpacityRes2.value();
        }
        else if (const auto layerOpacityRes = this->getLayerOpacity(layer); layerOpacityRes.has_value()) {
            layerOpacity = layerOpacityRes.value();
        }

        if (layerOpacity.has_value()) {
            opacity = std::clamp(opacity / (255.0f / layerOpacity.value()), 0.0f, 255.0f);
        }

        if (const auto res = this->getFocusedLayer(); res.has_value() && layer != res.value() && (!layer2 || layer2 != res.value())) {
            return sillyedit::utils::modifyOpacity(opacity, BetterLayers::unfocusedLayerOpacity);
        }

        if (!canSelectLayer) {
            return sillyedit::utils::modifyOpacity(opacity, m_defaultOpacity.value_or(BetterLayers::layerOpacity));
        }

        return static_cast<unsigned char>(std::clamp(opacity, 0.0f, 255.0f));
    }
}