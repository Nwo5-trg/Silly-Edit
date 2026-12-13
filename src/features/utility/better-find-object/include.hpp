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
            geode::TextInput* input = nullptr;
            geode::Label* foundObjectsLabel = nullptr;
            int foundObjectIndex;
            std::vector<std::vector<GameObject*>> foundObjects;
            bool updatingOriginal = false;
        };

        void updateSearch();

        static void onModify(auto& self) {
            (void)self.setHookPriority("FindObjectPopup::onFieldEnter", geode::Priority::Replace);
            (void)self.setHookPriority("FindObjectPopup::onFindStep", geode::Priority::Replace);
            (void)self.setHookPriority("FindObjectPopup::onOptions", geode::Priority::Replace);
        }

        void valueDidChange(int property, float value);
        void onBuildWindowContent();
        void onFieldEnter();
        void onFindStep(cocos2d::CCObject* sender);
        void onOptions(cocos2d::CCObject* sender);
    };

    class $setting_category("better-find-object-logo.png"_spr, "Find object menu but better idk");

    inline Setting<bool> logicalAnd{
        "Logical And", feature, false, "when providing multiple ids, treat it as all ids need to match instead of any (only rly useful in find group mode)"
    };
    inline Setting<std::string> searchMode{
        "Search Mode", feature, "All", {"All", "Primary", "Secondary", "All Targets", "Primary Input", "Secondary Input", "All Inputs"}, "u can read a bit more abt these if u look at https://github.com/Nwo5-trg/Nwo5-Silly-API/blob/main/include/editor/trigger.hpp"
    };
    inline Setting<bool> includeCurrentSelection{
        "Include Current Selection", feature, false, "whether to *not* deselect current selection before searching"
    };
    inline Setting<bool> useSelectionAsFilter{
        "Use Selection As Filter", feature, true, "only search for objects in selection if this is enabled (if no objs are selected then search all objs)"
    };
    inline Setting<float> clustering{
        "Clustering", feature, 90.0f, {0.0f, 300.0f}, "clustering distance for find menu, set to 0 to disable clustering"
    };
    inline Setting<bool> moveCameraToSelection{
        "Move Camera To Selection", feature, true
    };
    inline Setting<float> zoomLimit{
        "Camera Zoom Limit", feature, 0.25f, {0.0f, std::nullopt}, "how far the camera can zoom out if move to selection is enabled"
    };
}