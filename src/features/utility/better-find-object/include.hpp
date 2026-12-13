#pragma once

#include <Geode/modify/EditorWindowPopup.hpp>
#include <Geode/modify/FindObjectPopup.hpp>
#include <feature/include.hpp>
#include "utils.hpp"

namespace BetterFindObject {
    class $feature(BetterFindObject) {} feature;

    class $feature_modify(EditorWindowPopup) {
        bool initWindow(EditorUI* editorUI, float width, float height, int windowID, int unused);
    };

    class $feature_modify(FindObjectPopup) {
        struct Fields {
            FindMode mode = FindMode::Normal;
            cocos2d::CCLabelBMFont* title = nullptr;
        };

        void onBuildWindowContent();
        void onFieldEnter();
        void onFindStep(cocos2d::CCObject* sender);
        void onSelect(cocos2d::CCObject* sender);
        void onOptions(cocos2d::CCObject* sender);
    };

    class $setting_category("better-find-object-logo.png"_spr, "Find object menu but better idk");
}