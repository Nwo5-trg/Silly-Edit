#include <settings/popup.hpp>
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





    void FindObjectPopup::updateSearch() {

    }



    void FindObjectPopup::valueDidChange(int property, float value) {
        GD::FindObjectPopup::valueDidChange(property, value);

        if (!BetterFindObject::enabled()) {
            return;
        }

        auto fields = m_fields.self();

        if (!fields->updatingOriginal) {
            fields->input->setString(nwo5::utils::formatFloat(value, 0), true);
        }
    }

    void FindObjectPopup::onBuildWindowContent() {
        GD::FindObjectPopup::onBuildWindowContent();

        auto fields = m_fields.self();

        fields->title = m_mainLayer->getChildByType<CCLabelBMFont>();

        Setup(m_scrollContentMenu->getChildByTag(1)).moveX(20.0f);
        Setup(m_scrollContentMenu->getChildByTag(2)).moveX(-20.0f);

        auto select = m_scrollContentMenu->getChildByIndex(0);
        select->setVisible(false);

        fields->foundObjectsLabel = ui::label("0/0", Font::Default)
            .id("found-objects-label"_spr)
            .pos(select)
            .scaleHeightToFit(ui::sh(select) * (2.0f/3.0f))
            .parent(m_scrollContentMenu);

        auto idNameInput = static_cast<IDNameInput*>(m_idNameInputs->objectForKey(51));

        idNameInput->m_textInput->setVisible(false);

        fields->input = ui::input(ui::ssize(idNameInput->m_background), "1,2,3...", [this, idNameInput] (const std::string& str) {
            m_fields->updatingOriginal = true;
            idNameInput->m_textInput->setString(str);
            idNameInput->textChanged(idNameInput->m_textInput);
            m_fields->updatingOriginal = false;
        })
            .id("input"_spr)
            .pos(idNameInput->m_background)
            .fontScale(0.4f)
            .parent(m_mainLayer);

        fields->input->getBGSprite()->setOpacity(0);
    }

    void FindObjectPopup::onFieldEnter() {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onFieldEnter();
        }
    }

    void FindObjectPopup::onFindStep(cocos2d::CCObject* sender) {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onFindStep(sender);
        }
        
        auto fields = m_fields.self();

        if (fields->foundObjects.empty()) {
            fields->foundObjectsLabel->setColor(Col::LightRed);
            fields->foundObjectsLabel->runAction(CCTintTo::create(0.25f, 255, 255, 255));

            return;
        }

        if (sender->getTag() == 1) {
            if (--fields->foundObjectIndex < 0) {
                fields->foundObjectIndex = fields->foundObjects.size() - 1;
            }
        }
        else {
            if (++fields->foundObjectIndex >= fields->foundObjects.size()) {
                fields->foundObjectIndex = 0;
            }
        }
    }

    void FindObjectPopup::onOptions(cocos2d::CCObject* sender) {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onOptions(sender);
        }

        sillyedit::settings::SettingsPopup::create(feature);
    }
}