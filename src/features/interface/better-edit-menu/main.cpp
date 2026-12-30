#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace BetterEditMenu {
    void EditorUI::recreateEditButtons() {
        auto editMenu = m_fields->editMenu;

        if (!editMenu) {
            return;
        }

        auto out = CCArray::create();

        for (auto button : CCArrayExt<CCNode*>(alpha::editor_tabs::getMode(alpha::editor_tabs::Edit)->getTab("edit")->getNode()->getAllItems())) {
            if (BetterEditMenu::noDefaultMoveButtons) {
                static StringSet map{
                    "move-up-small-button", 
                    "move-down-small-button", 
                    "move-left-small-button", 
                    "move-right-small-button", 
                    "move-up-button", 
                    "move-down-button", 
                    "move-left-button", 
                    "move-right-button", 
                    "move-up-big-button", 
                    "move-down-big-button", 
                    "move-left-big-button", 
                    "move-right-big-button", 
                    "move-up-tiny-button", 
                    "move-down-tiny-button", 
                    "move-left-tiny-button", 
                    "move-right-tiny-button", 
                    "move-up-half-button", 
                    "move-down-half-button", 
                    "move-left-half-button", 
                    "move-right-half-button"
                };

                if (map.contains(button->getID())) {
                    continue;
                }
            }

            if (BetterEditMenu::noDefaultRotateButtons) {
                static StringSet map{
                    "rotate-cw-button", 
                    "rotate-ccw-button", 
                    "rotate-cw-button", 
                    "rotate-ccw-button", 
                    "rotate-cw-45-button", 
                    "rotate-ccw-45-button"
                };

                if (map.contains(button->getID())) {
                    continue;
                }
            }

            if (BetterEditMenu::noDefaultFlipButtons) {
                static StringSet map{
                    "flip-x-button", 
                    "flip-y-button"
                };

                if (map.contains(button->getID())) {
                    continue;
                }
            }

            out->addObject(button);
        }

        editMenu->createButtons(out);
    }





    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<BetterEditMenu::EditorUI>();
        auto fields = self->m_fields.self();

        if (enabled) {
            alpha::editor_tabs::forceEditButtonWidth(32.0f);

            // ripping alphas code :3c
            auto tabNode = alpha::editor_tabs::EditorTab::create();

            fields->editMenu = Setup(EditMenu::create())
                .id("edit-menu"_spr)
                .pos(CCPoint{})
                .parent(tabNode);

            fields->editMenuTab = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit)->createTab("better-edit-menu"_spr, tabNode, ui::sprite("settings-logo.png"_spr), -1000);
            
            auto editTab = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit)->getTab("edit");

            self->addEventListener("update-tab-size-event"_spr, alpha::editor_tabs::Tab::UpdateTabSizeEvent(fields->editMenuTab), [self] (alpha::editor_tabs::EditorTab*, const cocos2d::CCSize&) {
                self->recreateEditButtons();
            });

            self->addEventListener("tab-loaded_event"_spr, alpha::editor_tabs::Tab::TabLoadedEvent(editTab), [self] (alpha::editor_tabs::EditorTab*) {
                self->recreateEditButtons();
            });

            self->addEventListener(alpha::editor_tabs::SetupMoveMenuEvent(), [self] (alpha::editor_tabs::Tab* tab) {
                self->removeEventListener("tab-loaded_event"_spr);

                self->addEventListener("tab-loaded_event"_spr, alpha::editor_tabs::Tab::TabLoadedEvent(tab), [self] (alpha::editor_tabs::EditorTab*) {
                    self->recreateEditButtons();
                });

                self->recreateEditButtons();
            });

            fields->editTabHidden = editTab->isHidden();
            editTab->setHidden(true);

            sillyedit::utils::listenToSetting<bool>(self, "tinker-edit-tab"_spr, TINKER_EDIT_ID, "RedesignedEditTab-enabled", [self] (bool on) {
                self->recreateEditButtons();
            }, Priority::Late);

            self->recreateEditButtons();
        }
        else if (fields->editMenu) {
            alpha::editor_tabs::forceEditButtonWidth(std::nullopt);

            self->removeEventListener("update-tab-size-event"_spr);
            self->removeEventListener("tab-loaded_event"_spr);
            self->removeEventListener("tab-loaded_event"_spr);
            self->removeEventListener("tinker-edit-tab"_spr);

            alpha::editor_tabs::getMode(alpha::editor_tabs::Edit)->getTab("edit")->setHidden(fields->editTabHidden);

            fields->editMenu->removeMeAndCleanup();
            fields->editMenu = nullptr;

            fields->editMenuTab->removeSelf();
            fields->editMenuTab = nullptr;
        }
    }

    void Feature::onUIUpdated(float) {
        auto self = editor::ui<BetterEditMenu::EditorUI>();
        auto fields = self->m_fields.self();

        if (fields->editMenu) {
            fields->editMenu->position();
        }
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        auto self = editor::ui<BetterEditMenu::EditorUI>();
        auto fields = self->m_fields.self();

        if (auto editMenu = self->m_fields->editMenu) {            
            if (name.contains("Move")) {
                editMenu->createMoveShortcuts();
            }
            else if (name.contains("Rotate")) {
                editMenu->createRotationShortcuts();
            }

            self->recreateEditButtons();
        }
    }
}