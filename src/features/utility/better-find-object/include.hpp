#pragma once

#include <Geode/modify/EditorWindowPopup.hpp>
#include <Geode/modify/FindObjectPopup.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>

namespace BetterFindObject {
    class $feature(BetterFindObject) {
        void onToggled(bool) override;
        void onSettingChanged(std::string, GenericSetting*) override;
    } feature;

    class $feature_modify(EditorWindowPopup) {
        bool initWindow(EditorUI* editorUI, float width, float height, int windowID, int unused);
    };

    class $feature_modify(FindObjectPopup) {
        struct Fields {
            cocos2d::CCLabelBMFont* title = nullptr;
            geode::TextInput* input = nullptr;
            geode::Label* foundObjectsLabel = nullptr;
            geode::Toggler* findTargetToggle = nullptr;
            std::vector<geode::Toggler*> typeToggles;

            int foundObjectIndex;
            std::vector<std::vector<GameObject*>> foundObjects;

            nwo5::editor::trigger::InputType type = nwo5::editor::trigger::InputType::Group;

            bool updatingOriginal = false;
        };

        static constexpr float WIDTH = 275.0f;
        static constexpr float HEIGHT = 150.0f;
        static constexpr float TOGGLER_SIZE = 20.0f;
        static constexpr float LABEL_GAP = 5.0;
        static constexpr cocos2d::CCSize LABEL_BOX {40.0f, 17.5f};
        static constexpr float VANILLA_OFFSET = 15.0f;
        static constexpr float PADDING = 15.0f;

        void updateSearch();
        void showCurrentIndex();
        void setType(nwo5::editor::trigger::InputType type, geode::Toggler* toggler);
        void updateLabel();

        static void onModify(auto& self) {
            (void)self.setHookPriority("FindObjectPopup::onFieldEnter", geode::Priority::Replace);
            (void)self.setHookPriority("FindObjectPopup::onFindStep", geode::Priority::Replace);
            (void)self.setHookPriority("FindObjectPopup::onOptions", geode::Priority::Replace);
        }

        void valueDidChange(int property, float value);
        void onBuildWindowContent();
        void onFieldEnter();
        void onFindStep(cocos2d::CCObject* sender = misc::CCTag::create(2));
        void onOptions(cocos2d::CCObject* sender);
    };

    class $setting_category("better-find-object-logo.png"_spr, "Find object menu but better idk");

    inline Setting<bool> logicalAnd{
        "Logical And", feature, false, "when providing multiple ids, treat it as all ids need to match instead of any (only rly useful in find group mode)"
    };
    inline Setting<std::string> targetSearchMode{
        "Target Search Mode", feature, "All", {"All", "Primary", "Secondary", "All Targets", "Primary Input", "Secondary Input", "All Inputs"}, "u can read a bit more abt these if u look at https://github.com/Nwo5-trg/Nwo5-Silly-API/blob/main/include/editor/trigger.hpp"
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
    inline Setting<bool> liveUpdateSearch{
        "Live Update Search", feature, false, "update search as your typing, will prolly be slow on high object levels"
    };
}