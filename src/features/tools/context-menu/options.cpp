#include "include.hpp"

using namespace geode::prelude;

namespace CM {
    void Option::registerOptions(std::deque<Option>& options) {options = {
        Option{"Edit Group", {Condition::Default, [] {
            return editor::ui()->m_editGroupBtn->m_animationEnabled;
        }}, [] (bool) {
            editor::ui()->m_editGroupBtn->activate();
        }},
        Option{"Edit Object", {Condition::Default, [] {
            return editor::ui()->m_editObjectBtn->m_animationEnabled;
        }}, [] (bool) {
            editor::ui()->m_editObjectBtn->activate();
        }},
        Option{"Edit Extras", {Condition::Default, [] {
            return editor::ui()->m_editGroupBtn->m_animationEnabled;
        }}, [] (bool) {
            SetupObjectOptionsPopup::create(editor::ui()->m_selectedObject, editor::ui()->m_selectedObjects)->show();
        }},
        Option{"Edit Special", {Condition::Default, [] {
            return editor::ui()->m_editSpecialBtn->m_animationEnabled;
        }}, [] (bool) {
            editor::ui()->m_editSpecialBtn->activate();
        }},
        Option{"Create Mode", Condition::Static, [] (bool) {
            editor::ui()->toggleMode(editor::ui()->m_buildModeBtn);
        }},
        Option{"Edit Mode", Condition::Static, [] (bool) {
            editor::ui()->toggleMode(editor::ui()->m_editModeBtn);
        }},
        Option{"Delete Mode", Condition::Static, [] (bool) {
            editor::ui()->toggleMode(editor::ui()->m_deleteModeBtn);
        }},
        Option{"View Mode", Condition::Static, [] (bool) {
            editor::ui()->toggleMode(editor::ui()->m_viewModeBtn);
        }},
        Option{"Flip X", [] (bool) {
            if (selection::count()) {
                editor::ui()->flipObjectsY(selection::get());
                editor::update();
            }
        }},
        Option{"Flip Y", [] (bool) {
            if (selection::count()) {
                editor::ui()->flipObjectsY(selection::get());
                editor::update();
            }
        }},
        Option{{"Scale", "Scale XY"}, [] (bool specialDown) {
            if (editor::ui()->m_scaleControl->isVisible()) {
                editor::ui()->deactivateScaleControl();
            }
            else {
                editor::activateScaleControl(specialDown);
            }
        }},
        Option{"Transform", [] (bool) {
            if (editor::ui()->m_transformControl->isVisible()) {
                editor::ui()->deactivateTransformControl();
            }
            else {
                editor::activateTransformControl();
            }
        }},
        Option{"Select All", Condition::Static, [] (bool) {
            editor::ui()->selectAll();
        }},
        Option{"Deselect All", Condition::Static, [] (bool) {
            editor::ui()->deselectAll();

            editor::update();
        }},
        Option{"Delete", [] (bool) {
            editor::ui()->onDeleteSelected(nullptr);
        }},
        Option{{"Copy", "Copy Values"}, {Condition::Default, [] {
            return editor::ui()->m_copyBtn->m_animationEnabled;
        }}, [] (bool specialDown) {
            if (specialDown) {
                editor::ui()->m_copyValuesBtn->activate();
            }
            else {
                editor::ui()->m_copyBtn->activate();
            }
        }},
        Option{"Paste", {Condition::Static, [] {
            return editor::ui()->m_pasteBtn->m_animationEnabled;
        }}, [] (bool) {
            editor::ui()->m_pasteBtn->activate();
        }},
        Option{{"Paste State", "Paste Colors"}, {Condition::Default, [] {
            return editor::ui()->m_pasteStateBtn->m_animationEnabled;
        }}, [] (bool specialDown) {
            if (specialDown) {
                editor::ui()->m_pasteColorBtn->activate();
            }
            else {
                editor::ui()->m_pasteStateBtn->activate();
            }
        }},
        Option{"Duplicate", {Condition::Default, [] {
            return editor::ui()->m_copyPasteBtn->m_animationEnabled;
        }}, [] (bool) {
            editor::ui()->m_copyPasteBtn->activate();
        }},
        Option{"Toggle Invisible", [] (bool) {
            if (sillyedit::settings::invisibleWithGroup) {
                bool hasGroup = false;

                for (auto obj : selection::getExt()) {
                    hasGroup = object::hasGroup(obj, sillyedit::settings::invisibleWithGroup);

                    if (!hasGroup) {
                        break;
                    }
                }

                if (hasGroup) {
                    object::removeGroup(selection::get(), sillyedit::settings::invisibleWithGroup);
                }
                else {
                    object::addGroup(selection::get(), sillyedit::settings::invisibleWithGroup);
                }
            }
            else {
                bool isHide = false;

                for (auto obj : selection::getExt()) {
                    isHide = obj->m_isHide;

                    if (!isHide) {
                        break;
                    }
                }

                for (auto obj : selection::getExt()) {
                    obj->m_isHide = !isHide;
                }
            }
        }},
        Option{"Go To Layer", [] (bool) {
            std::optional<int> layer = std::nullopt;

            for (auto obj : selection::getExt()) {
                const auto lastLayer = layer;

                layer = obj->m_editorLayer2 ? obj->m_editorLayer2 : obj->m_editorLayer2;

                if (!lastLayer.has_value()) {
                    continue;
                }

                if (lastLayer.value() != layer) {
                    layer = editor::constants::ALL_LAYERS;

                    break;
                }
            }

            if (layer.has_value()) {
                editor::setLayer(layer.value());
            }
        }}
    };}

    bool Option::enabled() const {
        return m_enabled ? *m_enabled != "Disabled" : false;
    }

    GenericSetting* Option::getSetting(std::string suffix) {
        return sillyedit::settings::SettingsManager::get()->getSetting(feature.id(), sillyedit::settings::generateKey(name.label + suffix, feature.id()));
    }
}