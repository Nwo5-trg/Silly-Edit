#include <alphalaneous.alphas-ui-pack/API.hpp>
#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include <alphalaneous.good_grid/API.hpp>
#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace Shenanigans {
    void EditorUI::constrainGameLayerPosition(float x, float y) {
        if (Shenanigans::enabled() && Shenanigans::noConstrainPosition && !m_editorLayer->m_initializing) {
            GD::EditorUI::constrainGameLayerPosition(std::numeric_limits<float>::lowest(), std::numeric_limits<float>::max());
        }
        else {
            GD::EditorUI::constrainGameLayerPosition(x, y);
        }
    };





    void Feature::onEditor() {
        auto self = editor::ui<Shenanigans::EditorUI>();
        auto fields = self->m_fields.self();

        self->addEventListener(alpha::editor_touch::events::HandleTap(), [self] (cocos2d::CCTouch*& touch, bool&, bool&, float& distance) {
            if (!Shenanigans::enabled() || self->m_swipeSelected || distance >= 20.0f || (self->m_snapObject && self->m_editingObject)) {
                return;
            }

            const auto trySingleSelect = self->m_selectedMode == 3 
                && self->m_touchID == -1 
                && self->m_rotationTouchID == -1 && self->m_scaleTouchID == -1 && self->m_transformTouchID == -1
                && Shenanigans::alwaysSingleSelect && selection::count() > 1;
            const auto tryEmptyDeselect = self->m_selectedMode == 3 
                && self->m_rotationTouchID == -1 && self->m_scaleTouchID == -1 && self->m_transformTouchID == -1
                && Shenanigans::clickEmptyToDeselect && !selection::empty();

            const auto world = self->getTouchPoint(touch, nullptr);

            if ((trySingleSelect || tryEmptyDeselect) && !sillyedit::utils::findUITextInputs(world)) {
                auto objs = editor::layer()->objectsAtPosition(self->m_editorLayer->m_objectLayer->convertToNodeSpace(world));

                if (!objs->count() && tryEmptyDeselect) {
                    selection::clear(true);

                    editor::update(false, true);
                }
                else if (objs->count() && trySingleSelect) {
                    selection::set(static_cast<GameObject*>(objs->firstObject()), true, true, true, true);
                            
                    editor::update();
                }
            }
        }, Priority::Late);

        self->addEventListener(alpha::editor_touch::events::InitializeSnapObject(), [self] (cocos2d::CCTouch*& touch) {
            if (Shenanigans::enabled() && Shenanigans::noAltDuplicate) {
                self->m_fields->altDownRet = CCKeyboardDispatcher::get()->m_bAltPressed;
                CCKeyboardDispatcher::get()->m_bAltPressed = false;
            }
        }, Priority::Early);
        self->addEventListener(alpha::editor_touch::events::InitializeSnapObject(), [self] (cocos2d::CCTouch*& touch) {
            if (Shenanigans::enabled() && Shenanigans::noAltDuplicate) {
                CCKeyboardDispatcher::get()->m_bAltPressed = self->m_fields->altDownRet;
            }
        }, Priority::Late);

        fields->defaultGridSize = alpha::grid::getGridBoundsSize();
        
        if (Shenanigans::noConstrainPosition) {
            alpha::grid::overrideGridBoundsSize({std::numeric_limits<float>::max(), fields->defaultGridSize.height});
        }
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        auto self = editor::ui<Shenanigans::EditorUI>();
        auto fields = self->m_fields.self();

        if (name == Shenanigans::noConstrainPosition.name()) {
            if (Shenanigans::noConstrainPosition) {
                alpha::grid::overrideGridBoundsSize({std::numeric_limits<float>::max(), alpha::grid::getGridBoundsSize().height});
            }
            else {
                alpha::grid::overrideGridBoundsSize(fields->defaultGridSize);
            }
        }
    }
}