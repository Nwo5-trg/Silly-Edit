#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace TriggerTypeBoxes {
    void LevelEditorLayer::drawTriggerTypeBoxes(GameObject* obj, nwo5::nodes::SillyDrawNode* draw) {
        if (obj->m_classType != GameObjectClassType::Effect || !obj->isVisible() || obj->m_isDisabled || obj->m_greenDebugDraw || obj->m_objectID == 749) {
            return;
        }

        const auto opacity = obj->getOpacity();

        if (!opacity) {
            return;
        }

        auto trigger = static_cast<EffectGameObject*>(obj);
        const CCSize scale{trigger->m_scaleX, trigger->m_scaleY};

        if (trigger->m_isTouchTriggered && TriggerTypeBoxes::touchTriggerIndicators) {
            const auto pos = ccAdd(
                trigger->getRealPosition(),
                sillyedit::utils::triggerHasBodyOffset(trigger->m_objectID) && TriggerTypeBoxes::offsetTouchTrigger 
                    ? editor::constants::TRIGGER_BODY_OFFSET 
                    : CCPoint{}
            );
            const auto col = misc::setOpacity(
                TriggerTypeBoxes::chroma 
                    ? sillyedit::utils::getChroma<ccColor4B>() 
                    : color_cast<ccColor4B>(TriggerTypeBoxes::touchTriggerColor.get()),
                opacity
            );

            const auto touchRadius = TriggerTypeBoxes::touchTriggerSize / 2;
            const auto touchMultiRadius = touchRadius + TriggerTypeBoxes::multiTriggerDistance / 2;

            if (trigger->m_isMultiTriggered && TriggerTypeBoxes::multiTriggerIndicators) {
                draw->drawRect(
                    pos - scale * touchMultiRadius,
                    pos + scale * touchMultiRadius, Col::Clear,
                    TriggerTypeBoxes::thickness / (TriggerTypeBoxes::scaleWithZoom ? editor::zoom() : 1.0f),
                    color_cast<ccColor4F>(misc::setOpacity(
                        col, sillyedit::utils::modifyOpacity(col.a, TriggerTypeBoxes::multiTriggerOpacity.get())
                    ))
                );
            }

            draw->drawRect(
                pos - scale * touchRadius,
                pos + scale * touchRadius,
                color_cast<ccColor4F>(misc::setOpacity(
                    col, sillyedit::utils::modifyOpacity(col.a, TriggerTypeBoxes::touchTriggerFill.get())
                )),
                TriggerTypeBoxes::thickness / (TriggerTypeBoxes::scaleWithZoom ? editor::zoom() : 1.0f), color_cast<ccColor4F>(col)
            );

            return;
        }

        if (trigger->m_isSpawnTriggered && TriggerTypeBoxes::spawnTriggerIndicators) {
            const auto pos = ccAdd(
                trigger->getRealPosition(),
                sillyedit::utils::triggerHasBodyOffset(trigger->m_objectID)
                    ? editor::constants::TRIGGER_BODY_OFFSET
                    : CCPoint{}
            );
            const auto col = misc::setOpacity(
                TriggerTypeBoxes::chroma 
                    ? sillyedit::utils::getChroma<ccColor4B>() 
                    : color_cast<ccColor4B>(TriggerTypeBoxes::spawnTriggerColor.get()),
                opacity
            );

            const auto spawnRadius = TriggerTypeBoxes::spawnTriggerSize / 2;
            const auto spawnMultiRadius = spawnRadius + TriggerTypeBoxes::multiTriggerDistance / 2;

            if (trigger->m_isMultiTriggered && TriggerTypeBoxes::multiTriggerIndicators) {
                draw->drawEllipse(
                    pos, scale * spawnMultiRadius, Col::Clear, 32,
                    TriggerTypeBoxes::thickness / (TriggerTypeBoxes::scaleWithZoom ? editor::zoom() : 1.0f),
                    color_cast<ccColor4F>(misc::setOpacity(
                        col, sillyedit::utils::modifyOpacity(col.a, TriggerTypeBoxes::multiTriggerOpacity.get())
                    ))
                );
            }

            draw->drawEllipse(
                pos, scale * spawnRadius,
                color_cast<ccColor4F>(misc::setOpacity(
                    col, sillyedit::utils::modifyOpacity(col.a, TriggerTypeBoxes::spawnTriggerFill.get())
                )),
                32, TriggerTypeBoxes::thickness / (TriggerTypeBoxes::scaleWithZoom ? editor::zoom() : 1.0f), color_cast<ccColor4F>(col)
            );

            return;
        }
    }



    void LevelEditorLayer::updateDebugDraw() {
        if (!TriggerTypeBoxes::enabled()) {
            return GD::LevelEditorLayer::updateDebugDraw();
        }

        const auto ret = m_drawTriggerBoxes;
        m_drawTriggerBoxes = false;

        GD::LevelEditorLayer::updateDebugDraw();

        m_drawTriggerBoxes = ret;

        auto draw = TriggerTypeBoxes::drawInfront ? sillyedit::utils::getOverlayDraw() : sillyedit::utils::getGridDraw();
        
        editor::forEachInSection([this, draw] (GameObject* obj) {
            this->drawTriggerTypeBoxes(obj, draw);
        });
    }
}