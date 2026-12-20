#include "include.hpp"

using namespace geode::prelude;

namespace Scribble {
    void ScribbleManager::reset() {
        m_strokes.clear();
        m_rects.clear();

        m_color = ElementColor{Col::Pink};
        m_thickness = 5.0f;
    }
    
    ScribbleManager* ScribbleManager::get() {
        static ScribbleManager inst;
        return &inst;
    }

    void ScribbleManager::setColor(ccColor3B col) {
        m_color.color = color_cast<ccColor4F>(col);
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

    void ScribbleManager::startStroke(CCPoint start) {
        m_strokes.emplace_back(std::vector{start}, m_thickness, m_color).updateBoundingBox();
    }
    void ScribbleManager::commitStroke(CCPoint point) {
        if (m_strokes.empty()) {
            return;
        }

        m_strokes.back().points.push_back(point);
        m_strokes.back().updateBoundingBox();
    }
    
    void ScribbleManager::startRect(CCPoint start) {
        m_rects.emplace_back(start, m_thickness, m_color).updateBoundingBox();
    }
    void ScribbleManager::commitRect(CCPoint end) {
        if (m_rects.empty()) {
            return;
        }

        m_rects.back().end = end;
        m_rects.back().updateBoundingBox();
    }
    
    void ScribbleManager::commitErase(CCPoint point) {
        std::erase_if(m_strokes, [this, point] (const auto& stroke) {
            auto bb = stroke.boundingBox;
            bb.inflateRect(m_thickness);

            if (!bb.containsPoint(point)) {
                return false;
            }

            return std::ranges::any_of(stroke.points, [point, thickness = stroke.thickness + m_thickness] (const auto pos) { return pos.fuzzyEquals(point, thickness); });
        });
        std::erase_if(m_rects, [this, point] (const auto& stroke) {
            auto bb = stroke.boundingBox;
            bb.inflateRect(m_thickness);

            if (!bb.containsPoint(point)) {
                return false;
            }

            return std::min({
                std::abs(point.x - stroke.boundingBox.getMinX()),
                std::abs(point.x - stroke.boundingBox.getMaxX()),
                std::abs(point.y - stroke.boundingBox.getMinY()),
                std::abs(point.y - stroke.boundingBox.getMaxY())
            }) <= m_thickness;
        });
    }
    void ScribbleManager::commitPixelErase(CCPoint point) {
        for (auto& stroke : m_strokes) {
            if (stroke.boundingBox.containsPoint(point)) {
                if (std::erase_if(stroke.points, [point, thickness = stroke.thickness + m_thickness] (const auto pos) { return pos.fuzzyEquals(point, thickness); })) {
                    stroke.updateBoundingBox();
                }
            }
        }
        
        std::erase_if(m_strokes, [] (const auto& stroke) { return stroke.points.empty(); });
    }

    void ScribbleManager::draw() {
        auto draw = sillyedit::utils::getOverlayDraw(sillyedit::utils::DrawNode::Scribble);
        
        const auto size = ccMax(editor::size(false) * 1.5f) > 1000.0f ? editor::size(false) * 1.5f : CCSize{1000.0f, 1000.0f};
        const CCRect viewport{editor::center(false) - size / 2, size};

        for (const auto& stroke : m_strokes) {
            if (!stroke.boundingBox.intersectsRect(viewport)) {
                return;
            }

            if (stroke.points.size() == 1) {
                if (stroke.color.shadow) {
                    draw->drawCircle(
                        stroke.points.front() + CCPoint{1.0f, -1.0f}, stroke.thickness,
                        misc::darken(stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color, 0.5f), 32
                    );
                }

                draw->drawCircle(stroke.points.front(), stroke.thickness, stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color, 32);
            }
            else {
                if (stroke.color.shadow) {
                    draw->drawSegments(
                        stroke.points 
                            | std::views::transform([] (const auto pos) { return pos + CCPoint{ 1.0f, -1.0f}; })
                            | std::ranges::to<std::vector>(),
                        stroke.thickness, misc::darken(stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color, 0.5f)
                    );
                }

                draw->drawSegments(stroke.points, stroke.thickness, stroke.color.chroma ? sillyedit::utils::getChroma() : stroke.color.color);
            }
        }

        for (const auto& rect : m_rects) {
            if (!rect.boundingBox.intersectsRect(viewport)) {
                return;
            }
            
            if (rect.color.shadow) {
                draw->drawRect(
                    rect.start + CCPoint{1.0f, -1.0f}, rect.end + CCPoint{1.0f, -1.0f}, Col::Clear, rect.thickness,
                    misc::darken(rect.color.chroma ? sillyedit::utils::getChroma() : rect.color.color, 0.5f)
                );
            }

            draw->drawRect(rect.start, rect.end, Col::Clear, rect.thickness, rect.color.chroma ? sillyedit::utils::getChroma() : rect.color.color);
        }
    }
}