#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static Button* setupEasingPopupButton(CCLabelBMFont* label, SetupTriggerPopup* popup, EasingPreview::PreviewType type, int prop) {
    return Setup(Button::create())
        .size(cocos::getLabelSize("Exponential In Out", Font::Default) * label->getScale())
        .pos(label)
        .callback([label, popup, type, prop] (Button*) {
            if (label->isVisible()) {
                EasingPreview::SelectEasingPopup::create(popup, type, prop)->show();
            }
        })
        .callbackSelect([label, scale = label->getScale()] (Button*) {
            label->stopAllActions();
            label->runAction(CCEaseBounceOut::create(
                CCScaleTo::create(0.4f, scale * 1.26f)
            ));
        })
        .callbackUnselect([label, scale = label->getScale()] (Button*) {
            label->stopAllActions();
            label->runAction(CCEaseBounceOut::create(
                CCScaleTo::create(0.4f, scale)
            ));
        })
        .parent(popup->m_mainLayer);
}

namespace EasingPreview {
    void SetupTriggerPopup::addEasePreviewButton(cocos2d::CCLabelBMFont* p0, float p1, int p2, int p3, int p4, int p5) {
        if (!EasingPreview::enabled() || !EasingPreview::removeRobtopPreviewButton) {
            GD::SetupTriggerPopup::addEasePreviewButton(p0, p1, p2, p3, p4, p5);
        }
    }

    void SetupTriggerPopup::onClose(CCObject* sender) {
        GD::SetupTriggerPopup::onClose(sender);

        if (auto popup = reinterpret_cast<SelectEasingPopup*>(CCDirector::get()->getRunningScene()->getChildByID("select-easing-popup"_spr))) {
            popup->onClose(nullptr);
        }
    }

    void SetupTriggerPopup::createEasingControls(cocos2d::CCPoint position, float scale, int page, int group) {
        GD::SetupTriggerPopup::createEasingControls(position, scale, page, group);

        auto obj = m_gameObject;

        if (!obj) {
            obj = static_cast<EffectGameObject*>(m_gameObjects->firstObject());
        }

        if (!obj) {
            return;
        }

        switch (obj->m_objectID) {
            case ObjectID::MoveTrigger: {
                setupEasingPopupButton(m_easingLabel, this, PreviewType::Move, 30);
            break; }
            case ObjectID::RotateTrigger: {
                setupEasingPopupButton(m_easingLabel, this, PreviewType::Rotate, 30);
            break; }
            case ObjectID::ScaleTrigger: {
                setupEasingPopupButton(m_easingLabel, this, PreviewType::Scale, 30);
            break; }
            default: {
                setupEasingPopupButton(m_easingLabel, this, PreviewType::None, 30);
            break; }
        }
    }

    void SetupTriggerPopup::createCustomEasingControls(std::string text, cocos2d::CCPoint position, float scale, int typeProperty, int rateProperty, int page, int group) {
        GD::SetupTriggerPopup::createCustomEasingControls(text, position, scale, typeProperty, rateProperty, page, group);

        auto obj = m_gameObject;

        if (!obj) {
            obj = static_cast<EffectGameObject*>(m_gameObjects->firstObject());
        }

        if (!obj) {
            return;
        }

        geode::Button* button = nullptr;

        switch (obj->m_objectID) {
            case ObjectID::AreaMoveTrigger: [[fallthrough]];
            case ObjectID::EditAreaMoveTrigger: {
                button = setupEasingPopupButton(static_cast<CCLabelBMFont*>(m_customEasingLabels->objectForKey(typeProperty)), this, PreviewType::Move, typeProperty);
            break; }
            case ObjectID::AreaRotateTrigger: [[fallthrough]];
            case ObjectID::EditAreaRotateTrigger: {
                button = setupEasingPopupButton(static_cast<CCLabelBMFont*>(m_customEasingLabels->objectForKey(typeProperty)), this, PreviewType::Rotate, typeProperty);
            break; }
            case ObjectID::AreaScaleTrigger: [[fallthrough]];
            case ObjectID::EditAreaScaleTrigger: {
                button = setupEasingPopupButton(static_cast<CCLabelBMFont*>(m_customEasingLabels->objectForKey(typeProperty)), this, PreviewType::Scale, typeProperty);
            break; }
            default: {
                button = setupEasingPopupButton(static_cast<CCLabelBMFont*>(m_customEasingLabels->objectForKey(typeProperty)), this, PreviewType::None, typeProperty);
            break; }
        }

        if (typeProperty == 248) {
            button->setID("select-easing-button-2"_spr);
        }
    }
}