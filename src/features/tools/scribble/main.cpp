#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace Scribble {
    void Feature::onEditor() {
        auto self = editor::ui<Scribble::EditorUI>();

        self->addEventListener(alpha::editor_touch::TouchBegin(), [self] (alpha::editor_touch::TouchAction& ret, alpha::dispatcher::Touch* touch) {
            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr) {
                return ListenerResult::Propagate;
            }

            return ListenerResult::Stop;
        }, Priority::Early);
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (enabled) {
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

    void Feature::onUIUpdated(float) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (fields->scribbleMenu) {
            fields->scribbleMenu->position();
        }
    }
}