#include <utils/include.hpp>
#include "shared.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace BetterLayers {
    EditorUI::Fields::~Fields() {
        sillyedit::shared::getLayerSettingsPtr() = nullptr;
    }

    void EditorUI::updateLayerMenu() {
        auto fields = m_fields.self();

        if (!fields->newLayerMenu) {
            return;
        }

        // editor technically not initialized yet when im calling in init so i cant call thru my api (mayb ill fix this eventually)
        const auto layer = m_editorLayer->m_currentLayer;

        if (layer == editor::constants::ALL_LAYERS) {
            fields->layerInput->setString("All");
        }
        else {
            fields->layerInput->setString(fmt::to_string(layer));
        }
        
        if (editor::layerLocked(layer)) {
            fields->layerInput->setTextColor(Col::Gold);
        }
        else {
            fields->layerInput->setTextColor(Col::White);
        }

        fields->lockLayerButton->setVisible(
            BetterLayers::lockButton 
            && GameManager::get()->getGameVariable(GameVar::LayerLocking) 
            && layer != editor::constants::ALL_LAYERS
        );
        if (fields->updateLockButton) {
            fields->lockLayerButton->setToggled(editor::layerLocked(layer));
        }
        
        fields->allLayersButton->setVisible(layer != editor::constants::ALL_LAYERS);

        fields->newLayerMenu->updateLayout();

        if (auto oldLayerMenu = m_currentLayerLabel->getParent()) {
            Setup(fields->newLayerMenu)
                .scale(oldLayerMenu)
                .anchor(Anchor::Right)
                .pos(ui::right(oldLayerMenu))
                .order(oldLayerMenu);

            oldLayerMenu->setVisible(false);
        }

        if (fields->nextFreeButton) {
            fields->nextFreeButton->setVisible(BetterLayers::nextFreeButton);
        }
        else if (fields->lockLayerButton) {
            fields->lockLayerButton->setVisible(BetterLayers::lockButton);
        }  
        else if (fields->layerSettingsButton) {
            fields->layerSettingsButton->setVisible(BetterLayers::layerSettingsButton);
        }
    }

    

    void EditorUI::updateGroupIDLabel() {
        GD::EditorUI::updateGroupIDLabel();

        this->updateLayerMenu();
    }

    // so when clicking on an unselectable object the undo queue doesnt get filled up
    void EditorUI::createUndoSelectObject(bool redo) {
        GD::EditorUI::createUndoSelectObject(redo);

        m_fields->canDestroyUndo = true;
    }

    bool EditorUI::canSelectObject(GameObject* object) {
        if (!BetterLayers::enabled()) {
            return GD::EditorUI::canSelectObject(object);
        }

        if (!object || !GD::EditorUI::canSelectObject(object)) {
            return false;
        }

        auto settings = sillyedit::shared::getLayerSettingsPtr();

        if (!settings) {
            return true;
        }

        bool canSelect = true;

        if (BetterLayers::unselectableUnfocusedLayers || BetterLayers::unselectableHiddenLayers) {
            if (BetterLayers::unselectableUnfocusedLayers) {
                if (auto res = settings->getFocusedLayer(); res.has_value() && object->m_editorLayer != res.value() && object->m_editorLayer2 != res.value()) {
                    canSelect = false;
                }
            }
            if (BetterLayers::unselectableHiddenLayers) {
                canSelect = !settings->isLayerHidden(object->m_editorLayer) && !settings->isLayerHidden(object->m_editorLayer2);
            }
        }

        return canSelect;
    }

    void EditorUI::selectObjects(CCArray* objects, bool ignoreFilter) {
        if (!BetterLayers::enabled()) {
            return GD::EditorUI::selectObjects(objects, ignoreFilter);
        }

        if (ignoreFilter) {
            return GD::EditorUI::selectObjects(objects, ignoreFilter);
        }
        
        auto settings = sillyedit::shared::getLayerSettingsPtr();

        if (!settings) {
            return GD::EditorUI::selectObjects(objects, ignoreFilter);
        }

        auto validObjs = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(objects)) {
            if (!obj) {
                continue;
            }
            
            if (BetterLayers::unselectableUnfocusedLayers) {
                if (auto res = settings->getFocusedLayer(); res.has_value() && obj->m_editorLayer != res.value() && obj->m_editorLayer2 != res.value()) {
                    continue;
                }
            }
            if (BetterLayers::unselectableHiddenLayers) {
                if (settings->isLayerHidden(obj->m_editorLayer) || settings->isLayerHidden(obj->m_editorLayer2)) {
                    continue;
                }
            }

            validObjs->addObject(obj);
        }

        if (validObjs->count()) {
            GD::EditorUI::selectObjects(validObjs, ignoreFilter);
        }
        else if (m_fields->canDestroyUndo) {
            m_editorLayer->m_undoObjects->removeLastObject(false);

            m_fields->canDestroyUndo = false;
        }
    }





    void Feature::onEditor() {
        auto self = editor::ui<BetterLayers::EditorUI>();

        self->m_editorLayer->m_currentLayer = self->m_editorLayer->m_level->m_lastBuildGroupID;
    }

    void Feature::onUpdate() {
        // fuck you
        if (BetterLayers::enabled() && sillyedit::utils::isBetterEditLoaded()) {
            editor::ui<BetterLayers::EditorUI>()->m_currentLayerLabel->setVisible(false);
        }
    }

    void Feature::onToggled(bool enabled) {
        auto self = editor::ui<BetterLayers::EditorUI>();
        auto fields = self->m_fields.self();

        if (!enabled) {
            if (fields->newLayerMenu) {
                self->m_uiItems->removeObject(fields->newLayerMenu);
                fields->newLayerMenu->removeMeAndCleanup();
            }
            fields->newLayerMenu = nullptr;
            fields->layerInput = nullptr;
            fields->nextFreeButton = nullptr;
            fields->allLayersButton = nullptr;
            fields->layerSettingsButton = nullptr;
            fields->lockLayerButton = nullptr;
            fields->settings = nullptr;
            sillyedit::shared::getLayerSettingsPtr() = nullptr;

            auto oldLayerMenu = self->m_currentLayerLabel->getParent();

            // lowk no clue y this just works with showUI but ill take it
            oldLayerMenu->setVisible(true);

            if (auto layerLockButton = *Query(self).byID("lock-layer-menu").byID("lock-layer-button")) {
                layerLockButton->setVisible(true);
            }
            if (auto sprite = *Query(self).byID<CCSprite>("layed-locked-sprite")) {
                sprite->m_bDontDraw = false;
            }

            self->updateGroupIDBtn2();

            return;
        }

        // will i make this a ccobject managed obj in the future, mayb if i remember
        fields->settings = std::make_unique<LayerSettings>();

        fields->layerSettingsButton = ui::buttonFrame(resources::frame::OPTIONS_BUTTON, [self] (auto) {
            if (editor::currentLayer() == editor::constants::ALL_LAYERS) {
                EditAllLayersPopup::create(self->m_fields->settings.get())->show();
            }
            else {
                EditLayerPopup::create(self->m_fields->settings.get())->show();
            }
        })
            .id("layer-settings-button"_spr)
            .scaleToFit((LAYER_SHIFT_BUTTON_SIZE + LAYER_EXTRA_BUTTON_SIZE) / 2);

        fields->allLayersButton = ui::buttonFrame(resources::frame::BLUE_ARROW, [self] (auto) {
            self->onGoToBaseLayer(nullptr);
        })
            .id("next-free-layer-button"_spr)
            .scaleToFit(LAYER_EXTRA_BUTTON_SIZE);

        fields->lockLayerButton = ui::togglerSprite("lock-off.png"_spr, "lock-on.png"_spr, [self] (auto, bool toggled) {
            self->m_fields->updateLockButton = false;

            editor::lockLayer(editor::currentLayer(), toggled);
            
            self->m_fields->updateLockButton = true;
        })
            .id("lock-layer-button"_spr);

        fields->layerInput = ui::input(LAYER_INPUT_SIZE, "All", [self] (const std::string& str) {
            if (str == "a" || str == "A") {
                editor::setLayer(editor::constants::ALL_LAYERS);
            }
            else if (str.contains('A') || str.contains('l')) {
                self->m_fields->layerInput->setString(string::remove(str, "Al"));
            }
            else if (!str.empty()) {
                if (auto res = utils::numFromString<int>(str); res.isOk()) {
                    editor::setLayer(std::clamp(res.unwrap(), -1, editor::constants::MAX_LAYERS));
                }
            }
        });

        Setup(fields->layerInput)
            .id("layer-input"_spr)
            .layout(ui::anchor())
            .layoutNextGap(INPUT_GAP).layoutPrevGap(INPUT_GAP)
            .filter("aA1234567890")
            .maxCharCount(4)
            .fontScale(0.45f)
            .children(
                ui::menu()
                    .id("lock-layer-menu"_spr)
                    .size(CCSizeZero)
                    .layoutAnchor(Anchor::TopRight, false).layoutAnchorOffset(-4.0f, -4.0f)
                    .children(
                        Setup(fields->lockLayerButton)
                            .pos(CCPoint{})
                            .scaleToFit(LAYER_LOCK_SIZE / fields->layerInput->getScale())
                    )
            );

        fields->nextFreeButton = ui::buttonFrame(resources::frame::PLUS_BUTTON, [self] (auto) {
            // hjfod highway robbery
            std::set<short> usedLayers;
            
            for (auto obj : CCArrayExt<GameObject*>(self->m_editorLayer->m_objects)) {
                usedLayers.insert(obj->m_editorLayer);
                usedLayers.insert(obj->m_editorLayer2);
            }

            short nextFree;
            for (nextFree = 0; nextFree < std::numeric_limits<short>::max(); nextFree++) {
                if (!usedLayers.contains(nextFree)) {
                    break;
                }
            }
            
            editor::setLayer(nextFree);
        })
            .id("next-free-layer-button"_spr)
            .scaleToFit(LAYER_EXTRA_BUTTON_SIZE);

        auto oldLayerMenu = self->m_currentLayerLabel->getParent();

        oldLayerMenu->setVisible(false);

        if (auto layerLockButton = *Query(self).byID("lock-layer-menu").byID("lock-layer-button")) {
            layerLockButton->setVisible(true);
        }
        if (auto sprite = *Query(self).byID<CCSprite>("layed-locked-sprite")) {
            sprite->m_bDontDraw = false;
        }

        fields->newLayerMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(GAP)
            .autoScale(false)
            .grow()
        )
            .id("new-layer-menu"_spr)
            .children(
                fields->layerSettingsButton,
                fields->allLayersButton,
                ui::buttonFrame(resources::frame::PINK_ARROW, [self] (auto) {
                    self->onGroupDown(nullptr);
                })
                    .id("prev-layer-button"_spr)
                    .scaleToFit(LAYER_SHIFT_BUTTON_SIZE),
                fields->layerInput,
                ui::buttonFrame(resources::frame::PINK_ARROW, [self] (auto) {
                    self->onGroupUp(nullptr);
                })
                    .id("next-layer-button"_spr)
                    .scaleToFit(LAYER_SHIFT_BUTTON_SIZE)
                    .flipX(),
                fields->nextFreeButton
            )
            .parent(self)
            .addTo(self->m_uiItems);

        self->updateLayerMenu();
    }

    void Feature::onUIUpdated(float scale) {
        editor::ui<BetterLayers::EditorUI>()->updateLayerMenu();
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        editor::ui<BetterLayers::EditorUI>()->updateLayerMenu();
    }
}