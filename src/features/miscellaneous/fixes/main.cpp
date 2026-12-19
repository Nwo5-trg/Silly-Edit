#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static int singleIDSelected() {
    auto id = 0;

    for (auto obj : selection::getExt()) {
        if (id && id != obj->m_objectID) {
            return 0;
        }
        
        id = obj->m_objectID;
    }

    return id;
}

namespace Fixes {
    void EditorUI::onUpdateDeleteFilter(CCObject* sender) {
        if (!Fixes::enabled() || !Fixes::sameIDCustomFilter) {
            return GD::EditorUI::onUpdateDeleteFilter(sender);
        }

        const auto tag = sender->getTag();

        switch (tag) {
            case 0: [[fallthrough]];
            case 1: [[fallthrough]];
            case 2: {
                GameManager::sharedState()->setIntGameVariable("0005", tag);
            break; }
            case 3: {
                const auto id = singleIDSelected();

                if (!id) {
                    singleIDSelected();
                }
                else {
                    GameManager::sharedState()->setIntGameVariable("0005", 3);
                    GameManager::sharedState()->setIntGameVariable("0006", id);
                }
            break; }
            default: break;
        }

        this->updateDeleteButtons();
    }

    void EditorUI::updateDeleteButtons() {
        if (!Fixes::enabled() || !Fixes::sameIDCustomFilter) {
            return GD::EditorUI::updateDeleteButtons();
        }

        const auto filter = GameManager::sharedState()->getIntGameVariable("0005");
        const auto id = singleIDSelected();

        static_cast<ButtonSprite*>(m_deleteFilterNone->getNormalImage())->updateBGImage(
            filter == 0 ? "GJ_button_02.png" : "GJ_button_04.png"
        );
        static_cast<ButtonSprite*>(m_deleteFilterStatic->getNormalImage())->updateBGImage(
            filter == 2 ? "GJ_button_02.png" : "GJ_button_04.png"
        );
        static_cast<ButtonSprite*>(m_deleteFilterDetails->getNormalImage())->updateBGImage(
            filter == 1 ? "GJ_button_02.png" : "GJ_button_04.png"
        );
        static_cast<ButtonSprite*>(m_deleteFilterCustom->getNormalImage())->updateBGImage(
            filter == 3 ? "GJ_button_02.png" : "GJ_button_04.png"
        );

        if (filter == 3) {
            m_customDeleteSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(
                ObjectToolbox::sharedState()->m_allKeys[GameManager::sharedState()->getIntGameVariable("0006")].c_str()
            ));
            m_customDeleteSprite->setVisible(true);
        }
        else if (!id) {
            m_customDeleteSprite->setVisible(false);
        }
        else {
            m_customDeleteSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(
                ObjectToolbox::sharedState()->m_allKeys[id].c_str()
            ));
            m_customDeleteSprite->setVisible(true);
        }

        Setup(m_customDeleteSprite)
            .scaleToFit(20.0f)
            .scale(std::min(m_customDeleteSprite->getScale(), 1.0f));

        if (id) {
            m_deleteAllSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(
                ObjectToolbox::sharedState()->m_allKeys[id].c_str()
            ));
            m_deleteAllSprite->setVisible(true);
        }
        else {
            m_deleteAllSprite->setVisible(false);
        }

        Setup(m_deleteAllSprite)
            .scaleToFit(15.0f)
            .scale(std::min(m_deleteAllSprite->getScale(), 1.0f));

        m_deleteAllButton->setEnabled(id);
        static_cast<ButtonSprite*>(m_deleteAllButton->getNormalImage())->setColor(id ? *Col::White : Col::Gray);

        const auto deleteButtonEnabled = id || selection::empty();
        m_deleteButton->setEnabled(deleteButtonEnabled);
        static_cast<ButtonSprite*>(m_deleteButton->getNormalImage())->setColor(deleteButtonEnabled ? *Col::White : Col::Gray);

        const auto deleteFilterCustomEnabled = filter == 3 || id;
        m_deleteFilterCustom->setEnabled(deleteFilterCustomEnabled);
        static_cast<ButtonSprite*>(m_deleteFilterCustom->getNormalImage())->setColor(deleteFilterCustomEnabled ? *Col::White : Col::Gray);
    }

    void EditorUI::selectObject(GameObject* object, bool ignoreFilter) {
        GD::EditorUI::selectObject(object, ignoreFilter);

        if (Fixes::enabled() && Fixes::fixObjectInfoLabel) {
            this->updateObjectInfoLabel();
        }
    } 

    void EditorUI::keyDown(cocos2d::enumKeyCodes key, double timestamp) {
        if (Fixes::enabled() && Fixes::allowShiftChangeModes && CCKeyboardDispatcher::get()->getShiftKeyPressed()) {
            if (key == enumKeyCodes::KEY_One) {
                toggleMode(m_buildModeBtn);
                return;
            }
            if (key == enumKeyCodes::KEY_Two) {
                toggleMode(m_editModeBtn);
                return;
            }
            if (key == enumKeyCodes::KEY_Three) {
                toggleMode(m_deleteModeBtn);
                return;
            }
            if (key == enumKeyCodes::KEY_Four) {
                toggleMode(m_viewModeBtn);
                return;
            }
        }

        GD::EditorUI::keyDown(key, timestamp);
    }





    void GJBaseGameLayer::loadUpToPosition(float position, int order, int channel) {
        auto fields = m_fields.self();

        fields->loading = true;
        GD::GJBaseGameLayer::loadUpToPosition(position, order, channel);
        fields->loading = false;
    }

    void GJBaseGameLayer::processAreaEffects(std::vector<EnterEffectInstance>* effects, GJAreaActionType type, float dt, bool visibleFrame) {
        if (Fixes::enabled() && Fixes::fixAreaCorruption && m_fields->loading) {
            return;
        }

        GD::GJBaseGameLayer::processAreaEffects(effects, type, dt, visibleFrame);
    }





    void PlayerObject::collidedWithSlopeInternal(float dt, GameObject* object, bool forced) {
        if (Fixes::enabled() && Fixes::fixIgnoreDamageWave && m_isDart && m_ignoreDamage && m_stateDartSlide <= 0) {
            return;
        }

        GD::PlayerObject::collidedWithSlopeInternal(dt, object, forced);
    }





    void SetupMoveCommandPopup::valueDidChange(int tag, float value) {
        if (Fixes::enabled() && Fixes::dontClearSmallStep && tag == 393) {
            m_smallStep = value;
            this->updateValue(28, this->getValue(28));
            this->updateValue(29, this->getValue(29));
            this->updateValue(396, this->getValue(396));

            return;
        }

        GD::SetupMoveCommandPopup::valueDidChange(tag, value);
    }
}