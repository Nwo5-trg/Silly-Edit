#include "include.hpp"

using namespace geode::prelude;

namespace DefaultObjectOptions {
    GameObject* LevelEditorLayer::createObject(int key, CCPoint position, bool noUndo) {
        if (!DefaultObjectOptions::enabled() || !sillyedit::utils::shouldApplyCustomPlacedObjectOptions()) {
            return GD::LevelEditorLayer::createObject(key, position, noUndo);
        }

        auto objectString = fmt::format(
            "1,{},2,{},3,{}{}", key, position.x, position.y + editor::constants::OBJECT_STRING_POSITION_OFFSET.y, ObjectOptions::get()->getSimpleOptionsString()
        );
        
        if (DefaultObjectOptions::useJSON) {
            if (ObjectOptions::get()->defaultExists()) {
                objectString.append(ObjectOptions::get()->getDefaultOptionsString());
            }
            if (ObjectOptions::get()->idHasOptions(key)) {
                objectString.append(ObjectOptions::get()->getOptionsStringForID(key));
            }
        }

        if (auto i = objectString.find(';'); i != std::string::npos) {
            objectString = objectString.substr(0, i);
        }

        auto obj = object::create(objectString, !noUndo);

        if (!obj) {
            return nullptr;
        }

        if (obj->m_classType == GameObjectClassType::Effect) {
            auto trigger = static_cast<EffectGameObject*>(obj);

            trigger->m_bDisableScheduling = false;
            trigger->m_triggerTargetColor = ccColor3B{255, 255, 255};
            trigger->m_duration = 0.5f;
            trigger->m_legacyHSV = true;
        }

        // vibedecomp carry
        switch (obj->m_objectID) {
            case ObjectID::SongTrigger: [[fallthrough]];
            case ObjectID::EditSongTrigger: [[fallthrough]];
            case ObjectID::SFXTrigger: [[fallthrough]];
            case ObjectID::EditSFXTrigger: {
                auto trigger = static_cast<SFXTriggerGameObject*>(obj);

                trigger->m_volume = 1.0f;
                trigger->m_volumeNear = 1.0f;
                trigger->m_volumeMedium = 0.5f;
                trigger->m_volumeFar = 0.0f;
            break; }
            case ObjectID::KeyframeAnimationTrigger: {
                auto trigger = static_cast<KeyframeAnimTriggerObject*>(obj);

                trigger->m_timeMod = 1.0f;
                trigger->m_positionXMod = 1.0f;
                trigger->m_positionYMod = 1.0f;
                trigger->m_rotationMod = 1.0f;
                trigger->m_scaleXMod = 1.0f;
                trigger->m_scaleYMod = 1.0f;
            break; }
            case ObjectID::KeyframePoint: {
                auto trigger = static_cast<KeyframeGameObject*>(obj);

                trigger->m_keyframeGroup = 0;
                trigger->m_keyframeIndex = 0;
                trigger->m_referenceOnly = false;
                trigger->m_proximity = false;
                trigger->m_curve = false;
                trigger->m_closeLoop = false;
                trigger->m_timeMode = 0;
                trigger->m_unk760 = 0.0f;
                trigger->m_spawnDelay = 0.0f;
                trigger->m_previewArt = false;
                trigger->m_keyframeActive = false;
                trigger->m_autoLayer = false;
                trigger->m_direction = 0;
                trigger->m_revolutions = 0;
                trigger->m_lineOpacity = 1.0f;
            break; }
            case ObjectID::GradientTrigger: {
                auto trigger = static_cast<GradientTriggerObject*>(obj);

                trigger->m_blendingLayer = 1;
                trigger->m_blendingMode = 0;
                trigger->m_gradientID = 0;
                trigger->m_upBottomLeftID = 0;
                trigger->m_downBottomRightID = 0;
                trigger->m_leftTopLeftID = 0;
                trigger->m_rightTopRightID = 0;
                trigger->m_vertexMode = false;
                trigger->m_disable = false;
                trigger->m_disableAll = false;
                trigger->m_previewOpacity = 1.0f;
            break; }
            default: break;
        }

        switch(trigger::category(obj)) {
            case trigger::Category::Area: [[fallthrough]];
            case trigger::Category::EditArea: [[fallthrough]];
            case trigger::Category::AdvancedEnter: {
                auto trigger = static_cast<EnterEffectObject*>(obj);

                trigger->m_enterType = 0;
                trigger->m_length = 0;
                trigger->m_lengthVariance = 0;
                trigger->m_offset = 0;
                trigger->m_offsetVariance = 0;
                trigger->m_offsetY = 0;
                trigger->m_offsetYVariance = 0;
                trigger->m_moveDistance = 0;
                trigger->m_moveDistanceVariance = 0;
                trigger->m_areaScaleX = 0.0f;
                trigger->m_areaScaleXVariance = 0.0f;
                trigger->m_areaScaleY = 0.0f;
                trigger->m_areaScaleYVariance = 0.0f;
                trigger->m_moveAngle = 0;
                trigger->m_moveAngleVariance = 0;
                trigger->m_startAngle = false;
                trigger->m_relative = false;
                trigger->m_relativeFade = 0.0f;
                trigger->m_easingInType = EasingType::None;
                trigger->m_easingInRate = 2.0f;
                trigger->m_easingInBuffer = 0;
                trigger->m_easingOutType = EasingType::None;
                trigger->m_easingOutRate = 2.0f;
                trigger->m_easingOutBuffer = 0;
                trigger->m_moveX = 0;
                trigger->m_moveXVariance = 0;
                trigger->m_moveY = 0;
                trigger->m_moveYVariance = 0;
                trigger->m_tintChannelID = 0;
                trigger->m_property224 = 0;
                trigger->m_directionType = 0;
                trigger->m_xyMode = false;
                trigger->m_easeOutEnabled = false;
                trigger->m_modFront = 1.0f;
                trigger->m_modBack = 1.0f;
                trigger->m_areaTint = 0.0f;
                trigger->m_property285 = 0.0f;
                trigger->m_effectID = 0;
                trigger->m_areaRotation = 0.0f;
                trigger->m_areaRotationVariance = 0.0f;
                trigger->m_toOpacity = 0.0f;
                trigger->m_fromOpacity = 0.0f;
                trigger->m_inbound = false;
                trigger->m_hsvEnabled = false;
                trigger->m_deadzone = 0.0f;
                trigger->m_twoDirections = false;
                trigger->m_dontEditAreaParent = false;
                trigger->m_priority = 0;
                trigger->m_unk7d8 = 0;
                trigger->m_enterChannel = 0;
                trigger->m_useEffectID = false;
                trigger->m_negativeTargetX = false;
                trigger->m_areaRange = 0;
                trigger->m_unk7fc = 0;
            break; }
            case trigger::Category::Shader: {
                auto trigger = static_cast<ShaderGameObject*>(obj);

                trigger->m_speed = 1.0f;
                trigger->m_strength = 1.0f;
                trigger->m_outer = 1.0f;
                trigger->m_timeOff = 0.0f;
                trigger->m_waveWidth = 1.0f;
                trigger->m_targetX = 1.0f;
                trigger->m_targetY = 1.0f;
                trigger->m_fadeIn = 1.0f;
                trigger->m_fadeOut = 1.0f;
                trigger->m_screenOffsetX = 0.0f;
                trigger->m_screenOffsetY = 0.0f;
                trigger->m_invert = false;
                trigger->m_inner = 0.0f;
                trigger->m_maxSize = 0.0f;
                trigger->m_flip = false;
                trigger->m_rotate = false;
                trigger->m_dual = false;
                trigger->m_useX = false;
                trigger->m_useY = false;
                trigger->m_snapGrid = false;
                trigger->m_hardEdges = false;
                trigger->m_disableAll = false;
                trigger->m_zLayerMin = 0;
                trigger->m_zLayerMax = 0;
                trigger->m_animate = false;
                trigger->m_relative = false;
                trigger->m_editorDisabled = false;
            break; }
            default: break;
        }
        
        return obj;
    }

    



    void Feature::onEditor() {
        auto self = editor::layer<DefaultObjectOptions::LevelEditorLayer>();

        if (DefaultObjectOptions::useJSON) {
            ObjectOptions::get()->load();
        }

        ObjectOptions::get()->updateSimpleOptionsString(
            DefaultObjectOptions::dontFade,
            DefaultObjectOptions::dontEnter,
            DefaultObjectOptions::noGlow
        );
    }

    void Feature::onSettingChanged(std::string name, GenericSetting*) {
        if (name == "Dont Fade" || name == "Dont Enter" || name == "No Glow") {
            ObjectOptions::get()->updateSimpleOptionsString(
                DefaultObjectOptions::dontFade,
                DefaultObjectOptions::dontEnter,
                DefaultObjectOptions::noGlow
            );
        }
        else if (name == "Use JSON") {
            ObjectOptions::get()->load();
        }
    }
}