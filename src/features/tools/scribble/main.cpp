#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace Scribble {
    // sry alpha but im lazy !!!!!!!!!
    std::string LevelEditorLayer::getLevelString() {
        if (Scribble::enabled()) {
            ScribbleManager::get()->exportSettings();
        }

        return GD::LevelEditorLayer::getLevelString();
    }





    bool EditorUI::handleEditorAction(int action, bool down, double timestamp) {
        if (Scribble::enabled() && down && action == std::to_underlying(GJActionID::Undo) && !editor::isPlaytesting() && alpha::editor_tabs::getCurrentTabID() == "scribble"_spr) {
            auto fields = m_fields.self();

            if (fields->scribbleTouch) {
                geode::Notification::create("Can't undo while drawing !", NotificationIcon::Info)->show();
            }
            else if (fields->scribbleMenu) {
                if (ScribbleManager::get()->undoAvailable()) {
                    ScribbleManager::get()->undoLastAction();
                }
                else {
                    geode::Notification::create("No actions to undo !", NotificationIcon::Info)->show();
                }

                fields->scribbleMenu->updateUndoButton();
            }

            return true;
        }

        return GD::EditorUI::handleEditorAction(action, down, timestamp);
    }





    void Feature::onEditor() {
        auto self = editor::ui<Scribble::EditorUI>();

        self->addEventListener(alpha::editor_touch::events::MoveCamera(), [self] (cocos2d::CCTouch*&) {
            if (self->m_fields->scribbleTouch) {
                return ListenerResult::Stop;
            }

            return ListenerResult::Propagate;
        }, Priority::Early);

        self->addEventListener(alpha::editor_touch::TouchBegin(), [self] (alpha::editor_touch::TouchAction& ret, alpha::dispatcher::Touch* touch) {
            auto fields = self->m_fields.self();

            if (!Scribble::enabled() || touch->getButton() != MouseInputData::Button::Left || editor::isPlaytesting() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr || !fields->scribbleMenu) {
                return;
            }

            fields->scribbleTouch = true;
            fields->scribbleTouchPos = editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch);

            switch (fields->scribbleMenu->getCurrentTool()) {
                case ScribbleTool::Erase: {
                    ScribbleManager::get()->startErase(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::PixelErase: {
                    ScribbleManager::get()->startPixelErase(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::Stroke: {
                    ScribbleManager::get()->startStroke(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::Rect: {
                    ScribbleManager::get()->startRect(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::Text: {
                    ScribbleManager::get()->startText(fields->scribbleTouchPos);

                    // so camera doesnt hide weirdly before the popup shows
                    fields->scribbleTouch = false;
                break; }
            }
        });

        self->addEventListener(alpha::editor_touch::TouchMoved(), [self] (alpha::dispatcher::Touch* touch) {
            auto fields = self->m_fields.self();

            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr || !fields->scribbleTouch || !fields->scribbleMenu) {
                if (fields->scribbleTouch) {
                    self->m_uiHidden = false;
                    self->showUI(true);
                }

                return;
            }

            if (self->m_positionSlider->isVisible()) {
                self->m_uiHidden = true;
                self->showUI(false);
            }

            fields->scribbleTouchPos = editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch);

            switch (fields->scribbleMenu->getCurrentTool()) {
                case ScribbleTool::Erase: {
                    ScribbleManager::get()->updateErase(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::PixelErase: {
                    ScribbleManager::get()->updatePixelErase(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::Stroke: {
                    ScribbleManager::get()->updateStroke(fields->scribbleTouchPos);
                break; }
                case ScribbleTool::Rect: {
                    ScribbleManager::get()->updateRect(fields->scribbleTouchPos);
                break; }
                default: break;
            }
        }, Priority::Early);

        geode::CopyableFunction<void(alpha::dispatcher::Touch*)> touchEndedCallback = [self] (alpha::dispatcher::Touch* touch) {
            auto fields = self->m_fields.self();

            if (fields->scribbleTouch) {
                self->m_uiHidden = false;
                self->showUI(true);

                self->m_fields->scribbleTouch = false;
            }

            if (!Scribble::enabled() || alpha::editor_tabs::getCurrentTabID() != "scribble"_spr || !fields->scribbleMenu) {
                return;
            }

            switch (fields->scribbleMenu->getCurrentTool()) {
                case ScribbleTool::Erase: {
                    ScribbleManager::get()->commitErase();
                break; }
                case ScribbleTool::PixelErase: {
                    ScribbleManager::get()->commitPixelErase();
                break; }
                case ScribbleTool::Stroke: {
                    ScribbleManager::get()->commitStroke();
                break; }
                case ScribbleTool::Rect: {
                    ScribbleManager::get()->commitRect();
                break; }
                default: break;
            }
        };

        self->addEventListener(alpha::editor_touch::TouchEnded(), touchEndedCallback);
        self->addEventListener(alpha::editor_touch::TouchCancelled(), touchEndedCallback);
    }

    void Feature::onUpdate() {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (!Scribble::enabled() || (!Scribble::showInPlaytest && editor::isPlaytesting())) {
            return;
        }

        ScribbleManager::get()->draw();

        if (alpha::editor_tabs::getCurrentTabID() != "scribble"_spr || editor::isPlaytesting()) {
            return;
        }

        // just easiest solution lol
        if (fields->scribbleMenu) {
            fields->scribbleMenu->updateUndoButton();
        }

        auto draw = sillyedit::utils::getOverlayDraw(sillyedit::utils::DrawNode::Scribble);

        const auto pos = fields->scribbleTouch
            ? fields->scribbleTouchPos
            :
                #ifdef GEODE_IS_DESKTOP
                    editor::layer()->m_objectLayer->convertToNodeSpace(cocos::getMousePos());
                #else
                    CCPoint{};
                #endif

        if (pos != CCPoint{} && fields->scribbleMenu) {
            const auto tool = fields->scribbleMenu->getCurrentTool();
            const auto thickness = ScribbleManager::get()->getThicknessForTool(fields->scribbleMenu->getCurrentTool());

            if (tool == ScribbleTool::Text) {
                const auto scale = ScribbleManager::get()->getDisplayTextScale();
                const auto size = cocos::getLabelSize("A", Font::Chat) * scale;

                if (ScribbleManager::get()->overText(pos)) {
                    draw->drawLine({pos.x, pos.y + size.height / 2}, {pos.x, pos.y - size.height / 2}, scale, Col::Black);
                    draw->drawLine({pos.x + size.height / 2, pos.y}, {pos.x - size.height / 2, pos.y}, scale, Col::Black);
                }
                else {
                    draw->drawRect(
                        CCRect{pos - size / 2, size}, Col::Clear,
                        scale, Col::Black
                    );
                }
            }
            else if (Scribble::accurateBrushPreview) {
                draw->drawRect(
                    CCRect{pos - thickness, CCSize{thickness, thickness} * 2}, Col::Clear,
                    1.0f, Col::Black
                );
            }
            else {
                draw->drawCircle(
                    pos, thickness, Col::Clear, 32, 1.0f, Col::Black
                );
            }
        }
    }

    void Feature::onUIUpdated(float) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (fields->scribbleMenu) {
            fields->scribbleMenu->position();
        }
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<Scribble::EditorUI>();
        auto fields = self->m_fields.self();

        if (enabled) {
            ScribbleManager::get()->importSettings();

            auto tabNode = alpha::editor_tabs::EditorTab::create();

            fields->scribbleMenu = Setup(ScribbleMenu::create())
                .id("scrible-menu"_spr)
                .pos(CCPoint{})
                .parent(tabNode);

            fields->scribbleTab = alpha::editor_tabs::getMode(alpha::editor_tabs::View)->createTab("scribble"_spr, tabNode, ui::sprite("scribble-stroke.png"_spr), 10);
        }
        else if (fields->scribbleMenu) {
            ScribbleManager::get()->exportSettings();
            
            fields->scribbleMenu->removeMeAndCleanup();
            fields->scribbleMenu = nullptr;

            fields->scribbleTab->removeSelf();
            fields->scribbleTab = nullptr;
        }
    }
}