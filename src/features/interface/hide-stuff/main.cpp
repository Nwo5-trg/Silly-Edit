#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace HideStuff {
    void EditorUI::toggleHiddenButtons(bool show) {
        auto toggleNode = [show] (CCNode* parent, sillyedit::settings::Setting<bool>& setting) {
            if (auto node = parent->getChildByID(sillyedit::settings::generateKey(setting.name()))) {
                node->setVisible(show || !setting);
            }
        };

        if (auto menu = this->getChildByID("zoom-menu")) {
            toggleNode(menu, HideStuff::zoomInButton);
            toggleNode(menu, HideStuff::zoomOutButton);

            menu->updateLayout();
        }

        if (auto menu = this->getChildByID("undo-menu")) {
            toggleNode(menu, HideStuff::undoButton);
            toggleNode(menu, HideStuff::redoButton);
            toggleNode(menu, HideStuff::deleteButton);
            toggleNode(menu, HideStuff::hideUIButton);

            menu->updateLayout();
        }

        if (auto menu = this->getChildByID("settings-menu")) {
            toggleNode(menu, HideStuff::pauseButton);
            toggleNode(menu, HideStuff::settingsButton);
            toggleNode(menu, HideStuff::gridControlsButton);
            toggleNode(menu, HideStuff::editToolsButton);

            menu->updateLayout();
        }

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            toggleNode(menu, HideStuff::copyPasteButton);
            toggleNode(menu, HideStuff::editObjectButton);
            toggleNode(menu, HideStuff::pasteColorButton);
            toggleNode(menu, HideStuff::deselectButton);
            toggleNode(menu, HideStuff::pasteButton);
            toggleNode(menu, HideStuff::editGroupButton);
            toggleNode(menu, HideStuff::pasteStateButton);
            toggleNode(menu, HideStuff::goToLayerButton);
            toggleNode(menu, HideStuff::copyButton);
            toggleNode(menu, HideStuff::editSpecialButton);
            toggleNode(menu, HideStuff::copyValuesButton);
            toggleNode(menu, HideStuff::hsvButton);

            menu->updateLayout();
        }
    }



    void EditorUI::showUI(bool show) {
        GD::EditorUI::showUI(show);

        if (show && HideStuff::enabled()) {
            this->toggleHiddenButtons(false);
        }
    }





    void Feature::onSettingChanged(std::string, GenericSetting*) {
        auto self = editor::ui<HideStuff::EditorUI>();

        if (HideStuff::enabled()) {
            self->toggleHiddenButtons(false);
        }
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<HideStuff::EditorUI>();
        
        if (enabled) {
            self->toggleHiddenButtons(false);
        }
        else {
            self->toggleHiddenButtons(true);
        }
    }
}