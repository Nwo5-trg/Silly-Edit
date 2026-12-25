#pragma once

namespace sillyedit::utils {
    // so dumb
    class TextDrawLayer : public cocos2d::CCNode {
    protected:
        struct TextInfo {
            cocos2d::CCPoint position;
            cocos2d::ccColor3B color;
            unsigned char opacity;
            std::string text;
            std::string font;
            float scale;
            cocos2d::CCPoint anchor;
            float rotation;
        }; 
        std::vector<TextInfo> m_buffer;
        std::vector<geode::Label*> m_labels;

    protected:
        virtual void draw();

    public:
        void clear();

        void drawText(cocos2d::CCPoint position, std::string text, std::string font, cocos2d::ccColor4F color, float scale, cocos2d::CCPoint anchor = cocos2d::CCPoint{0.5f, 0.5f}, float rotation = 0.0f);

        static TextDrawLayer* create();
    };
}