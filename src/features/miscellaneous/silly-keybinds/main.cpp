#include <alphalaneous.editortab_api/API.hpp>
#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;

namespace SillyKeybinds {
    void Feature::onEditor() {
        auto self = editor::ui();

        feature.registerKeybind<"make-object-invisible">([self] (bool down, bool) {
            if (!down || selection::empty() || editor::isPlaytesting()) {
                return;
            }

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

            editor::update();
        });

        feature.registerKeybind<"restart-playtest">([self] (bool down, bool repeat) {
            if (!down || repeat || !editor::isPlaytesting()) {
                return;
            }

            editor::ui()->m_playtestStopBtn->activate();
            editor::ui()->m_playtestBtn->activate();
        });

        feature.registerKeybind<"previous-z-layer">([self] (bool down, bool) {
            if (!down || selection::empty() || editor::isPlaytesting()) {
                return;
            }

            for (auto obj : selection::getExt()) {
                object::setZOrder(obj, object::zOrder(obj) - 1);
            }

            editor::update();
        });
        
        feature.registerKeybind<"next-z-layer">([self] (bool down, bool) {
            if (!down || selection::empty() || editor::isPlaytesting()) {
                return;
            }

            for (auto obj : selection::getExt()) {
                object::setZOrder(obj, object::zOrder(obj) + 1);
            }

            editor::update();
        });

        feature.registerKeybind<"previous-editor-layer">([self] (bool down, bool) {
            if (!down || selection::empty() || editor::isPlaytesting()) {
                return;
            }

            for (auto obj : selection::getExt()) {
                object::setLayer(obj, std::max(object::layer(obj) - 1, 0));
            }

            editor::update();
        });
        
        feature.registerKeybind<"next-editor-layer">([self] (bool down, bool) {
            if (!down || selection::empty() || editor::isPlaytesting()) {
                return;
            }

            for (auto obj : selection::getExt()) {
                object::setLayer(obj, std::min(object::layer(obj) + 1, editor::constants::MAX_LAYERS));
            }

            editor::update();
        });

        feature.registerKeybind<"previous-toolbar-tab">([self] (bool down, bool) {
            if (!down || editor::isPlaytesting()) {
                return;
            }

            if (auto mode = alpha::editor_tabs::getCurrentMode()) {
                mode->previousTab();
            }
        });

        feature.registerKeybind<"next-toolbar-tab">([self] (bool down, bool) {
            if (!down || editor::isPlaytesting()) {
                return;
            }

            if (auto mode = alpha::editor_tabs::getCurrentMode()) {
                mode->nextTab();
            }
        });
    }
}