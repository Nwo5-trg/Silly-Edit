#pragma once

#include <nwo5.silly-api/include.hpp>
#include "text-draw-layer.hpp"

using namespace nwo5::editor::prelude;

namespace sillyedit::utils {
    enum class DrawNode {
        Default,
        Scribble
    };
    enum class ChromaNode {
        Default = 0,
        SelectionUtilsDefault = 60,
        SelectionUtilsInvert = 240,
    };

    nwo5::nodes::SillyDrawNode* getGridDraw(DrawNode drawNode = DrawNode::Default);
    cocos2d::CCLayer* getGridLayer();
    TextDrawLayer* getGridTextLayer();
    nwo5::nodes::SillyDrawNode* getOverlayDraw(DrawNode drawNode = DrawNode::Default);
    cocos2d::CCLayer* getOverlayLayer();
    TextDrawLayer* getOverlayTextLayer();
    cocos2d::CCLayer* getHiddenLayer();
    
    inline auto& shouldApplyCustomPlacedObjectOptions() {
        static bool val = false;
        return val;
    }
    inline auto& shouldBlockScrolling() {
        static bool val = false;
        return val;
    }
}