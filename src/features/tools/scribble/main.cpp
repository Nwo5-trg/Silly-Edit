#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace Scribble {
    void Feature::onEditor() {
        auto self = editor::ui<Scribble::EditorUI>();

        self->addEventListener(alpha::editor_touch::events::MoveCamera(), [] (cocos2d::CCTouch*&) {
            if (Scribble::enabled() && alpha::editor_tabs::getCurrentTabID() == "scribble"_spr) {
                return ListenerResult::Stop;
            }

            return ListenerResult::Propagate;
        }, Priority::Early);

        self->addEventListener(alpha::editor_touch::TouchBegin(), [self] (alpha::editor_touch::TouchAction& ret, alpha::dispatcher::Touch* touch) {
            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr) {
                return;
            }

            self->m_fields->scribbleTouch = true;
            self->showUI(false);

            if (misc::modifierDown(KeyboardModifier::Shift)) {
                ScribbleManager::get()->commitErase(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
            else if (misc::modifierDown(KeyboardModifier::Alt)) {
                ScribbleManager::get()->commitPixelErase(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
            else {
                ScribbleManager::get()->startStroke(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
        });

        self->addEventListener(alpha::editor_touch::TouchMoved(), [self] (alpha::dispatcher::Touch* touch) {
            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr) {
                if (self->m_fields->scribbleTouch) {
                    self->showUI(true);

                    return;
                }
            }

            if (misc::modifierDown(KeyboardModifier::Shift)) {
                ScribbleManager::get()->commitErase(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
            else if (misc::modifierDown(KeyboardModifier::Alt)) {
                ScribbleManager::get()->commitPixelErase(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
            else {
                ScribbleManager::get()->commitStroke(editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch));
            }
        }, Priority::Early);

        self->addEventListener(alpha::editor_touch::TouchEnded(), [self] (alpha::dispatcher::Touch* touch) {
            if (self->m_fields->scribbleTouch) {
                self->showUI(true);

                return;
            }

            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr) {
                return;
            }

            // do shit
        });
    }

    void Feature::onUpdate() {
        if (Scribble::enabled()) {
            ScribbleManager::get()->draw();
        }
    }

    void Feature::onUIUpdated(float) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (fields->scribbleMenu) {
            fields->scribbleMenu->position();
        }
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (enabled) {
            ScribbleManager::get()->importSettings();

            auto tabNode = alpha::editor_tabs::EditorTab::create();

            fields->scribbleMenu = Setup(ScribbleMenu::create())
                .id("scrible-menu"_spr)
                .pos(CCPoint{})
                .parent(tabNode);

            fields->scribbleTab = alpha::editor_tabs::getMode(alpha::editor_tabs::View)->createTab("scribble"_spr, tabNode, ui::sprite("settings-logo.png"_spr), 10);
        }
        else if (fields->scribbleMenu) {
            fields->scribbleMenu->removeMeAndCleanup();
            fields->scribbleMenu = nullptr;

            fields->scribbleTab->removeSelf();
            fields->scribbleTab = nullptr;
        }
    }
}