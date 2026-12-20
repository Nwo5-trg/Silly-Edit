#pragma once

#include <Geode/modify/EditorWindowPopup.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/CustomizeObjectLayer.hpp>
#include <feature/include.hpp>

namespace Shenanigans {
    class $feature(Shenanigans) {
        void setup() override {
            m_data.defaultEnabled = false;
        };

        void onEditor() override;
        void onSettingChanged(std::string name, GenericSetting*) override;
    } feature;

    class $feature_modify(EditorWindowPopup) {
        bool initWindow(EditorUI* editorUI, float width, float height, int windowID, int unused);
    };

    class $feature_modify(EditorUI) {
        struct Fields {
            bool altDownRet = false;
            cocos2d::CCSize defaultGridSize;

            struct Click {
                asp::Instant time;
                cocos2d::CCPoint location;
            };
            std::optional<Click> lastClick = std::nullopt;
            bool canDoubleClick = false;
        };

        void constrainGameLayerPosition(float x, float y);
    };

    class $feature_modify(CustomizeObjectLayer) {
        bool init(GameObject* object, cocos2d::CCArray* objects);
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
    inline Setting<bool> bypassEditorWindowScale{
        "Bypass Editor Window Scale", feature, false, "allow editor windows to be scaled larger and smaller than normal"
    };
    inline Setting<bool> doubleClickEdit{
        "Double Click Edit", feature, false, "double click on an object to edit object (tracks click time from mouse down,s but only shows popup on mouse up as to not conflict with always single select, double clicks are within 0.5 seconds of eachother)"
    };
    inline Setting<ModifierType> doubleClickModifier{
        "Double Click Edit Modifier", feature, ModifierType::Shift, "instead of edit object, edit group (or vice versa)"
    };
    inline Setting<bool> doubleClickEditGroup{
        "Double Click Edit Group", feature, false, "insted of double click editing object, it edits group, and the modifier does the opposite"
    };
    inline Setting<bool> autoEditText{
        "Auto Edit Text", feature, false, "go to the text menu when clicking edit object on text"
    };
}