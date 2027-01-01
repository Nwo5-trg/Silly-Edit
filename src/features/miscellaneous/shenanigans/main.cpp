#include <alphalaneous.alphas-ui-pack/API.hpp>
#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include <alphalaneous.good_grid/API.hpp>
#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static CCTextInputNode* findUITextInputs(cocos2d::CCPoint pos) {
    std::vector<CCTextInputNode*> inputs;

    auto find = [&] (this auto&& self, CCNode* node) -> void {
        for (auto node : node->getChildrenExt()) {
            if (!node->isVisible()) {
                continue;
            }

            if (node->getChildrenCount() >= 3 && typeinfo_cast<CCTextInputNode*>(node)) {
                inputs.push_back(static_cast<CCTextInputNode*>(node));
            }
            else {
                self(node);
            }
        }
    };

    for (auto node : std::initializer_list<CCNode*>{editor::ui()->m_scaleControl, editor::ui()->m_rotationControl, editor::ui()->m_transformControl, editor::ui()}) {
        find(node);
        
        for (auto input : inputs) {
            const auto rect = input->boundingBox();

            if (CCRect{rect.origin - rect.size / 2, rect.size}.containsPoint(
                input->getParent()->convertToNodeSpace(pos)
            )) {
                return input;
            }
        }
    }

    return nullptr;
}

namespace Shenanigans {
    bool EditorWindowPopup::initWindow(GD::EditorUI* editorUI, float width, float height, int windowID, int unused) {
        if (Shenanigans::enabled() && Shenanigans::bypassEditorWindowScale && !m_isEmotePicker && m_resizeMode == 2) {
            m_minScale = 0.2f;
            m_maxScale = 2.0f;
        }

        return GD::EditorWindowPopup::initWindow(editorUI, width, height, windowID, unused);
    }





    void EditorUI::constrainGameLayerPosition(float x, float y) {
        if (Shenanigans::enabled() && Shenanigans::noConstrainPosition && !m_editorLayer->m_initializing) {
            GD::EditorUI::constrainGameLayerPosition(std::numeric_limits<float>::lowest(), std::numeric_limits<float>::max());
        }
        else {
            GD::EditorUI::constrainGameLayerPosition(x, y);
        }
    };





    bool CustomizeObjectLayer::init(GameObject* object, cocos2d::CCArray* objects) {
        if (!GD::CustomizeObjectLayer::init(object, objects)) {
            return false;
        }

        this->addOnEnterCallback([this] {
            if (Shenanigans::enabled() && Shenanigans::autoEditText && this->m_textButton) {
                this->m_textButton->activate();
            }
        });

        return true;
    }





    void Feature::onEditor() {
        auto self = editor::ui<Shenanigans::EditorUI>();
        auto fields = self->m_fields.self();

        self->addEventListener(alpha::editor_touch::TouchBegin(), [self] (alpha::editor_touch::TouchAction& ret, alpha::dispatcher::Touch* touch) {
            if (touch->getButton() != MouseInputData::Button::Left) {
                return;
            }

            auto fields = self->m_fields.self();

            fields->canDoubleClick = false;

            if (!fields->lastClick.has_value()) {
                fields->lastClick = {asp::Instant::now(), touch->getLocation()};

                return;
            }
            else if (fields->lastClick->time.elapsed() <= asp::Duration::fromMillis(500) && fields->lastClick->location.fuzzyEquals(touch->getLocation(), 5.0f)) {
                fields->canDoubleClick = true;
            }

            fields->lastClick = std::nullopt;
        });

        self->addEventListener(alpha::editor_touch::events::HandleTap(), [self] (cocos2d::CCTouch*& touch, bool&, bool&, float& distance) {
            if (!Shenanigans::enabled() || distance >= 20.0f || (self->m_snapObject && self->m_editingObject)) {
                return;
            }

            const auto isNotControlTouch = self->m_rotationTouchID == -1 && self->m_scaleTouchID == -1 && self->m_transformTouchID == -1;

            const auto trySingleSelect = Shenanigans::alwaysSingleSelect
                && self->m_selectedMode == 3 && self->m_touchID == -1 && isNotControlTouch
                && selection::count() > 1 && !self->m_swipeSelected;
            const auto tryEmptyDeselect = Shenanigans::clickEmptyToDeselect
                && self->m_selectedMode == 3 && isNotControlTouch
                && !selection::empty() && !self->m_swipeSelected;
            const auto tryDoubleClick = Shenanigans::doubleClickEdit 
                && self->m_selectedMode == 3 && isNotControlTouch
                && !selection::empty() && self->m_fields->canDoubleClick;

            const auto world = self->getTouchPoint(touch, nullptr);

            if ((trySingleSelect || tryEmptyDeselect || tryDoubleClick) && !findUITextInputs(world)) {
                auto objs = editor::layer()->objectsAtPosition(self->m_editorLayer->m_objectLayer->convertToNodeSpace(world));

                if (!objs->count() && tryEmptyDeselect) {
                    selection::clear(true);

                    editor::update(false, true);
                }
                else if (objs->count() && trySingleSelect && !tryDoubleClick) {
                    selection::set(static_cast<GameObject*>(objs->firstObject()), true, true, true, true);
                            
                    editor::update();
                }
                else if (tryDoubleClick && objs->count() == 1) {
                    const auto editGroup = Shenanigans::doubleClickEditGroup || (!Shenanigans::doubleClickEditGroup && Shenanigans::doubleClickModifier.down());
                    
                    if (editGroup) {
                        self->m_editGroupBtn->activate();
                    }
                    else {
                        self->m_editObjectBtn->activate();
                    }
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