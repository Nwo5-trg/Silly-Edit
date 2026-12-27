#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorCommandsPopup.hpp>
#include <feature/include.hpp>
#include "utils.hpp"

namespace BetterSelectAll {
    class $feature(BetterSelectAll) {
        void setup() override {
            m_data.condition = SettingCondition::Disable;
        }
        
        void onEditor() override;
    } feature;

    // class $feature_modify(EditorCommandsPopup) {
    //     void onCommand(cocos2d::CCObject* sender);
    // };

    class $setting_category("better-select-all-logo.png"_spr, "Temporarily disaled cuz this needs a rewrite bad");

    // inline Setting<bool> saveState{
    //     "Save State", feature, true, "save toggles for the next time u open the popup"
    // };
    // inline Setting<bool> openPopup{
    //     "Open Popup", feature, true, SettingReload::Pause, "if false doesnt override select all button as u can only use the keybinds for this feature"
    // };
}