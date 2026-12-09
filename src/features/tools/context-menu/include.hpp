#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>
#include "utils.hpp"

// fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode fuck geode 
namespace CM {
    class $feature(ContextMenu) {
        void setup() override {
            m_data.condition = SettingCondition::DesktopOnly;
        }

        void onEditor() override;
    } feature;

    class $feature_modify(EditorUI) {
        struct Fields {
            ContextMenuNode* menu = nullptr;
        };

        void keyDown(cocos2d::enumKeyCodes key, double timestamp);
        void moveObjectCall(EditCommand command);
        bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    };

    class $setting_category("context-menu-logo.png"_spr, "(WIP) Right click on object(s) for a configurable context menu :3");

    inline Setting<bool> selectOnClick{
        "Select On Click", feature, true, "when right clicking on an unselected object, select it instead of the static menu showing"
    };
    inline Setting<float> scaleMultiplier{
        "Scale Multiplier", feature, 1.0f
    };
    inline Setting<bool> scrollAway{
        "Scroll Away", feature, false, "instead of blocking scrolling when context menu is showing, close context menu when scroll is attempted"
    };
    inline Setting<OpacityType> opacity{
        "Opacity", feature, 150
    };
    inline Setting<ModifierType> specialModifier{
        "Special Modifier", feature, ModifierType::Shift, "e.g. changes copy to copy special, scale to scale xy"
    };
        
    #define OPTION(varName, name, defaultEnabled, color, group) \
        inline Setting<std::string> varName { \
            name, feature, defaultEnabled , {"Enabled", "Disabled"} \
        }; \
            inline Setting<cocos2d::ccColor3B> GEODE_CONCAT(varName, Color) { \
                {"Color", std::string{ name } + " Color"}, feature, color \
            }; \
            inline Setting<int> GEODE_CONCAT(varName, Group) { \
                {"Group", std::string{ name } + " Group"}, feature, group , {0, 10} \
            };
    #define OPTION_STATIC(varName, name, defaultEnabled, color, group) \
        inline Setting<std::string> varName { \
            name, feature, defaultEnabled, {"Enabled", "Static Only", "Disabled"}, "static only means option will only appear if no objects are selected" \
        }; \
            inline Setting<cocos2d::ccColor3B> GEODE_CONCAT(varName, Color) { \
                {"Color", std::string{ name } + " Color"}, feature, color \
            }; \
            inline Setting<int> GEODE_CONCAT(varName, Group) { \
                {"Group", std::string{ name } + " Group"}, feature, group , {0, 10} \
            };

    OPTION(editGroup, "Edit Group", "Enabled", Col::Salmon, 0)
    OPTION(editObject, "Edit Object", "Enabled", Col::Blue, 0)
    OPTION(editExtras, "Edit Extras", "Enabled", Col::DarkAqua, 0)
    OPTION(editSpecial, "Edit Special", "Enabled", Col::Teal, 0)

    OPTION_STATIC(createMode, "Create Mode", "Static Only", Col::Blue, 1)
    OPTION_STATIC(editMode, "Edit Mode", "Static Only", Col::Green, 1)
    OPTION_STATIC(deleteMode, "Delete Mode", "Static Only", Col::DarkGray, 1)
    OPTION_STATIC(viewMode, "View Mode", "Static Only", Col::DarkGray, 1)

    OPTION(flipX, "Flip X", "Enabled", Col::Yellow, 2)
    OPTION(flipY, "Flip Y", "Enabled", Col::Yellow, 2)
    OPTION(scale, "Scale", "Enabled", Col::Green, 2)
    OPTION(transform, "Transform", "Enabled", Col::Red, 2)

    OPTION(selectAll, "Select All", "Enabled", Col::LightGray, 3)
    OPTION(deselectAll, "Deselect All", "Enabled", Col::Gray, 3)

    OPTION(deleteSetting, "Delete", "Enabled", Col::DarkGray, 4)
    OPTION(copy, "Copy", "Enabled", Col::LightBlue, 4)
    OPTION(paste, "Paste", "Enabled", Col::Pink, 4)
    OPTION(pasteState, "Paste State", "Enabled", Col::Pink, 4)
    OPTION(duplicate, "Duplicate", "Enabled", Col::Orange, 4)

    OPTION(toggleInvisible, "Toggle Invisible", "Enabled", Col::White, 5)
    OPTION(goToLayer, "Go To Layer", "Enabled", Col::Magenta, 5)

    #undef OPTION
    #undef OPTION_STATIC
}