#pragma once

#include <alphalaneous.editortab_api/API.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>
#include "utils.hpp"

namespace Scribble {
    class $feature(Scribble) {
        void onEditor() override;
        void onUIUpdated(float) override;
        void onToggled(bool enabled) override;
    } feature;

    class $feature_modify(EditorUI) {
        struct Fields {
            ScribbleMenu* scribbleMenu = nullptr;
            alpha::editor_tabs::Tab* scribbleTab = nullptr;
        };
    };

    class $setting_category("scribble-logo.png"_spr, "Draw stuff on editor :3");
}