#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/SetupMoveCommandPopup.hpp>
#include <feature/include.hpp>
#include <utils/include.hpp>

namespace Fixes {
    class $feature(Fixes) {
        void setup() override {
            m_data.incompatMods = TINKER_EDIT_ID;
            m_data.incompatMessage = "some of these are also functionality in tinker but they should work fine together";
        }
    } feature;

    class $feature_modify(EditorUI) {
        static void onModify(auto& self) {
            (void)self.setHookPriority("EditorUI::onUpdateDeleteFilter", geode::Priority::Replace);
            (void)self.setHookPriority("EditorUI::updateDeleteButtons", geode::Priority::Replace);
        }

        void onUpdateDeleteFilter(cocos2d::CCObject* sender);
        void updateDeleteButtons();
        void selectObject(GameObject* object, bool ignoreFilter);
        bool handleAction(int action, bool down, double timestamp);
    };

    class $feature_modify(GJBaseGameLayer) {
        struct Fields {
            bool loading = false;
        };
        
        void loadUpToPosition(float position, int order, int channel);
        void processAreaEffects(std::vector<EnterEffectInstance>* effects, GJAreaActionType type, float dt, bool visibleFrame);
    };

    class $feature_modify(PlayerObject) {
        void collidedWithSlopeInternal(float dt, GameObject* object, bool forced);
    };
    

    class $feature_modify(SetupMoveCommandPopup) {
        void valueDidChange(int tag, float value);
    };

    class $setting_category("fixes-logo.png"_spr, "Misc fixes to some aspects of the editor");

    inline Setting<bool> fixAreaCorruption{
        "Fix Area Corruption", feature, true, "area triggers can no longer fuck up ur saves"
    };
    inline Setting<bool> fixObjectInfoLabel{
        "Fix Object Info Label", feature, true, "sometimes the label doesnt always show/update, this fixes that"
    };
    inline Setting<bool> fixIgnoreDamageWave{
        "Fix Ignore Damage Wave", feature, true
    };
    inline Setting<bool> sameIDCustomFilter{
        "Same ID Custom Filter", feature, true, "still allow updating custom filters if multiple objects of the same id are selected"
    };
    inline Setting<bool> dontClearSmallStep{
        "Dont Clear Small Step", feature, true
    };
    inline Setting<bool> ignoreDamageInPlaytest{
        "Ignore Damage In Playtest", feature, true
    };
}