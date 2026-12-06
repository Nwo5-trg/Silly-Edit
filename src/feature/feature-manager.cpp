#include <utils/include.hpp>
#include "feature-manager.hpp"

using namespace geode::prelude;

namespace sillyedit::features {
    FeatureBase* FeatureManager::getFeature(geode::ZStringView id) {
        const auto it = m_features.find(id);

        if (it != m_features.end()) {
            return (*it).second;
        }

        return nullptr;
    }
    const geode::utils::StringMap<FeatureBase*>& FeatureManager::getFeatures() const {
        return m_features;
    }

    void FeatureManager::registerFeature(FeatureBase* feature) {
        if (!std::ranges::contains(m_queuedFeatures, feature)) {
            m_queuedFeatures.push_back(feature);
        }
    }

    void FeatureManager::onEditorInit() {
        for (auto [_, feature] : m_features) {
            feature->onEditor();
        }

        for (auto [_, feature] : m_features) {
            feature->onToggled(feature->enabled());
        }

        this->onEditorUIUpdated(1.0f);
    }
    void FeatureManager::onEditorUIUpdated(float scale) {
        for (auto [_, feature] : m_features) {
            feature->onUIUpdated(scale);
        }
    }
    void FeatureManager::onEditorUpdate() {
        for (auto [_, feature] : m_features) {
            feature->onUpdate();
        }
    }

    void FeatureManager::load() {
        for (auto feature : m_queuedFeatures) {
            m_features[feature->id()] = feature;
            
            feature->init();
        }

        m_queuedFeatures.clear();
    }
}