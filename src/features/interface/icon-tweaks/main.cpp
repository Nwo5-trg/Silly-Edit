#include <alphalaneous.editortab_api/API.hpp>
#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace IconTweaks {
    void Feature::onEditor() {
        auto self = editor::ui();

        if (!IconTweaks::enabled()) {
            return;
        }

        if (IconTweaks::objectTabIcons) {
            const std::pair<const char*, std::string> tabs[] {
                {"block-tab", IconTweaks::blockTabMode},  {"outline-tab", IconTweaks::outlineTabMode}, {"slope-tab", IconTweaks::slopeTabMode},
                {"hazard-tab", IconTweaks::hazardTabMode}, {"3d-tab", IconTweaks::threedTabMode}, {"portal-tab", IconTweaks::portalTabMode},
                {"monster-tab", IconTweaks::monsterTabMode}, {"pixel-tab", IconTweaks::pixelTabMode}, {"collectible-tab", IconTweaks::collectibleTabMode},
                {"icon-tab", IconTweaks::iconTabMode}, {"deco-tab", IconTweaks::decoTabMode}, {"sawblade-tab", IconTweaks::sawbladeTabMode},
                {"trigger-tab", IconTweaks::triggerTabMode}, {"custom-tab", IconTweaks::customTabMode}
            };

            for (const auto& [name, mode] : tabs) {
                if (mode == "Default") {
                    continue;
                }

                for (int i = 0; i < 2; i++) {
                    auto tab = *Query(self->m_tabsMenu)
                        .byID("alphalaneous.editortab_api/main-menu")
                        .byID(name)
                        .byType<CCMenuItemSpriteExtra>(i)
                        .byType<CCNodeRGBA>();
                
                    if (!tab) {
                        continue;
                    }

                    const auto texture = fmt::format("{}{}.png"_spr, name, mode == "Alt" ? "-alt" : "");
                    
                    auto spr = *ui::sprite(texture);

                    if (!spr || !cocos::isSpriteName(spr, texture.c_str())) {
                        continue;
                    }
                    
                    auto originalIcon = tab->getChildByType<CCNodeRGBA>();

                    if (!originalIcon) {
                        continue;
                    }

                    originalIcon->setVisible(false);

                    Setup(spr)
                        .id("{}"_spr, name)
                        .scale(0.5f)
                        .opacity(150)
                        .pos(originalIcon)
                        .parent(tab);
                }
            }
        }

        if (IconTweaks::hideUIButton) {
            if (auto hideUIButton = *Query(self).byID("undo-menu").byID<CCMenuItemSpriteExtra>("hide-ui-button")) {
                hideUIButton->setNormalImage(
                    CircleButtonSprite::createWithSprite(
                        "eye-on.png"_spr, 1.0f, CircleBaseColor::Green, CircleBaseSize::Tiny
                    )
                );
            }
            
            if (auto showUIButton = *Query(self).byID("show-ui-menu").byID<CCMenuItemSpriteExtra>("show-ui-button")) {
                showUIButton->setNormalImage(
                    Setup(CircleButtonSprite::createWithSprite(
                        "eye-off.png"_spr, 1.0f, CircleBaseColor::Gray, CircleBaseSize::Tiny
                    )).opacity(105)
                );
            }
        }

        if (IconTweaks::viewTabDeathMarkers) {
            if (auto tab = alpha::editor_tabs::getTab("view")->getNode()) {
                if (auto spr = *Query(tab->findItemByID("local-markers-toggle")).byType<ButtonSprite>().byType<CCSprite>(0)) {
                    ui::sprite("local-markers.png"_spr)
                        .id("local-markers"_spr)
                        .scale(1.35f)
                        .pos(spr)
                        .parent(spr->getParent());

                    spr->setVisible(false);
                }
                if (auto spr = *Query(tab->findItemByID("global-markers-toggle")).byType<ButtonSprite>().byType<CCSprite>(0)) {
                    ui::sprite("global-markers.png"_spr)
                        .id("global-markers"_spr)
                        .scale(1.35f)
                        .pos(spr)
                        .parent(spr->getParent());

                    spr->setVisible(false);
                }
                if (auto spr = *Query(tab->findItemByID("marker-labels-toggle")).byType<ButtonSprite>().byType<CCSprite>(0)) {
                    ui::sprite("death-markers.png"_spr)
                        .scale(1.35f)
                        .pos(spr)
                        .parent(spr->getParent());

                    spr->setVisible(false);
                }
            }
        }
    }
}