#include "include.hpp"

using namespace geode::prelude;

namespace Scribble {
    void ScribbleManager::reset() {
        m_undoQueue.clear();
        m_id = 0;

        m_erasedElements.clear();

        m_strokes.clear();
        m_rects.clear();

        m_recentColors.clear();

        m_color = ElementColor{Col::Pink};
        m_thickness = 5.0f;
        m_eraserThickness = 15.0f;
    }
    
    ScribbleManager* ScribbleManager::get() {
        static ScribbleManager inst;
        return &inst;
    }

    float ScribbleManager::getThicknessForTool(ScribbleTool tool) const {
        switch (tool) {
            case ScribbleTool::Erase: [[fallthrough]];
            case ScribbleTool::PixelErase: return m_eraserThickness;
            case ScribbleTool::Stroke: [[fallthrough]];
            case ScribbleTool::Rect: return m_thickness;
            case ScribbleTool::Text: return m_textScale;
        }
    }

    void ScribbleManager::setColor(ccColor3B col) {
        m_color.color = color_cast<ccColor4F>(col);

        if (!m_recentColors.empty() && m_recentColors.front() == col) {
            return;
        }

        std::erase(m_recentColors, col);

        m_recentColors.push_front(col);

        if (m_recentColors.size() > 7) {
            m_recentColors.resize(7);
        }
    }
    void ScribbleManager::setChroma(bool on) {
        m_color.chroma = on;
    }
    void ScribbleManager::setShadow(bool on) {
        m_color.shadow = on;
    }
    ElementColor ScribbleManager::getColor() const {
        return m_color;
    }

    void ScribbleManager::setThickness(float radius) {
        m_thickness = radius;
    }
    float ScribbleManager::getThickness() const {
        return m_thickness;
    }
    void ScribbleManager::setEraserThickness(float radius) {
        m_eraserThickness = radius;
    }
    float ScribbleManager::getEraserThickness() const {
        return m_eraserThickness;
    }
    void ScribbleManager::setTextScale(float scale) {
        m_textScale = scale;
    }
    float ScribbleManager::getTextScale() const {
        return m_textScale;
    }

    const std::deque<cocos2d::ccColor3B>& ScribbleManager::getRecentColors() const {
        return m_recentColors;
    }

    void ScribbleManager::undoLastAction() {
        if (m_undoQueue.empty()) {
            return;
        }

        m_undoQueue.back()();
        m_undoQueue.pop_back();
    }
    void ScribbleManager::clearAll() {
        m_erasedElements.strokes = std::move(m_strokes);
        m_strokes.clear();
        m_erasedElements.rects = std::move(m_rects);
        m_rects.clear();
        
        this->commitErase();
    }

    void ScribbleManager::startStroke(CCPoint start) {
        m_strokes.emplace_back(std::vector{start}, m_thickness, m_color, m_id++).updateBoundingBox();
    }
    void ScribbleManager::updateStroke(CCPoint point) {
        if (m_strokes.empty()) {
            return;
        }

        m_strokes.back().points.push_back(point);
        m_strokes.back().updateBoundingBox();
    }
    void ScribbleManager::commitStroke() {
        if (m_strokes.empty()) {
            return;
        }

        m_undoQueue.emplace_back([this, id = m_strokes.back().id] {
            std::erase_if(m_strokes, [id] (const auto& stroke) {
                return stroke.id == id;
            });
        });
    }
    
    void ScribbleManager::startRect(CCPoint start) {
        m_rects.emplace_back(start, m_thickness, m_color, m_id++).updateBoundingBox();
    }
    void ScribbleManager::updateRect(CCPoint end) {
        if (m_rects.empty()) {
            return;
        }

        m_rects.back().end = end;
        m_rects.back().updateBoundingBox();
    }
    void ScribbleManager::commitRect() {
        if (m_rects.empty()) {
            return;
        }

        m_undoQueue.emplace_back([this, id = m_rects.back().id] {
            std::erase_if(m_rects, [id] (const auto& rect) {
                return rect.id == id;
            });
        });
    }
    
    void ScribbleManager::startErase(CCPoint point) {
        m_erasedElements.clear();

        this->updateErase(point);
    }
    void ScribbleManager::updateErase(CCPoint point) {
        std::erase_if(m_strokes, [this, point] (const auto& stroke) {
            auto bb = stroke.boundingBox;
            bb.inflateRect(m_eraserThickness);

            if (!bb.containsPoint(point)) {
                return false;
            }

            if (std::ranges::any_of(stroke.points, [point, thickness = stroke.thickness + m_eraserThickness] (const auto pos) { return pos.fuzzyEquals(point, thickness); })) {
                m_erasedElements.strokes.push_back(stroke);

                return true;
            }

            return false;
        });
        
        std::erase_if(m_rects, [this, point] (const auto& rect) {
            auto bb = rect.boundingBox;
            bb.inflateRect(m_eraserThickness);

            if (!bb.containsPoint(point)) {
                return false;
            }

            if (
                std::min({
                    std::abs(point.x - rect.boundingBox.getMinX()),
                    std::abs(point.x - rect.boundingBox.getMaxX()),
                    std::abs(point.y - rect.boundingBox.getMinY()),
                    std::abs(point.y - rect.boundingBox.getMaxY())
                }) <= m_eraserThickness
            ) {
                m_erasedElements.rects.push_back(rect);

                return true;
            }

            return false;
        });
    }
    void ScribbleManager::commitErase() {
        m_undoQueue.emplace_back([this, elements = m_erasedElements] {
            for (auto& stroke : elements.strokes) {
                m_strokes.push_back(stroke);
            }

            for (auto& rect : elements.rects) {
                m_rects.push_back(rect);
            }
        });
    }

    void ScribbleManager::startPixelErase(CCPoint point) {
        m_erasedElements.clear();

        this->updatePixelErase(point);
    }
    void ScribbleManager::updatePixelErase(CCPoint point) {
        std::vector<StrokeElement> createdStrokes;
        
        // so fucking dumb lol i js started writing shit and forced it to work
        for (auto& stroke : m_strokes) {
            if (stroke.boundingBox.containsPoint(point)) {
                const auto thickness = stroke.thickness + m_eraserThickness;
                auto start = stroke.points.end();
                auto first = start;

                for (auto it = stroke.points.begin(); it != stroke.points.end(); it++) {
                    if ((*it).fuzzyEquals(point, thickness)) {
                        if (start == stroke.points.end()) {
                            start = it;

                            if (first == stroke.points.end()) {
                                first = start;
                            }
                        }
                    }
                    else if (start != stroke.points.end()) {
                        if (first != start) {
                            auto& points = createdStrokes.back().points;
                            points.erase(points.end() - std::distance(start, stroke.points.end()), points.end());
                        }

                        createdStrokes.emplace_back(std::vector(it, stroke.points.end()), stroke.thickness, stroke.color, m_id++);
                        start = stroke.points.end();
                    }
                }

                if (start != stroke.points.end() && first != start) {
                    auto& points = createdStrokes.back().points;
                    points.erase(points.end() - std::distance(start, stroke.points.end()), points.end());
                }

                if (first != stroke.points.end()) {
                    if (!std::ranges::contains(m_erasedElements.strokes, stroke.id, &StrokeElement::id)) {
                        m_erasedElements.strokes.push_back(stroke);
                    }

                    stroke.points.erase(first, stroke.points.end());
                    stroke.updateBoundingBox();
                }
            }
        }

        std::erase_if(m_strokes, [] (const auto& stroke) {
            return stroke.points.empty();
        });

        for (auto& stroke : createdStrokes) {
            stroke.updateBoundingBox();
        }
        
        // c++23 is so cool
        m_erasedElements.createdStrokes.append_range(createdStrokes | std::views::transform(&StrokeElement::id));
        m_strokes.append_range(std::move(createdStrokes));
    }
    void ScribbleManager::commitPixelErase() {
        m_undoQueue.emplace_back([this, elements = m_erasedElements] {
            for (auto& stroke : elements.strokes) {
                if (auto it = std::ranges::find(m_strokes, stroke.id, &StrokeElement::id); it != m_strokes.end()) {
                    *it = stroke;
                }
                else {
                    m_strokes.push_back(stroke);
                }
            }

            std::erase_if(m_strokes, [&ids = elements.createdStrokes] (const auto& stroke) {
                return std::ranges::contains(ids, stroke.id);
            });
        });
    }

    void ScribbleManager::draw() {
        auto draw = sillyedit::utils::getOverlayDraw(sillyedit::utils::DrawNode::Scribble);
        
        const auto size = ccMax(editor::size(false) * 1.5f) > 1000.0f ? editor::size(false) * 1.5f : CCSize{1000.0f, 1000.0f};
        const CCRect viewport{editor::center(false) - size / 2, size};

        for (const auto& stroke : m_strokes) {
            if (!stroke.boundingBox.intersectsRect(viewport)) {
                return;
            }

            if (stroke.color.shadow) {
                this->drawStroke(
                    draw,
                    stroke.points 
                        | std::views::transform([this] (const auto pos) {
                            return pos == CCPoint{} ? pos :pos + CCPoint{m_thickness * 0.75f, -m_thickness * 0.75f};
                        })
                        | std::ranges::to<std::vector>(),
                    stroke.thickness, misc::darken(stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color, 0.5f)
                );
            }

            this->drawStroke(draw, stroke.points, stroke.thickness, stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color);
        }

        for (const auto& rect : m_rects) {
            if (!rect.boundingBox.intersectsRect(viewport)) {
                return;
            }
            
            if (rect.color.shadow) {
                draw->drawRect(
                    rect.start + CCPoint{m_thickness * 0.75f, -m_thickness * 0.75f},
                    rect.end + CCPoint{m_thickness * 0.75f, -m_thickness * 0.75f}, 
                    Col::Clear, rect.thickness,
                    misc::darken(rect.color.chroma ? sillyedit::utils::getChroma() : rect.color.color, 0.5f)
                );
            }

            draw->drawRect(rect.start, rect.end, Col::Clear, rect.thickness, rect.color.chroma ? sillyedit::utils::getChroma() : rect.color.color);
        }
    }
    void ScribbleManager::drawStroke(SillyDrawNode* draw, std::span<const CCPoint> points, float thickness, ccColor4F color) {
        CCPoint previous;

        for (const auto& point : points) {
            if (point == CCPoint{}) {
                previous = point;

                continue;
            }

            if (previous != CCPoint{}) {
                draw->drawSegment(previous, point, thickness, color);
            }
            else {
                draw->drawCircle(point, thickness, color, 12);
            }

            previous = point;
        }
    }
}