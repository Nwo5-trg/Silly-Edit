#include <alphalaneous.good_grid/DrawLayers.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace ZoomInput {
    void EditorUI::updateZoomInput(float zoom = editor::zoom()) {
        if (auto input = m_fields->zoomInput) {
            input->setString(misc::formatFloat(zoom, ZoomInput::rounding));
        }
    }



    void EditorUI::updateZoom(float zoom, CCPoint center) {
        if (!ZoomInput::enabled()) {
            return GD::EditorUI::updateZoom(zoom, center);
        }
        
        const auto ret = GameManager::get()->getGameVariable(GameVar::DisableZoomLabel);
        GameManager::get()->setGameVariable(GameVar::DisableZoomLabel, true);

        GD::EditorUI::updateZoom(zoom, center);

        this->updateZoomInput(zoom);

        GameManager::get()->setGameVariable(GameVar::DisableZoomLabel, ret);
    };





    bool LevelEditorLayer::init(GJGameLevel* level, bool noUI) {
        if (!GD::LevelEditorLayer::init(level, noUI)) {
            return false;
        }

        // zoom gets set after editorui init
        if (ZoomInput::enabled()) {
            editor::ui<ZoomInput::EditorUI>()->updateZoomInput();
        }

        return true;
    }





    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<ZoomInput::EditorUI>();
        auto fields = self->m_fields.self();

        if (!enabled) {
            if (fields->zoomContainer) {
                self->m_uiItems->removeObject(fields->zoomContainer);
                fields->zoomContainer->removeMeAndCleanup();
                fields->zoomContainer = nullptr;
                fields->zoomInput = nullptr;
            }

            return;
        }

        fields->zoomInput = ui::input(BASE_ZOOM_INPUT_SIZE, "1")
            .id("zoom-input"_spr)
            .filter("1234567890.")
            .fontScale(0.25f);
        fields->zoomInput->getBGSprite()->setScaleMultiplier(0.25f);

        fields->zoomContainer = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(0.0f)
            .autoScale(false)
            .grow()
        )
            .id("zoom-input-container"_spr)
            .height(BASE_ZOOM_INPUT_SIZE.height)
            .anchor(Anchor::Top)
            .children(
                ui::label("Zoom: ", Font::Default)
                    .id("zoom-label"_spr)
                    .scaleHeightToFit(BASE_ZOOM_INPUT_SIZE.height),
                fields->zoomInput,
                ui::circleButtonFrame(resources::frame::FIND, [self] (auto) {
                    const auto val = utils::numFromString<float>(self->m_fields->zoomInput->getString()).unwrapOr(1.0f);

                    self->GD::EditorUI::updateZoom(val > 0.0f ? val : 1.0f);
                })
                    .id("zoom-button"_spr)
                    .scaleHeightToFit(BASE_ZOOM_INPUT_SIZE.height)
                    .layoutPrevGap(5.0f)
            )
            .parent(self)
            .addTo(self->m_uiItems);
    }

    void Feature::onUpdate() {
        if (!ZoomInput::enabled()) {
            return;
        }

        auto self = editor::ui<ZoomInput::EditorUI>();
        auto fields = self->m_fields.self();

        if (!fields->zoomContainer) {
            return;
        }

        auto positionBarMenu = self->getChildByID("position-bar-menu"_spr);

        const auto scale = self->m_positionSlider->getScale();

        Setup(fields->zoomContainer)
            .scale(scale * ZoomInput::scale)
            .pos(
                (positionBarMenu && positionBarMenu->getChildrenCount())
                    ? ui::bottom(positionBarMenu, -ZoomInput::offset * scale)
                    : ui::bottom(self->m_positionSlider, -ZoomInput::offset * scale)
            ); 
    }
}