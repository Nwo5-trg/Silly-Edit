#include <alphalaneous.alphas-ui-pack/API.hpp>
#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace SelectionUtils {
    GameObject* EditorUI::getSnapObject() {
        return m_snapObjectExists ? m_snapObject : nullptr;
    }

    CCPoint EditorUI::getSnappedPos(GameObject* obj) {
        const auto id = object::id(obj);
        const auto offset = offsetForKey(id);
        const auto pos = obj->getRealPosition() - offset;
        const auto gridSize = SelectionUtils::gridSize * (object::size(obj) / 30.0f);

        return CCPoint{
            std::round(pos.x / gridSize) * gridSize,
            std::round(pos.y / gridSize) * gridSize
        } + offset;
    }

    void EditorUI::snapSelection(GameObject* snapObj) {
        if (!snapObj) {
            return;
        }
        
        object::move(
            selection::get(), this->getSnappedPos(snapObj), false, snapObj->getRealPosition()
        );
        
        editor::update();
    }



    void EditorUI::draw() {
        if (!SelectionUtils::enabled()) {
            return GD::EditorUI::draw();
        }

        if (m_swipeActive) {
            const auto col = color_cast<ccColor4B>(
                SelectionUtils::chroma 
                    ? sillyedit::utils::getChroma<ccColor3B>() 
                    : SelectionUtils::selectedObjectColor
            );

            if (SelectionUtils::snapIndicatorFill) {
                ccDrawSolidRect(
                    m_swipeStart, m_swipeEnd, 
                    color_cast<ccColor4F>(misc::setOpacity(col, SelectionUtils::selectionRectFill.get()))
                );
            }
            
            if (SelectionUtils::selectionRectThickness.get() == 1.0f) {
                ccDrawColor4B(col);
                ccDrawRect(m_swipeStart, m_swipeEnd);
            }
            else {
                glLineWidth(SelectionUtils::selectionRectThickness);

                ccDrawColor4B(col);
                ccDrawRect(m_swipeStart, m_swipeEnd);

                glLineWidth(1.0f);
            }
        }

        const bool ret = m_swipeActive;
        m_swipeActive = false;
        GD::EditorUI::draw();
        m_swipeActive = ret;
    }





    void Feature::onEditor() {
        auto self = editor::ui<SelectionUtils::EditorUI>();

        feature.registerKeybind<"snap-selection">([self] (bool down, bool repeat) {
            if (down && !repeat && !selection::empty()) {
                self->snapSelection(selection::getFirst());
            }
        });

        self->addEventListener(alpha::editor_touch::TouchBegin(), [self] (alpha::editor_touch::TouchAction& ret, alpha::dispatcher::Touch* touch) {
            if (touch->getButton() != MouseInputData::Button::Left) {
                return alpha::editor_touch::TouchAction::Swallow;
            }
            
            auto fields = self->m_fields.self();

            // disable snap and do our own thing :3 (idk if snap obj would b valid rn and i dont feel like testing so i wont check for it)
            if (SelectionUtils::enabled() && GameManager::sharedState()->getGameVariable(GameVar::EnableSnap) && !selection::empty()) {
                GameManager::sharedState()->setGameVariable(GameVar::EnableSnap, false);
                fields->prollySnapping = true;

                // i dont exactly remember y i need this and cant just use a member variable but im trusting
                // past me for all the logic - current me doesnt wanna figure that stuff out
                fields->correctLastTouchPos = editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch);
            }
            else {
                fields->prollySnapping = false;
            }

            return alpha::editor_touch::TouchAction::Swallow;
        }, Priority::Late);

        self->addEventListener(alpha::editor_touch::TouchMoved(), [self] (alpha::dispatcher::Touch* touch) {
            self->m_fields->correctLastTouchPos = editor::layer()->m_objectLayer->convertTouchToNodeSpace(touch);
        });

        self->addEventListener(alpha::editor_touch::TouchEnded(), [self] (alpha::dispatcher::Touch* touch) {
            auto fields = self->m_fields.self();

            fields->continueSwipeRet = self->m_continueSwipe;
            fields->snapObjectRet = self->getSnapObject();
        }, Priority::Early);
        self->addEventListener(alpha::editor_touch::TouchEnded(), [self] (alpha::dispatcher::Touch* touch) {
            auto fields = self->m_fields.self();

            if (touch->getButton() != MouseInputData::Button::Left || !self->m_fields->prollySnapping) {
                return;
            }

            GameManager::sharedState()->setGameVariable(GameVar::EnableSnap, true);

            if (fields->continueSwipeRet && fields->snapObjectRet) {
                self->snapSelection(fields->snapObjectRet);

                return;
            }

            fields->prollySnapping = false;
        }, Priority::Late);
    }

    void Feature::onUpdate() {
        auto self = editor::ui<SelectionUtils::EditorUI>();

        if (selection::empty() || !SelectionUtils::enabled()) {
            return;
        }

        const bool shouldntColorObjects = self->m_colorOverlay || self->m_hsvOverlay;

        const auto selectionCol = SelectionUtils::chroma 
            ? sillyedit::utils::getChroma<ccColor3B>(sillyedit::utils::ChromaNode::SelectionUtilsDefault) 
            : SelectionUtils::selectedObjectColor;
        const auto snapCol = SelectionUtils::chroma 
            ? sillyedit::utils::getChroma<ccColor3B>(sillyedit::utils::ChromaNode::SelectionUtilsInvert) 
            : SelectionUtils::snapObjectColor;

        // touches happen before schedulers so this works :3c
        if (!shouldntColorObjects) {
            for (auto obj : selection::getExt()) {
                obj->selectObject(selectionCol);
            }
        }

        if (const auto obj = self->getSnapObject(); obj && self->m_continueSwipe && self->m_fields->prollySnapping) {
            obj->selectObject(snapCol);

            if (!SelectionUtils::snapIndicator) {
                return;
            }

            const auto pos = self->getSnappedPos(obj);
            const auto scale = ui::ssize(obj) / 2.0f;
            const auto theta = kmDegreesToRadians(-obj->getRotation());

            const CCPoint v[] = {
                CCPoint{-scale.width, -scale.height}.rotateByAngle(CCPoint{}, theta) + pos,
                CCPoint{-scale.width, scale.height}.rotateByAngle(CCPoint{}, theta) + pos,
                CCPoint{scale.width, scale.height}.rotateByAngle(CCPoint{}, theta) + pos,
                CCPoint{scale.width, -scale.height}.rotateByAngle(CCPoint{}, theta) + pos
            };

            sillyedit::utils::getGridDraw()->drawPolygon(
                v, 4, color_cast<ccColor4F>(misc::setOpacity(color_cast<ccColor4B>(snapCol), SelectionUtils::snapIndicatorFill.get())),
                SelectionUtils::snapIndicatorThickness, color_cast<ccColor4F>(snapCol)
            );
        }
    }
}