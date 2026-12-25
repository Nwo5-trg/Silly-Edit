#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace sillyedit::utils {
    class $modify(SharedEditorUI, EditorUI) {
        struct Fields {
            PlaybackMode playbackModeRet = PlaybackMode::Not;
            bool blockScrolling = false;
        };

        static void onModify(auto& self) {
            (void)self.setHookPriorityBeforePre("EditorUI::scrollWheel", TINKER_EDIT_ID);
        }

        bool init(LevelEditorLayer* editorLayer) {
            if (!EditorUI::init(editorLayer)) {
                return false;
            }

            // evil hack to get around tinkers scrolling reimpl (its either this or i stop propgating the event entirely ok :sob:)
            this->addEventListener(ScrollWheelEvent(), [this] (double, double) {
                if (shouldBlockScrolling()) {
                    m_fields->playbackModeRet = m_editorLayer->m_playbackMode;
                    m_editorLayer->m_playbackMode = PlaybackMode::Playing;
                }
            }, Priority::Normal - 1);
            this->addEventListener(ScrollWheelEvent(), [this] (double, double) {
                if (shouldBlockScrolling()) {
                    m_editorLayer->m_playbackMode = m_fields->playbackModeRet;
                }
            }, Priority::Normal + 1);

            return true;
        }

        bool onCreate() {
            // to not break custom objects
            shouldApplyCustomPlacedObjectOptions() = m_selectedObjectIndex >= 1;

            auto ret = EditorUI::onCreate();

            shouldApplyCustomPlacedObjectOptions() = false;

            return ret;
        }

        bool scrollWheel(float y, float x) {
            if (shouldBlockScrolling()) {
                return false;
            }

            return EditorUI::scrollWheel(y, x);
        }
    };

    class $modify(SharedLevelEditorLayer, LevelEditorLayer) {
        struct Fields {
            std::unordered_map<DrawNode, SillyDrawNode*> gridDraw;
            CCLayer* gridLayer = nullptr;
            TextDrawLayer* gridTextLayer = nullptr;
            std::unordered_map<DrawNode, SillyDrawNode*> overlayDraw;
            CCLayer* overlayLayer = nullptr;
            TextDrawLayer* overlayTextLayer = nullptr;

            CCLayer* hiddenLayer = nullptr;
        };

        CCLayer* createLayer(std::string_view id, int z) {
            return Setup(CCLayer::create())
                .id(id)
                .pos(CCPoint{})
                .order(z)
                .parent(m_objectLayer);
        }
        SillyDrawNode* createDrawNode(std::string_view id, CCNode* parent) {
            return Setup(SillyDrawNode::create())
                .id(id)
                .pos(CCPoint{})
                .parent(parent);
        }
        TextDrawLayer* createTextLayer(std::string_view id, CCNode* parent) {
            return Setup(TextDrawLayer::create())
                .id(id)
                .pos(CCPoint{})
                .parent(parent);
        }

        bool init(GJGameLevel* level, bool noUI) {
            if (!LevelEditorLayer::init(level, noUI)) {
                return false;
            }

            auto fields = m_fields.self();

            fields->gridLayer = this->createLayer("grid-layer"_spr, m_drawGridLayer->getZOrder() + 1);
            fields->gridTextLayer = this->createTextLayer("grid-text-layer"_spr, fields->gridLayer);
            fields->overlayLayer = this->createLayer("overlay-layer"_spr, m_editorUI->m_scaleControl->getZOrder() - 1);
            fields->overlayTextLayer = this->createTextLayer("overlay-text-layer"_spr, fields->overlayLayer);

            (fields->hiddenLayer = this->createLayer("hidden-layer"_spr, 0))->setVisible(false);

            fields->gridDraw[DrawNode::Default] = this->createDrawNode("grid-draw"_spr, fields->gridLayer);
            fields->gridDraw[DrawNode::Scribble] = this->createDrawNode("scribble-draw"_spr, fields->gridLayer);
            fields->overlayDraw[DrawNode::Default] = this->createDrawNode("overlay-draw"_spr, fields->overlayLayer);
            fields->overlayDraw[DrawNode::Scribble] = this->createDrawNode("scribble-draw"_spr, fields->overlayLayer);
        
            return true;
        }

        void updateEditor(float dt) {
            auto fields = m_fields.self();

            if (fields->gridLayer && fields->overlayLayer) {
                fields->gridTextLayer->clear();

                for (auto [_, draw] : fields->gridDraw) {
                    draw->clear();
                }

                fields->overlayTextLayer->clear();

                for (auto [_, draw] : fields->overlayDraw) {
                    draw->clear();
                }
            }

            shouldBlockScrolling() = false;

            LevelEditorLayer::updateEditor(dt);
        }
    };

    SillyDrawNode* getGridDraw(DrawNode node) {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->gridDraw[node];
        }

        return nullptr;
    }
    CCLayer* getGridLayer() {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->gridLayer;
        }
        
        return nullptr;
    }
    TextDrawLayer* getGridTextLayer() {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->gridTextLayer;
        }
        
        return nullptr;
    }
    SillyDrawNode* getOverlayDraw(DrawNode node) {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->overlayDraw[node];
        }

        return nullptr;
    }
    CCLayer* getOverlayLayer() {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->overlayLayer;
        }
        
        return nullptr;
    }
    TextDrawLayer* getOverlayTextLayer() {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->overlayTextLayer;
        }
        
        return nullptr;
    }
    CCLayer* getHiddenLayer() {
        if (auto layer = editor::layer<SharedLevelEditorLayer>()) {
            return layer->m_fields->hiddenLayer;
        }

        return nullptr;
    }
}