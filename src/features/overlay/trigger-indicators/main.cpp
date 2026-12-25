#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace TriggerIndicators {
    void Feature::onEditor() {
        auto self = editor::layer();

        self->addEventListener(ObjectsChangedEvent(), [] () {
            if (TriggerIndicators::enabled()) {
                IndicatorManager::get()->updateTriggerList();
            }
        });
    }

    void Feature::onUpdate() {
        if (TriggerIndicators::enabled()) {
            IndicatorManager::get()->draw();
        }
    }

    void Feature::onToggled(bool enabled) {
        if (enabled) {
            IndicatorManager::get()->updateBlacklist();
            IndicatorManager::get()->updateTriggerList();
        }
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        if (TriggerIndicators::enabled()) {
            IndicatorManager::get()->updateBlacklist();
            IndicatorManager::get()->updateTriggerList();
        }
    }
}