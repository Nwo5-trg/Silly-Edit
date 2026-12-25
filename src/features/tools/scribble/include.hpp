#pragma once

#include <alphalaneous.editortab_api/API.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>
#include "utils.hpp"

namespace Scribble {
    class $feature(Scribble) {
        void onEditor() override;
        void onUpdate() override;
        void onUIUpdated(float) override;
        void onToggled(bool enabled) override;
    } feature;

    class $feature_modify(LevelEditorLayer) {
        std::string getLevelString();
    };

    class $feature_modify(EditorUI) {
        struct Fields {
            ScribbleMenu* scribbleMenu = nullptr;
            alpha::editor_tabs::Tab* scribbleTab = nullptr;
            bool scribbleTouch = false;
            cocos2d::CCPoint scribbleTouchPos;
        };

        bool handleEditorAction(int action, bool down, double timestamp);
    };

    class $setting_category("scribble-logo.png"_spr, "(WIP) Draw stuff on editor :3");

    inline Setting<bool> accurateBrushPreview{
        "Accurate Brush Preview", feature, false, "show brush preview as a rect instead of a circle"
    };
    inline Setting<bool> showInPlaytest{
        "Show In Playtest", feature, false
    };
}