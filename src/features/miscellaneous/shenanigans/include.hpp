#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>

namespace Shenanigans {
    class $feature(Shenanigans) {
        void setup() override {
            m_data.defaultEnabled = false;
        };

        void onEditor() override;
        void onSettingChanged(std::string name, GenericSetting*) override;
    } feature;

    class $feature_modify(EditorUI) {
        struct Fields {
            bool altDownRet = false;
            cocos2d::CCSize defaultGridSize;
        };

        void constrainGameLayerPosition(float x, float y);
    };

    class $setting_category("shenanigans-logo.png"_spr, "some hackier features that some ppl may or may not like");

    inline Setting<bool> alwaysSingleSelect{
        "Always Single Select", feature, false, "clicking on a selected object with multiple objects selected, will deselect all but that object"
    };
    inline Setting<bool> clickEmptyToDeselect{
        "Click Empty To Deselect", feature, false, "clicking on blank space in editor deselects current selection"
    };
    inline Setting<bool> noAltDuplicate{
        "No Alt Duplicate", feature, false, "dont duplicate objects when alt dragging"
    };
    inline Setting<bool> noConstrainPosition{
        "No Constrain Position", feature, false, "use at ur own risk idk if this is a good hacky workaround uwu"
    };
}