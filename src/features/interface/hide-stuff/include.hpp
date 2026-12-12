#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <feature/include.hpp>

namespace HideStuff {
    class $feature(HideStuff) {
        void setup() override {
            m_data.defaultEnabled = false;
        }
        
        void onSettingChanged(std::string, GenericSetting*) override;
        void onToggled(bool enabled) override;
    } feature;

    class $feature_modify(EditorUI) {
        void toggleHiddenButtons(bool show);

        void showUI(bool show);
    };

    class $setting_category("hide-stuff-logo.png"_spr, "Hide whatever editor buttons you want, for those too lazy to use happy textures");

    inline Setting<bool> zoomInButton{
        "Zoom In Button", feature, false
    };
    inline Setting<bool> zoomOutButton{
        "Zoom Out Button", feature, false
    };
    inline Setting<bool> undoButton{
        "Undo Button", feature, false
    };
    inline Setting<bool> redoButton{
        "Redo Button", feature, false
    };
    inline Setting<bool> deleteButton{
        "Delete Button", feature, false
    };
    inline Setting<bool> hideUIButton{
        "Hide UI Button", feature, false
    };
    inline Setting<bool> pauseButton{
        "Pause Button", feature, false
    };
    inline Setting<bool> settingsButton{
        "Settings Button", feature, false
    };
    inline Setting<bool> gridControlsButton{
        "Grid Controls Button", feature, false
    };
    inline Setting<bool> editToolsButton{
        "Edit Tools Button", feature, false
    };
    inline Setting<bool> copyPasteButton{
        "Copy Paste Button", feature, false
    };
    inline Setting<bool> editObjectButton{
        "Edit Object Button", feature, false
    };
    inline Setting<bool> pasteColorButton{
        "Paste Color Button", feature, false
    };
    inline Setting<bool> deselectButton{
        "Deselect Button", feature, false
    };
    inline Setting<bool> pasteButton{
        "Paste Button", feature, false
    };
    inline Setting<bool> editGroupButton{
        "Edit Group Button", feature, false
    };
    inline Setting<bool> pasteStateButton{
        "Paste State Button", feature, false
    };
    inline Setting<bool> goToLayerButton{
        "Go To Layer Button", feature, false
    };
    inline Setting<bool> copyButton{
        "Copy Button", feature, false
    };
    inline Setting<bool> editSpecialButton{
        "Edit Special Button", feature, false
    };
    inline Setting<bool> copyValuesButton{
        "Copy Values Button", feature, false
    };
    inline Setting<bool> hsvButton{
        "HSV Button", feature, false
    };
}