#pragma once

#include <alphalaneous.alphas-ui-pack/API.hpp>
#include "Geode/ui/Toggler.hpp"
#include <utils/include.hpp>

namespace Scribble {
    enum class ScribbleTool {
        Erase,
        PixelErase,
        Stroke,
        Rect,
        Text
    };

    class ScribbleMenu : public cocos2d::CCNode {
    protected:
        ScribbleTool m_tool = ScribbleTool::Stroke;

        cocos2d::CCMenu* m_toolsMenu = nullptr;
        std::vector<geode::Toggler*> m_toolTogglers;

        cocos2d::CCMenu* m_undoMenu = nullptr;
        geode::Button* m_undoButton = nullptr;

        cocos2d::CCMenu* m_toolOptionsMenu = nullptr;
        geode::Label* m_thicknessLabel = nullptr;
        geode::TextInput* m_thicknessInput = nullptr;
        geode::SliderNode* m_thicknessSlider = nullptr;
        cocos2d::CCMenu* m_colorMenu = nullptr;
        geode::Toggler* m_colorPaletteModeTogle = nullptr;
        std::vector<geode::Button*> m_colorShortcutButtons;
        std::vector<geode::Button*> m_recentColorButtons;

        cocos2d::CCSprite* m_colorFill = nullptr;
        cocos2d::CCSprite* m_chromaColorFill = nullptr;
        geode::Toggler* m_chromaToggle = nullptr;
        geode::Toggler* m_shadowToggle = nullptr;

        static constexpr float PADDING = 5.0f;
        static constexpr float EDGE_PADDING = 10.0f;

        static constexpr float TOOL_BUTTON_SIZE = 25.0f;
        static constexpr float TOOL_BUTTON_GAP = 2.5f;

        static constexpr float UNDO_MENU_BUTTON_SIZE = 20.0f;
        static constexpr float UNDO_MENU_GAP = 2.5f;
        
        static constexpr float TOOL_OPTIONS_GAP = 20.0f;

        static constexpr float TOOL_OPTIONS_TOGGLE_SIZE = 20.0f;
        static constexpr float TOOL_OPTIONS_TOGGLE_GAP = 5.0f;
        static constexpr cocos2d::CCSize TOOL_OPTIONS_TOGGLE_LABEL_BOX{50.0f, 22.5f};

        static constexpr float THICKNESS_LABEL_HEIGHT = 15.0f;
        static constexpr cocos2d::CCSize THICKNESS_INPUT_SIZE{45.0f, 20.0f};
        static constexpr float THICKNESS_MENU_GAP = 7.5f;
        static constexpr float THICKNESS_SLIDER_WIDTH = 90.0f;
        static constexpr float COLOR_SHORTCUT_SIZE = 15.0f;
        static constexpr float COLOR_SHORTCUT_GAP = 2.5f;
        
        bool init();

        void setTool(ScribbleTool tool, geode::Toggler* toggler);
        
        void updateRecentColorButtons();

    public:
        ScribbleTool getCurrentTool() const;

        void updateUndoButton();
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
            size_t id = 0;
            cocos2d::CCRect boundingBox;
        };

        struct StrokeElement : Element {
            std::vector<cocos2d::CCPoint> points;

            StrokeElement() = default;
            StrokeElement(std::vector<cocos2d::CCPoint> points, float thickness, ElementColor color, size_t id)
                : Element(thickness, color, id), points(std::move(points))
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
            RectElement(cocos2d::CCPoint start, float thickness, ElementColor color, size_t id)
                : Element(thickness, color, id), start(start), end(start) {}

            void updateBoundingBox() {
                const cocos2d::CCPoint min{std::min(start.x, end.x), std::min(start.y, end.y)};
                const cocos2d::CCPoint max{std::max(start.x, end.x), std::max(start.y, end.y)};
                
                boundingBox = cocos2d::CCRect{nwo5::utils::ccSub(min, thickness), nwo5::utils::ccAdd(max - min, thickness)};
            }
        };

        struct TextElement : Element {
            cocos2d::CCPoint position;
            cocos2d::CCPoint anchor;
            std::string text;

            TextElement() = default;
            TextElement(cocos2d::CCPoint position, cocos2d::CCPoint anchor, std::string text, float scale, ElementColor color, size_t id)
                : Element(scale, color, id), position(position), anchor(anchor), text(std::move(text)) {}

            void updateBoundingBox() {
                const auto size = geode::cocos::getLabelSize(text, nwo5::ui::Font::Chat) * thickness;

                boundingBox = cocos2d::CCRect{position - cocos2d::CCSize{size.width * anchor.x, size.height / 2}, size};
            }
        };

        std::vector<geode::Function<void()>> m_undoQueue;
        size_t m_id = 0;

        struct {
            std::vector<StrokeElement> strokes;
            std::vector<RectElement> rects;
            std::vector<TextElement> texts;
            std::vector<size_t> createdStrokes;

            void clear() {
                strokes.clear();
                rects.clear();
                texts.clear();
                createdStrokes.clear();
            }
            
            bool empty() const {
                return strokes.empty() && rects.empty() && texts.empty() && createdStrokes.empty();
            }
        } m_erasedElements;

        std::vector<StrokeElement> m_strokes;
        std::vector<RectElement> m_rects;
        std::vector<TextElement> m_texts;

        std::deque<cocos2d::ccColor3B> m_recentColors;

        ElementColor m_color{Col::Pink};
        float m_thickness = 5.0f;
        float m_eraserThickness = 15.0f;
        float m_textScale = 10.0f;
        cocos2d::CCPoint m_textAnchor = nwo5::ui::CENTER_ANCHOR;

        static constexpr float TEXT_SCALE_FACTOR = 0.1f;

        void reset();

    public:
        static ScribbleManager* get();
        void importSettings();
        void exportSettings();

        float getThicknessForTool(ScribbleTool tool) const;

        void setColor(cocos2d::ccColor3B col);
        void setChroma(bool on);
        void setShadow(bool on);
        ElementColor getColor() const;

        void setThickness(float radius);
        float getThickness() const;
        void setEraserThickness(float radius);
        float getEraserThickness() const;
        void setTextScale(float scale);
        float getTextScale() const;
        float getDisplayTextScale() const;
        void setTextAnchor(cocos2d::CCPoint anchor);
        cocos2d::CCPoint getTextAnchor() const;

        bool overText(cocos2d::CCPoint position) const;

        const std::deque<cocos2d::ccColor3B>& getRecentColors() const;

        void undoLastAction();
        bool undoAvailable() const;
        void clearAll();

        void startStroke(cocos2d::CCPoint start);
        void updateStroke(cocos2d::CCPoint point);
        void commitStroke();
        
        void startRect(cocos2d::CCPoint start);
        void updateRect(cocos2d::CCPoint end);
        void commitRect();
        
        void startErase(cocos2d::CCPoint point);
        void updateErase(cocos2d::CCPoint point);
        void commitErase();

        void startPixelErase(cocos2d::CCPoint point);
        void updatePixelErase(cocos2d::CCPoint point);
        void commitPixelErase();

        void startText(cocos2d::CCPoint position);
        void commitText(cocos2d::CCPoint position, cocos2d::CCPoint anchor, std::string text);
        void commitEditText(size_t id, cocos2d::CCPoint anchor, std::string text);

        void draw();
        void drawStroke(nwo5::nodes::SillyDrawNode* draw, std::span<const cocos2d::CCPoint> points, float thickness, cocos2d::ccColor4F color);
    };

    class EditTextElementPopup : public geode::Popup {
    protected:
        std::optional<size_t> m_id;
        cocos2d::CCPoint m_position;
        cocos2d::CCPoint m_anchor;

        geode::TextInput* m_input;
        std::vector<geode::Toggler*> m_alignmentTogglers;

        static constexpr float WIDTH = 250.0f;
        static constexpr float HEIGHT = 150.0f;
        static constexpr float PADDING = 20.0f;

        static constexpr cocos2d::CCSize INPUT_SIZE{WIDTH - 40.0f, 40.0f};

        static constexpr float ALIGNMENT_TOGGLE_SIZE = 25.0f;
        static constexpr float ALIGNMENT_TOGGLE_GAP = 2.5f;

        void setAlignment(cocos2d::CCPoint anchor, geode::Toggler* toggler);

        bool init(std::optional<size_t> id, cocos2d::CCPoint position, cocos2d::CCPoint anchor, std::string text);

    public:
        static EditTextElementPopup* create(size_t id, cocos2d::CCPoint anchor, std::string text);
        static EditTextElementPopup* create(cocos2d::CCPoint position);

        void onClose(cocos2d::CCObject* sender) override;
    };
}