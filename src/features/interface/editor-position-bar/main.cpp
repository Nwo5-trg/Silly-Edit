#include "include.hpp"

using namespace nwo5::ui::prelude;
using namespace geode::prelude;

namespace EditorPositionBar {
    void EditorUI::showPositonText(int index) {
        if (!EditorPositionBar::showGoToText) {
            return;
        }

        this->addChild(
            TextAlertPopup::create(fmt::format("Position {} loaded.", index), 0.5f, 0.6f, 150, Font::Default), 100, 150
        );
    }
    void EditorUI::moveEditorToSavedPos(CCPoint pos) {
        editor::layer()->m_objectLayer->setPosition(
            ui::winSize() / 2 + CCPoint{0.0f, m_toolbarHeight / 2} - pos * editor::zoom()
        );
    }



    bool EditorUI::handleEditorAction(int action, bool down, double timestamp) {
        if (!EditorPositionBar::enabled()) {
            return GD::EditorUI::handleEditorAction(action, down, timestamp);
        }

        if (action >= std::to_underlying(GJActionID::SavePos0) && action <= std::to_underlying(GJActionID::SavePos9)) {
            const auto num = action - std::to_underlying(GJActionID::SavePos0);

            const auto objLayerPos = editor::layer()->m_objectLayer->getPosition();
            const auto pos = (ui::winSize() / 2 + CCPoint{0.0f, m_toolbarHeight / 2} - objLayerPos) / editor::zoom();

            m_editorLayer->m_savedPositions[num] = pos;

            this->addChild(
                TextAlertPopup::create(fmt::format("Position {} saved.", num), 0.5f, 0.6f, 150, Font::Default), 100, 150
            );

            return true;
        }
        else if (action >= std::to_underlying(GJActionID::LoadPos0) && action <= std::to_underlying(GJActionID::LoadPos9)) {
            const auto num = action - std::to_underlying(GJActionID::LoadPos0);

            if (m_editorLayer->m_savedPositions[num] == CCPoint{}) {
                this->addChild(
                    TextAlertPopup::create(fmt::format("Position {} empty.", num), 0.5f, 0.6f, 150, Font::Default), 100, 150
                );
            }
            else {
                this->showPositonText(num);
                this->moveEditorToSavedPos(m_editorLayer->m_savedPositions[num]);
            }

            return true;
        }

        return GD::EditorUI::handleEditorAction(action, down, timestamp);
    }





    void Feature::onUpdate() {
        if (!EditorPositionBar::enabled()) {
            return;
        }
        
        auto self = editor::ui<EditorPositionBar::EditorUI>();
        auto fields = self->m_fields.self();

        if (!fields->positionBarMenu) {
            return;
        }

        const std::vector savedPositions(editor::layer()->m_savedPositions.begin(), editor::layer()->m_savedPositions.end());

        if (!fields->lastSavedPositions.has_value() || fields->lastSavedPositions.value() != savedPositions) {
            if (!fields->lastSavedPositions.has_value()) {
                fields->lastSavedPositions = std::vector<CCPoint>{};

                fields->lastSavedPositions.value().resize(
                    savedPositions.size(), CCPoint{std::numeric_limits<float>::max(), std::numeric_limits<float>::max()}
                );
            }

            for (int i = 0; i < savedPositions.size(); i++) {
                const auto pos = savedPositions[i];
                auto button = fields->positionBarMenu->getChildByTag(i);

                if (pos == CCPoint{}) {
                    if (button) {
                        button->removeMeAndCleanup();
                    }
                }
                else if (pos != fields->lastSavedPositions.value()[i]) {
                    Setup(EditorPositionButton::create(i, pos))
                        .id("editor-position-{}-button"_spr, i)
                        .tag(i)
                        .order(i)
                        .parent(fields->positionBarMenu);
                }
            }

            fields->positionBarMenu->updateLayout();

            fields->lastSavedPositions = savedPositions;
        }

        const auto scale = self->m_positionSlider->getScale();
        Setup(fields->positionBarMenu)
            .scale(scale * EditorPositionBar::scale)
            .pos(
                ui::x(self->m_positionSlider), ui::y(self->m_positionSlider) - ui::sh(self->m_positionSlider) / 2 + (EditorPositionBar::offset * scale)
            ); 
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<EditorPositionBar::EditorUI>();
        auto fields = self->m_fields.self();

        if (!enabled) {
            if (fields->positionBarMenu) {
                self->m_uiItems->removeObject(fields->positionBarMenu);
                fields->positionBarMenu->removeMeAndCleanup();
                fields->positionBarMenu = nullptr;
            }

            return;
        }
        
        fields->positionBarMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(BAR_GAP)
            .autoScale(false)
            .grow()
        )
            .id("position-bar-menu"_spr)
            .anchor(Anchor::Top)
            .parent(self)
            .addTo(self->m_uiItems);

        fields->lastSavedPositions = std::nullopt;
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        if (name == "showBar") {
            // lol
            Feature::onToggled(EditorPositionBar::showBar);
        }
    }
}