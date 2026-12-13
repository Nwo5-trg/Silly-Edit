#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace BetterFindObject {
    bool EditorWindowPopup::initWindow(EditorUI* editorUI, float width, float height, int windowID, int unused) {
        if (BetterFindObject::enabled() && typeinfo_cast<GD::FindObjectPopup*>(this)) {
            m_minScale = 0.6f;
            m_maxScale = 1.5f;

            width = 250.0f;
            height = 100.0f;
        }

        return GD::EditorWindowPopup::initWindow(editorUI, width, height, windowID, unused);
    }

    void FindObjectPopup::onBuildWindowContent() {
        GD::FindObjectPopup::onBuildWindowContent();
    }
    void FindObjectPopup::onFieldEnter() {
        GD::FindObjectPopup::onFieldEnter();
    }
    void FindObjectPopup::onFindStep(cocos2d::CCObject* sender) {
        GD::FindObjectPopup::onFindStep(sender);
    }
    void FindObjectPopup::onSelect(cocos2d::CCObject* sender) {
        GD::FindObjectPopup::onSelect(sender);
    }
    void FindObjectPopup::onOptions(cocos2d::CCObject* sender) {
        GD::FindObjectPopup::onOptions(sender);
    }
}