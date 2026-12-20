#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>

namespace SelectionUtils {
    class $feature(SelectionUtils) {
        void setup() override {
            m_data.incompatMods = TINKER_EDIT_ID;
            m_data.incompatMessage = "colors might have some quirks with tinker, but nothing too breaking";
        }

        void onEditor() override;
        void onUpdate() override;
    } feature;

    class $feature_modify(EditorUI) {
        struct Fields {
            bool prollySnapping = false;
            cocos2d::CCPoint correctLastTouchPos;
            bool continueSwipeRet = false;
            GameObject* snapObjectRet = nullptr;
        };

        GameObject* getSnapObject();
        cocos2d::CCPoint getSnappedPos(GameObject* obj);
        void snapSelection(GameObject* snapObj);

        static void onModify(auto& self) {
            (void)self.setHookPriorityPre("EditorUI::draw", geode::Priority::Late);
        }
        
        void draw();
    };

    class $setting_category("selection-utils-logo.png"_spr, "A bunch of utils related to selecting objects (wow its almost like thats the name)");

    inline Setting<float> gridSize{
        "Grid Size", feature, 15.0f, {1.0f, std::nullopt}
    };
    inline Setting<cocos2d::ccColor3B> snapObjectColor{
        "Snap Object Color", feature, cocos2d::ccc3(255, 127, 0), "color snap object will be changed to" 
    };
    inline Setting<bool> snapIndicator{
        "Snap Indicator", feature, true, "previews where the snap object will snap to"
    };
    inline Setting<OpacityType> snapIndicatorFill{
        "Snap Indicator Fill", feature, 63, "opacity of snap indicator fill"
    };
    inline Setting<float> snapIndicatorThickness{
        "Snap Indicator Thickness", feature, 1.0f, {0.0f, std::nullopt}
    };
    inline Setting<cocos2d::ccColor3B> selectedObjectColor{
        "Selected Object Color", feature, cocos2d::ccc3(0, 255, 0), "color selected objects (and selection rect) will be changed to"
    };
    inline Setting<float> selectionRectThickness{
        "Selection Rect Thickness", feature, 1.0f, {0.1, std::nullopt} 
    };
    inline Setting<OpacityType> selectionRectFill{
        "Selection Rect Fill", feature, 0, "selection rect fill opacity, 0-255"
    };
    inline Setting<bool> snapIndicatorUseGridSize{
        "Snap Indicator Use Grid Size", feature, false, "instead of using an objects visual size, use the grid size for the snap indicator rect"
    };
    inline Setting<bool> chroma{
        "Chroma", feature, false
    };
}