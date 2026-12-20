#pragma once

#include <alphalaneous.alphas-ui-pack/API.hpp>
#include "Geode/ui/Toggler.hpp"
#include <utils/include.hpp>

namespace Scribble {
    enum class ScribbleTool {
        Erase,
        PixelErase,
        Stroke,
        Rect
    };

    class ScribbleMenu : public cocos2d::CCNode {
    protected:
        ScribbleTool tool;

        bool init();

    public:
        void position();

        static ScribbleMenu* create();
    };

    struct ElementColor {
        cocos2d::ccColor4F color;
        bool chroma = false;
        bool shadow = false;
    };

    class ScribbleManager final {
    protected:
        struct Element {
            float thickness;
            ElementColor color;
            cocos2d::CCRect boundingBox;
        };

        struct StrokeElement : Element {
            std::vector<cocos2d::CCPoint> points;

            StrokeElement() = default;
            StrokeElement(std::vector<cocos2d::CCPoint> points, float thickness, ElementColor color)
                : Element(thickness, color), points(std::move(points))
            {
                updateBoundingBox();
            }

            void updateBoundingBox() {
                if (points.empty()) {
                    boundingBox = cocos2d::CCRect{};

                    return;
                }

                cocos2d::CCPoint min = {std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};
                cocos2d::CCPoint max = {std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest()};

                for (const auto pos : points) {
                    min.x = std::min(min.x, pos.x);
                    min.y = std::min(min.y, pos.y);
                    max.x = std::max(max.x, pos.x);
                    max.y = std::max(max.y, pos.y);
                }

                boundingBox = cocos2d::CCRect{nwo5::utils::ccSub(min, thickness), nwo5::utils::ccAdd(max - min, thickness)};
            }
        };

        struct RectElement : Element {
            cocos2d::CCPoint start;
            cocos2d::CCPoint end;

            RectElement() = default;
            RectElement(cocos2d::CCPoint start, float thickness, ElementColor color)
                : Element(thickness, color), start(start), end(start) {}

            void updateBoundingBox() {                
                const cocos2d::CCPoint min{std::min(start.x, end.x), std::min(start.y, end.y)};
                const cocos2d::CCPoint max{std::max(start.x, end.x), std::max(start.y, end.y)};
                
                boundingBox = cocos2d::CCRect{nwo5::utils::ccSub(min, thickness), nwo5::utils::ccAdd(max - min, thickness)};
            }
        };

        std::vector<StrokeElement> m_strokes;
        std::vector<RectElement> m_rects;

        ElementColor m_color;
        float m_thickness;

        void reset();

    public:
        static ScribbleManager* get();
        void importSettings();
        void exportSettings();

        void setColor(cocos2d::ccColor3B col);
        void setChroma(bool on);
        void setShadow(bool on);
        ElementColor getColor() const;

        void setThickness(float radius);
        float getThickness() const;

        void startStroke(cocos2d::CCPoint start);
        void commitStroke(cocos2d::CCPoint point);
        
        void startRect(cocos2d::CCPoint start);
        void commitRect(cocos2d::CCPoint end);
        
        void commitErase(cocos2d::CCPoint point);
        void commitPixelErase(cocos2d::CCPoint point);

        void draw(nwo5::nodes::SillyDrawNode* draw);
    };
}