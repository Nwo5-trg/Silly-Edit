#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <utils/include.hpp>
#include "popup.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) {
            return false;
        }

        nwo5::utils::setupKeybind(this, "General-open-settings", [this] (const Keybind&, bool down, bool repeat, double) {
            if (down && !repeat) {
                if (auto popup = static_cast<sillyedit::settings::SettingsPopup*>(CCDirector::get()->getRunningScene()->getChildByID("settings-popup"_spr))) {
                    popup->onClose(nullptr);
                }
                else {
                    sillyedit::settings::SettingsPopup::create()->show();
                }
            }
        });

        this->addEventListener(ScrollWheelEvent(), [] (double, double) {
            if (CCDirector::get()->getRunningScene()->getChildByID("settings-popup"_spr)) {
                sillyedit::utils::shouldBlockScrolling() = true;
            }
        }, Priority::Early);

        return true;
    }
};

class $modify(SettingsEditorPauseLayer, EditorPauseLayer) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) {
            return false;
        }

        if (!sillyedit::settings::showSettingsButton) {
            return true;
        }

        auto menu = this->getChildByID("settings-menu");

        if (!menu) {
            return true;
        }

        auto bg = *ui::buttonBG(
            ui::sprite(
                fmt::format(
                    "settings-button-{}.png"_spr, 
                    string::toLower(sillyedit::settings::settingsButtonTexture)
                )
            ),
            "Sillyedit",
            Font::BigFont,
            sillyedit::settings::boringSettingsButtonBG ? "boring-settings-button-background.png"_spr : "settings-button-background.png"_spr
        )
            // yoinked from tinker
            .absoluteSize(82.0f, 26.0f)
            .padding(Padding::symmetric(8.0f, 2.0f))
            .gap(4.0f)
            .nodeScale(0.425f)
            .nodeAlignment(ButtonBackgroundSprite::NodeAlignment::Right);
        
        ui::button(bg, [] (auto) {
            sillyedit::settings::SettingsPopup::create()->show();
        })
            .id("se-settings-button"_spr)
            // lol
            .order(1001)
            .parent(menu);

        // bg->getLabel()->runAction(CCRepeatForever::create(CCSequence::create(CallFuncExt::create([self = bg->getLabel()] {
        //     self->setColor(misc::getChroma<ccColor3B>(sillyedit::settings::sayoDeviceSensitivity, 0.0f, 0.15f));
        // }), nullptr)));

        return true;
    }
};