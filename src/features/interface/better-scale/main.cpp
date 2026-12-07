#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace BetterScale {
    void GJScaleControl::customScale(float scale, ObjectScaleType type) {
        const auto num = BetterScale::allowNegative ? scale : std::abs(scale);

        switch (type) {
            case ObjectScaleType::XY: {
                object::scale(selection::get(), num, true, std::nullopt, !m_scaleLocked);

                if (auto slider = static_cast<SliderNode*>(this->getChildByID("scale-slider"_tinker))) {
                    slider->setValue(this->valueFromScale(num));
                }
                else {
                    m_sliderXY->setValue(this->valueFromScale(num));
                }
            break; }
            case ObjectScaleType::X: {
                object::scaleX(selection::get(), num, true, std::nullopt, !m_scaleLocked);

                if (auto slider = static_cast<SliderNode*>(this->getChildByID("scale-x-slider"_tinker))) {
                    slider->setValue(this->valueFromScale(num));
                }
                else {
                    m_sliderX->setValue(this->valueFromScale(num));
                }
            break; }
            case ObjectScaleType::Y: {
                object::scaleY(selection::get(), num, true, std::nullopt, !m_scaleLocked);

                if (auto slider = static_cast<SliderNode*>(this->getChildByID("scale-y-slider"_tinker))) {
                    slider->setValue(this->valueFromScale(num));
                }
                else {
                    m_sliderY->setValue(this->valueFromScale(num));
                } 
            break; }
        }

        editor::update(false);
    }

    void GJScaleControl::updateShortcuts() {
        auto fields = m_fields.self();

        fields->shortcuts.clear();

        fields->shortcutsMenu->removeAllChildren();
        fields->shortcutsXMenu->removeAllChildren();
        fields->shortcutsYMenu->removeAllChildren();

        if (BetterScale::shortcutsString.get().empty()) {
            return;
        }

        const auto split = string::split(BetterScale::shortcutsString.get(), ",");

        for (auto menu : {fields->shortcutsMenu, fields->shortcutsXMenu, fields->shortcutsYMenu}) {
            for (int i = 0; i < split.size(); i++) {
                ui::circleButton(ui::label(split[i], Font::Default), [this, i, type = enum_cast<ObjectScaleType>(menu->getTag())] (auto) {
                    // im not completely over my old ways of using tags
                    this->customScale(m_fields->shortcuts[i], type);
                    this->updateInputValues();
                })
                    .scaleToFit(SHORTCUT_SIZE)
                    .parent(menu);
            }
        }

        for (const auto& str : split) {
            fields->shortcuts.push_back(utils::numFromString<float>(str).unwrapOr(1.0f));
        }
    }

    void GJScaleControl::updateInputValues() {
        auto fields = m_fields.self();

        CCSize max{std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest()};

        for (auto obj : selection::getExt()) {
            max.width = std::max(max.width, obj->m_scaleX);
            max.height = std::max(max.height, obj->m_scaleY);
        }

        if (auto input = fields->scaleInput) {
            input->setString(misc::formatFloat(std::max(max.width, max.height)));
        }
        if (auto input = fields->scaleXInput) {
            input->setString(misc::formatFloat(max.width));
        }
        if (auto input = fields->scaleYInput) {
            input->setString(misc::formatFloat(max.height));
        }
    }

    void GJScaleControl::updateCustomNodes() {
        auto fields = m_fields.self();

        const auto scaleVisible = m_scaleLabel->isVisible();

        for (auto node : fields->scaleNodes) {
            node->setVisible(scaleVisible);
        }
        for (auto node : fields->scaleXYNodes) {
            node->setVisible(!scaleVisible);
        }
        
        auto containerY = this->getChildByID("scale-y-container");
        auto menu = fields->tinkerLoaded 
            ? m_scaleLockButton->getParent()
            : fields->extrasMenu;

        if (!containerY || !menu) {
            return;
        }

        if (BetterScale::shortcutsString.get().empty()) {
            menu->setPositionY(scaleVisible ? DEFAULT_LOCK_HEIGHT : DEFAULT_LOCK_XY_HEIGHT);

            containerY->setPositionY(DEFAULT_CONTAINER_Y_HEIGHT);
        }
        else {
            menu->setPositionY(
                scaleVisible ? (DEFAULT_LOCK_HEIGHT + SHORTCUT_SPACE) : (DEFAULT_LOCK_XY_HEIGHT + SHORTCUT_SPACE * 2)
            );

            containerY->setPositionY(DEFAULT_CONTAINER_Y_HEIGHT + SHORTCUT_SPACE);
        }
    }



    bool GJScaleControl::init() {
        if (!GD::GJScaleControl::init()) {
            return false;
        }

        if (!BetterScale::enabled()) {
            return true;
        }

        auto fields = m_fields.self();

        fields->tinkerLoaded = sillyedit::utils::getTinkerSetting<bool>("ImprovedControls-enabled").value_or(false);

        auto container = this->getChildByID("scale-xy-container");
        auto containerX = this->getChildByID("scale-x-container");
        auto containerY = this->getChildByID("scale-y-container");
     
        if (!fields->tinkerLoaded) {
            m_scaleLabel->setOpacity(0);

            fields->newScaleLabel = ui::label("Scale: ", Font::Default)
                .id("new_scale-label"_spr)
                .scale(LABEL_SCALE)
                .pos(-INPUT_SIZE.width / 2, ui::y(m_scaleLabel))
                .parent(container);
            fields->scaleNodes.push_back(fields->newScaleLabel);

            fields->scaleInput = ui::input(INPUT_SIZE.width, INPUT_SIZE.height, "1", [this] (const std::string& str) {
                if (!str.empty() && !str.ends_with('.') && str != "0") {
                    const auto num = utils::numFromString<float>(str).unwrapOrDefault();

                    this->customScale(num, ObjectScaleType::XY);

                    this->updateInputValues();
                }
            })
                .id("scale-input"_spr)
                .pos(fields->newScaleLabel->getScaledContentWidth() / 2, ui::y(m_scaleLabel))
                .parent(container);
            fields->scaleNodes.push_back(fields->scaleInput);

            m_scaleXLabel->setOpacity(0);

            fields->newScaleXLabel = ui::label("ScaleX: ", Font::Default)
                .id("new-scale-x-label"_spr)
                .scale(LABEL_SCALE)
                .pos(-INPUT_SIZE.width / 2, ui::y(m_scaleXLabel))
                .parent(containerX);
            fields->scaleXYNodes.push_back(fields->newScaleXLabel);

            fields->scaleXInput = ui::input(INPUT_SIZE.width, INPUT_SIZE.height, "1", [this] (const std::string& str) {
                if (!str.empty() && !str.ends_with('.') && str != "0") {
                    const auto num = utils::numFromString<float>(str).unwrapOrDefault();
                    
                    this->customScale(num, ObjectScaleType::X);

                    this->updateInputValues();
                }
            })
                .id("scale-x-input"_spr)
                .pos(fields->newScaleXLabel->getScaledContentWidth() / 2, ui::y(m_scaleXLabel))
                .parent(containerX);
            fields->scaleXYNodes.push_back(fields->scaleXInput);

            m_scaleYLabel->setOpacity(0);

            fields->newScaleYLabel = ui::label("ScaleY: ", Font::Default)
                .id("new-scale-y-label"_spr)
                .scale(LABEL_SCALE)
                .pos(-INPUT_SIZE.width / 2, ui::y(m_scaleYLabel))
                .parent(containerY);
            fields->scaleXYNodes.push_back(fields->newScaleYLabel);

            fields->scaleYInput = ui::input(INPUT_SIZE.width, INPUT_SIZE.height, "1", [this] (const std::string& str) {
                if (!str.empty() && !str.ends_with('.') && str != "0") {
                    const auto num = utils::numFromString<float>(str).unwrapOrDefault();
                    
                    this->customScale(num, ObjectScaleType::Y);

                    this->updateInputValues();
                }
            })
                .id("scale-y-input"_spr)
                .pos(fields->newScaleYLabel->getScaledContentWidth() / 2, ui::y(m_scaleYLabel))
                .parent(containerY);
            fields->scaleXYNodes.push_back(fields->scaleYInput);

            m_scaleLockButton->getParent()->setVisible(false);
        
            fields->extrasMenu = ui::menu(ui::row()
                .alignment(AxisAlignment::Center)
                .gap(SHORTCUT_GAP)
                .autoScale(false)
                .grow()
            )
                .id("extras-menu"_spr)
                .height(EXTRAS_BUTTON_SIZE)
                .posX(0.0f)
                .children(
                    ui::toggler(
                        BetterScale::newLockTexture 
                            ? CircleButtonSprite::createWithSprite("unlocked-icon.png"_spr, 1.0f, CircleBaseColor::Gray)
                            : CCSprite::createWithSpriteFrameName("warpLockOffBtn_001.png"),
                        BetterScale::newLockTexture 
                            ? CircleButtonSprite::createWithSprite("locked-icon.png"_spr, 1.0f, CircleBaseColor::Blue)
                            : CCSprite::createWithSpriteFrameName("warpLockOnBtn_001.png"),
                        [this] (auto, bool) {
                            this->onToggleLockScale(nullptr);
                        }
                    )
                        .id("lock-button"_spr)
                        .scaleToFit(EXTRAS_BUTTON_SIZE)
                )
                .parent(this);

            if (BetterScale::switchModeButton) {
                ui::circleButtonFrame("GJ_sortIcon_001.png", [this] (auto) {
                    editor::activateScaleControl(!m_scaleLabel->isVisible());
                }, CircleBaseColor::Pink)
                    .id("switch-mode-button"_spr)
                    .scaleToFit(EXTRAS_BUTTON_SIZE)
                    .parent(fields->extrasMenu);
            }
        }

        fields->shortcutsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(SHORTCUT_GAP)
            .autoScale(false)
            .grow()
        )
            .id("shortcuts-menu"_spr)
            .tag(static_cast<int>(ObjectScaleType::XY))
            .height(SHORTCUT_SIZE)
            .pos(0.0f, ui::y(m_scaleLabel) + SHORTCUT_SPACE)
            .parent(container);

        fields->scaleNodes.push_back(fields->shortcutsMenu);

        fields->shortcutsXMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(SHORTCUT_GAP)
            .autoScale(false)
            .grow()
        )
            .id("shortcuts-x-menu"_spr)
            .tag(static_cast<int>(ObjectScaleType::X))
            .height(SHORTCUT_SIZE)
            .pos(0.0f, ui::y(m_scaleXLabel) + SHORTCUT_SPACE)
            .parent(containerX);
        fields->scaleXYNodes.push_back(fields->shortcutsXMenu);

        fields->shortcutsYMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(SHORTCUT_GAP)
            .autoScale(false)
            .grow()
        )
            .id("shortcuts-y-menu"_spr)
            .tag(static_cast<int>(ObjectScaleType::Y))
            .height(SHORTCUT_SIZE)
            .pos(0.0f, ui::y(m_scaleYLabel) + SHORTCUT_SPACE)
            .parent(containerY);
        fields->scaleXYNodes.push_back(fields->shortcutsYMenu);

        if (sillyedit::utils::isBetterEditLoaded()) {
            for (auto node : this->getChildrenExt()) {
                if (node->getID().view().contains(BETTER_EDIT_ID)) {
                    node->setScale(0.0f);

                    if (auto label = typeinfo_cast<TextInput*>(node)) {
                        label->setEnabled(false);
                    }
                }
            }
        }

        this->updateShortcuts();

        return true;
    }

    void GJScaleControl::ccTouchMoved(CCTouch* touch, CCEvent* event) {
        GD::GJScaleControl::ccTouchMoved(touch, event);

        this->updateInputValues();
    }





    void EditorUI::activateScaleControl(CCObject* sender) {
        if (!BetterScale::enabled()) {
            return GD::EditorUI::activateScaleControl(sender);
        }

        GD::EditorUI::activateScaleControl(sender);

        const auto zoom = BetterScale::lockControlSize ? 1.0f : editor::zoom();

        if (auto control = reinterpret_cast<BetterScale::GJScaleControl*>(m_scaleControl)) {
            if (!sillyedit::utils::getTinkerSetting<bool>("ImprovedControls-scale-with-zoom").value_or(false)) {
                Setup(control)
                    .scale(BetterScale::controlSize / zoom)
                    .pos(selection::center() + CCPoint{0.0f, BetterScale::controlOffset / zoom});
            }

            control->updateCustomNodes();
            control->updateInputValues();
        }
    }

    void EditorUI::updateScaleControl() {
        if (!BetterScale::enabled()) {
            return GD::EditorUI::updateScaleControl();
        }

        GD::EditorUI::updateScaleControl();

        if (auto control = reinterpret_cast<BetterScale::GJScaleControl*>(m_scaleControl)) {
            control->updateCustomNodes();
            control->updateInputValues();
        }
    }
}