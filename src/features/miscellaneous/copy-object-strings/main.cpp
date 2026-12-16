#include "include.hpp"

using namespace geode::prelude;

static bool isSingleInt(std::string_view str) {
    if (str.empty() || str.size() > 10) {
        return false;
    }

    for (const auto c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

static bool isProbablierObjectString(std::string_view str) {
    if (str.empty()) {
        return false;
    }

    for (size_t i = 0; i < str.size(); i++) {
        if (i >= 3 || !std::isdigit(static_cast<unsigned char>(str[i]))) {
            return str[i] == ',';
        }
    }

    return false;
}

namespace CopyObjectStrings {
    void EditorUI::updatePasteButton() {
        const auto clipboard = clipboard::read();

        if (isProbablierObjectString(clipboard) || (CopyObjectStrings::intPaste && isSingleInt(clipboard))) {
            m_pasteBtn->m_animationEnabled = true;
            m_pasteBtn->setColor(ccWHITE);
            m_pasteBtn->setOpacity(255);
            m_pasteBtn->m_bEnabled = true;
        }
    }



    void EditorUI::updateButtons() {
        GD::EditorUI::updateButtons();

        if (CopyObjectStrings::enabled()) {
            this->updatePasteButton();
        }
    }

    void EditorUI::onPaste(CCObject* sender) {
        GD::EditorUI::onPaste(sender);

        if (CopyObjectStrings::enabled() && GameManager::sharedState()->m_editorClipboard.empty()) {
            const auto clipboard = clipboard::read();

            if (isProbablierObjectString(clipboard) || (CopyObjectStrings::intPaste && isSingleInt(clipboard))) {
                EditorSFXManager::sharedState()->playAction(111);
                this->doPasteObjects(false);
            }
        }
    }

    void EditorUI::doCopyObjects(bool withColor) {
        GD::EditorUI::doCopyObjects(withColor);

        if (CopyObjectStrings::enabled() && CopyObjectStrings::copy) {
            std::string str{GameManager::get()->m_editorClipboard};

            if (str.ends_with(';')) {
                str.pop_back();
            }

            clipboard::write(str);

            if (CopyObjectStrings::copyNotification) {
                geode::Notification::create("Object String Copied To Clipboard", NotificationIcon::Info)->show();
            }
        }
    }

    void EditorUI::doPasteObjects(bool withColor) {
        if (!CopyObjectStrings::enabled() || !CopyObjectStrings::paste) {
            return GD::EditorUI::doPasteObjects(withColor);
        }

        const auto clipboard = clipboard::read();

        if (!isProbablierObjectString(clipboard)) {
            if (CopyObjectStrings::intPaste && isSingleInt(clipboard)) {
                const auto id = utils::numFromString<int>(clipboard).unwrapOr(1);

                auto obj = object::create(id, true);

                object::move(obj, editor::snappedPos(editor::center(), id));
                selection::set(obj, false, true);
            }
            else {
                if (CopyObjectStrings::fallbackEditor) {
                    GD::EditorUI::doPasteObjects(withColor);

                    if (CopyObjectStrings::pasteNotification) {
                        geode::Notification::create("Invalid Object String, Pasted Fallback", NotificationIcon::Warning)->show();
                    }
                }
                else if (CopyObjectStrings::pasteNotification) {
                    geode::Notification::create("Invalid Object String", NotificationIcon::Warning)->show();
                }
            }

            return;
        }

        if (!CopyObjectStrings::dontOverrideEditor) {
            const std::string ret{GameManager::get()->m_editorClipboard};
            GameManager::get()->m_editorClipboard = clipboard::read();

            GD::EditorUI::doPasteObjects(withColor);

            GameManager::get()->m_editorClipboard = ret;
        }
        else {
            GameManager::get()->m_editorClipboard = clipboard::read();

            GD::EditorUI::doPasteObjects(withColor);
        }

        if (CopyObjectStrings::pasteNotification) {
            geode::Notification::create("Object String Pasted", NotificationIcon::Info)->show();
        }
    }





    void Feature::onEditor() {
        auto self = editor::ui<CopyObjectStrings::EditorUI>();

        self->addEventListener(KeyboardInputEvent(), [self] (KeyboardInputData data) {
            if (CopyObjectStrings::enabled() && data.key == cocos2d::KEY_C || data.key == cocos2d::KEY_V) {
                self->updatePasteButton();
            }
        });
    }

    void Feature::onToggled(bool enabled) {
        sillyedit::utils::conditionallyEnableHook(
            !enabled, sillyedit::utils::getTinker(), "EditorUI::doCopyObjects"
        );
        sillyedit::utils::conditionallyEnableHook(
            !enabled, sillyedit::utils::getTinker(), "EditorUI::doPasteObjects"
        );
        sillyedit::utils::conditionallyEnableHook(
            !enabled, sillyedit::utils::getBetterEdit(), "EditorUI::doCopyObjects"
        );
        sillyedit::utils::conditionallyEnableHook(
            !enabled, sillyedit::utils::getBetterEdit(), "EditorUI::doPasteObjects"
        );
    }
}