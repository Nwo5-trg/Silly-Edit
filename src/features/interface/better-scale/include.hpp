#pragma once

#include <Geode/modify/GJScaleControl.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>

namespace BetterScale {
    class $feature(BetterScale) {
        void setup() override {
            m_data.reload = SettingReload::Editor;
            m_data.incompatMods = TINKER_EDIT_ID;
            m_data.incompatMessage = "with tinkers improved controls enabled, functionality gets limited to only scale shortcuts, custom size/offset work if tinkers scale with zoom is disabled";
        }
    } feature;

    class $feature_modify(GJScaleControl) {
        struct Fields {
            std::vector<cocos2d::CCNode*> scaleNodes;
            std::vector<cocos2d::CCNode*> scaleXYNodes;

            geode::TextInput* scaleInput = nullptr;
            geode::TextInput* scaleXInput = nullptr;
            geode::TextInput* scaleYInput = nullptr;

            std::vector<float> shortcuts;
            cocos2d::CCMenu* shortcutsMenu = nullptr;
            cocos2d::CCMenu* shortcutsXMenu = nullptr;
            cocos2d::CCMenu* shortcutsYMenu = nullptr;

            cocos2d::CCMenu* extrasMenu = nullptr;

            bool tinkerLoaded = false;
        };

        static constexpr cocos2d::CCSize INPUT_SIZE = {35.0f, 15.0f};
        static constexpr float LABEL_SCALE = 0.75f;

        static constexpr float SHORTCUT_SIZE = 20.0f;
        static constexpr float SHORTCUT_SPACE = 30.0f;
        static constexpr float SHORTCUT_GAP = 5.0f;

        static constexpr float EXTRAS_BUTTON_SIZE = 30.0f;
        static constexpr float EXTRAS_GAP = 5.0f;

        static constexpr float LOCK_HEIGHT = 80.0f;
        static constexpr float CONTAINER_Y_HEIGHT = 60.0f;
        static constexpr float LOCK_XY_HEIGHT = 140.0f;

        static constexpr float TINKER_LOCK_HEIGHT = LOCK_HEIGHT + 20.0f;
        static constexpr float TINKER_CONTAINER_Y_HEIGHT = CONTAINER_Y_HEIGHT + 20.0f;
        static constexpr float TINKER_LOCK_XY_HEIGHT = LOCK_XY_HEIGHT + 20.0f;

        static void onModify(auto& self) {
            (void)self.setHookPriorityAfterPost("GJScaleControl::init", TINKER_EDIT_ID);
        }

        void customScale(float scale, ObjectScaleType type);
        void updateShortcuts();
        void updateInputValues();
        void updateCustomNodes();

        bool init();
        void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    };

    class $feature_modify(EditorUI) {
        struct Fields {
            float controlScale = 1.0f;
            cocos2d::CCPoint controlPos;
        };
        
        void activateScaleControl(cocos2d::CCObject* sender);
        void updateScaleControl();
    };

    class $setting_category("better-scale-logo.png"_spr, "Very opinionated scale input with *colors*");

    inline Setting<bool> scaleShortcuts{
        "Scale Shortcuts", feature, true, SettingReload::Editor
    };
    inline Setting<std::string> shortcutsString{
        "Shortucts String", feature, std::string{"0.25,0.5,1,2,4"}, SettingReload::Editor, "seperate scales with commas"
    };
    inline Setting<bool> allowNegative{
        "Allow Negative", feature, false, "dont use abs for negative scales"
    };
    inline Setting<bool> newLockTexture{
        "New Lock Texture", feature, true, SettingReload::Editor
    };
    inline Setting<bool> switchModeButton{
        "Switch Mode Button", feature, true, SettingReload::Editor
    };
    inline Setting<float> controlSize{
        "Control Size", feature, 0.75f, {0.1f, std::nullopt}, "multiplies scale control size"
    };
    inline Setting<bool> lockControlSize{
        "Lock Control Size", feature, false, "treats control size as a static scale that doesnt change with zoom"
    };
    inline Setting<float> controlOffset{
        "Control Offset", feature, 40.0f, "y offset from default control position"
    };
}