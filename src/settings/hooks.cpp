#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <utils/include.hpp>
#include "popup.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static auto getSettingsPopup() {
    return static_cast<sillyedit::settings::SettingsPopup*>(CCDirector::get()->getRunningScene()->getChildByID("settings-popup"_spr));
}

class $modify(LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) {
            return false;
        }

        nwo5::utils::setupKeybind(this, "General-open-settings", [this] (const Keybind&, bool down, bool repeat, double) {
            if (down && !repeat) {
                if (auto popup = getSettingsPopup()) {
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
    static void onModify(auto& self) {
        (void)self.setHookPriorityAfterPost("EditorPauseLayer::init", TINKER_EDIT_ID);
    }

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

        ui::button(
            ui::buttonBG(
                ui::sprite(
                    fmt::format(
                        "settings-button-{}.png"_spr, 
                        string::toLower(sillyedit::settings::logoTexture)
                    )
                ),
                "Sillyedit",
                "sillyFont.fnt"_spr,
                sillyedit::settings::boringSettingsButtonBG ? "boring-settings-button-background.png"_spr : "settings-button-background.png"_spr
            )
                // yoinked from tinker
                .absoluteSize(82.0f, 26.0f)
                .padding(Padding::symmetric(8.0f, 2.0f))
                .gap(4.0f)
                .nodeScale(0.425f)
                .nodeAlignment(ButtonBackgroundSprite::NodeAlignment::Right),
            [] (auto) {
                sillyedit::settings::SettingsPopup::create()->show();
            }
        )
            .id("se-settings-button"_spr)
            // lol
            .order(1001)
            .parent(menu);

        auto tinkerVersionLabel = this->getChildByID("version-label"_tinker);

        auto versionLabel = *ui::label(fmt::format("sillyedit: {}", Mod::get()->getVersion().toVString()), Font::Chat)
            .id("version-label"_spr)
            .anchor(Anchor::BottomRight)
            .opacity(125)
            .scaleHeightToFit(6.5f)
            .pos(tinkerVersionLabel ? ui::pos(tinkerVersionLabel) + CCPoint{0.0f, 10.0f} : ui::bottomRight(this, -5.0f))
            .parent(this);

        versionLabel->runAction(CCRepeatForever::create(CCSequence::create(CallFuncExt::create([self = versionLabel] {
            self->setColor(misc::getChroma<ccColor3B>(sillyedit::settings::sayoDeviceSensitivity, 0.0f, 0.25f));
        }), nullptr)));

        return true;
    }
};

$on_mod(Loaded) {
    ModPopupUIEvent().listen([] (FLAlertLayer* popup, std::string_view modID, std::optional<Mod*> mod) {
        if (modID != GEODE_MOD_ID) {
            return;
        }

        if (auto settingsButton = static_cast<CCMenuItemSpriteExtra*>(popup->getChildByIDRecursive("settings-button"))) {
            settingsButton->m_pfnSelector = nullptr;
            settingsButton->addActivateCallback([] (auto) {
                if (!getSettingsPopup()) {
                    sillyedit::settings::SettingsPopup::create()->show();
                }
            });
        }
    }).leak();
}