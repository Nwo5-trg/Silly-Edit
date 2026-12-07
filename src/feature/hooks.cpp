#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <alphalaneous.tinker/UIScaling.hpp>
#include <utils/include.hpp>
#include "feature-manager.hpp"

using namespace geode::prelude;

class $modify(EditorUI) {
    static void onModify(auto& self) {
        (void)self.setHookPriorityPost("EditorUI::init", Priority::VeryLate - 1);
    }

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        sillyedit::features::FeatureManager::get()->onEditorInit();

        this->addEventListener(tinker::api::ui_scaling::UIScaleUpdated(), [] (float scale, bool) {
            sillyedit::features::FeatureManager::get()->onEditorUIUpdated(scale);
        });
        
        return true;
    }
};

class $modify(LevelEditorLayer) {
    void updateEditor(float dt) {
        LevelEditorLayer::updateEditor(dt);

        sillyedit::features::FeatureManager::get()->onEditorUpdate();
    }
};