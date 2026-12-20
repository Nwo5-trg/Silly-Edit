#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace Scribble {
    bool ScribbleMenu::init() {
        if (!CCNode::init()) {
            return false;
        }

        Setup(this)
            .layout(ui::anchor())
            .anchor(Anchor::Center);

        return true;
    }

    void ScribbleMenu::position() {
        auto bg = editor::ui()->getChildByID("background-sprite");
        auto leftLine = editor::ui()->getChildByID("spacer-line-left");
        auto rightLine = editor::ui()->getChildByID("spacer-line-right");

        if (!bg || !leftLine || !rightLine) {
            return;
        }

        const auto scale = bg->getScaleY();

        Setup(this)
            .size(
                ui::left(rightLine).x - ui::right(rightLine).x,
                ui::sh(bg)
            );

        this->updateLayout();
    }
        
    ScribbleMenu* ScribbleMenu::create() {
        auto ret = new ScribbleMenu;

        if (!ret->init()) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}