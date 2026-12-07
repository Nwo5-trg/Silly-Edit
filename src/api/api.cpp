#define GEODE_DEFINE_EVENT_EXPORTS
#include "../../../include/include.hpp"
#include <feature/include.hpp>

using namespace geode::prelude;

namespace nwo5::sillyedit {
    void toggleFeature(geode::ZStringView id, bool enable, Mod* mod) {
        if (auto feature = FeatureManager::get()->getFeature(id)) {
            feature->setEnabled(enable, mod);
        }
    }

    bool featureEnabled(geode::ZStringView id) {
        if (auto feature = FeatureManager::get()->getFeature(id)) {
            return feature->enabled();
        }

        return false;
    }
    bool featureForceDisabled(geode::ZStringView id) {
        if (auto feature = FeatureManager::get()->getFeature(id)) {
            return feature->forceDisabled();
        }

        return false;
    }
};