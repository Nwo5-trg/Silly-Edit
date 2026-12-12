#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>

namespace HideStuff {
    class $feature(NAME) {
        void onEditor() override;
    } feature;

    class $feature_modify(EditorUI) {

    };

    class $feature_modify(LevelEditorLayer) {

    };

    class $setting_category("NAME-logo.png"_spr, "");

    inline Setting<bool> rawr{
        "", feature, true
    };
}