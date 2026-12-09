#include <alphalaneous.editortab_api/API.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace BetterEditMenu {
    void EditorPauseLayer::onResume(cocos2d::CCObject* sender) {
        if (BetterEditMenu::enabled() && editor::ui<BetterEditMenu::EditorUI>()->m_fields->editMenu) {
            GameManager::get()->setGameVariable(GameVar::LegacyMoveMenu, true);
        }

        GD::EditorPauseLayer::onResume(sender);
    }





    void EditorUI::recreateButtonTabs() {
        if (BetterEditMenu::enabled() && m_fields->editMenu) {
            GameManager::get()->setGameVariable(GameVar::LegacyMoveMenu, true);
        }

        GD::EditorUI::recreateButtonTabs();
    }
    void Feature::onEditor() {
        auto self = editor::ui<BetterEditMenu::EditorUI>();

        self->addEventListener(alpha::editor_tabs::Tab::SwitchTabEvent(alpha::editor_tabs::getTab("edit")), [self] (bool show) {
            auto editMenu = self->m_fields->editMenu;

            if (!editMenu) {
                return;
            }
            
            editMenu->setVisible(show);

            auto out = CCArray::create();

            for (auto button : CCArrayExt<CCNode*>(alpha::editor_tabs::getTab("edit")->getNode()->getItems())) {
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
        });
    }

    void Feature::onUpdate() {
        auto self = editor::ui<BetterEditMenu::EditorUI>();
        auto fields = self->m_fields.self();

        if (BetterEditMenu::enabled() && fields->editMenu) {
            alpha::editor_tabs::getTab("edit")->getNode()->setVisible(false);
        }
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<BetterEditMenu::EditorUI>();
        auto fields = self->m_fields.self();

        if (enabled) {
            fields->editMenu = Setup(EditMenu::create())
                .id("edit-menu"_spr)
                .order(alpha::editor_tabs::getTab("edit")->getNode())
                .visible(alpha::editor_tabs::getCurrentTabID() == "edit")
                .parent(self)
                .addTo(self->m_uiItems);
            
            self->recreateButtonTabs();
            alpha::editor_tabs::Tab::SwitchTabEvent(alpha::editor_tabs::getTab("edit")).send(fields->editMenu->isVisible());
        }
        else if (fields->editMenu) {
            self->m_uiItems->removeObject(fields->editMenu);
            fields->editMenu->removeMeAndCleanup();
            fields->editMenu = nullptr;
             
            self->recreateButtonTabs();
        }
        
        editor::updateEditorTabButtons();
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

        editor::updateEditorTabButtons();

        if (auto editMenu = self->m_fields->editMenu) {            
            if (name.contains("Move")) {
                editMenu->createMoveShortcuts();
            }
            else if (name.contains("Rotate")) {
                editMenu->createRotationShortcuts();
            }
        }
    }
}