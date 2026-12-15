#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>

namespace ZoomInput {
    class $feature(ZoomInput) {
        void setup() override {
            m_data.incompatMods = TINKER_EDIT_ID;
            m_data.incompatMessage = "overlaps with tinker animated alerts, u might have to disable those";
        }

        void onToggled(bool enabled) override;
        void onUpdate() override;
    } feature;

    inline constexpr cocos2d::CCSize BASE_ZOOM_INPUT_SIZE = {20.0f, 10.0f};

    class $feature_modify(EditorUI) {
        struct Fields {
            cocos2d::CCMenu* zoomContainer = nullptr;
            geode::TextInput* zoomInput = nullptr;
        };

        void updateZoomInput(float zoom);
        void updateZoomContainer();

        void updateZoom(float zoom, cocos2d::CCPoint center);
    };

    class $feature_modify(LevelEditorLayer) {
        bool init(GJGameLevel* level, bool noUI);
    };

    class $setting_category("zoom-input-logo.png"_spr, "Little input under editor slider that shows you current zoom and lets you type it in");

    inline Setting<int> rounding{
        "Rounding", feature, 3, {0, 7}
    };
    inline Setting<float> scale{
        "Scale", feature, 1.0f, {0.0f, std::nullopt}
    };
    inline Setting<float> offset{
        "Offset", feature, -7.5f
    };
}