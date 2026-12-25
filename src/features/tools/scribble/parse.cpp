#include <alphalaneous.level-storage-api/LevelStorageAPI.hpp>
#include "include.hpp"

using namespace geode::prelude;

template <>
struct matjson::Serialize<CCPoint> {
    static geode::Result<CCPoint> fromJson(Value const& value) {
        return Ok(CCPoint{
            value[0].asFloat().unwrapOrDefault(),
            value[1].asFloat().unwrapOrDefault()
        });
    }

    static matjson::Value toJson(const CCPoint& value) {
        return std::vector<matjson::Value>{value.x, value.y};
    }
};

template <>
struct matjson::Serialize<CCRect> {
    static geode::Result<CCRect> fromJson(Value const& value) {
        return Ok(CCRect{
            value[0].asFloat().unwrapOrDefault(),
            value[1].asFloat().unwrapOrDefault(),
            value[2].asFloat().unwrapOrDefault(),
            value[3].asFloat().unwrapOrDefault()
        });
    }

    static matjson::Value toJson(const CCRect& value) {
        return std::vector<matjson::Value>{value.origin.x, value.origin.y, value.size.width, value.size.height};
    }
};

template <>
struct matjson::Serialize<Scribble::ElementColor> {
    static geode::Result<Scribble::ElementColor> fromJson(Value const& value) {
        return Ok(Scribble::ElementColor{
            color_cast<ccColor4F>(matjson::Serialize<ccColor3B>::fromJson(value["color"]).unwrapOrDefault()),
            value["chroma"].asBool().unwrapOrDefault(),
            value["shadow"].asBool().unwrapOrDefault()
        });
    }

    static matjson::Value toJson(const Scribble::ElementColor& value) {
        matjson::Value out;

        out["color"] = matjson::Serialize<ccColor3B>::toJson(color_cast<ccColor3B>(value.color));
        out["chroma"] = value.chroma;
        out["shadow"] = value.shadow;

        return out;
    }
};

namespace Scribble {
    void ScribbleManager::importSettings() {
        this->reset();

        const auto json = alpha::level_storage::getSavedValue<matjson::Value>(editor::layer(), "scribble");

        if (auto res = json.get("id"); res.isOk() && res.unwrap().isExactlyUInt()) {
            m_id = res.unwrap().asUInt().unwrap();
        }
        if (auto res = json.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
            m_thickness = res.unwrap().asFloat().unwrap();
        }
        if (auto res = json.get("eraser-thickness"); res.isOk() && res.unwrap().isNumber()) {
            m_eraserThickness = res.unwrap().asFloat().unwrap();
        }
        if (auto res = json.get("text-scale"); res.isOk() && res.unwrap().isNumber()) {
            m_textScale = res.unwrap().asFloat().unwrap();
        }
        if (auto res = json.get("text-anchor"); res.isOk() && res.unwrap().isArray()) {
            m_textAnchor = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
        }
        if (auto res = json.get("recent-colors"); res.isOk() && res.unwrap().isArray()) {
            m_recentColors = std::ranges::to<std::deque>(
                matjson::Serialize<std::vector<ccColor3B>>::fromJson(res.unwrap()).unwrapOrDefault()
            );
        }
        if (auto res = json.get("color"); res.isOk() && res.unwrap().isObject()) {
            m_color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
        }

        if (auto res = json.get("strokes"); res.isOk() && res.unwrap().isArray()) {
            for (const auto& stroke : res.unwrap()) {
                StrokeElement element;
                
                if (auto res = stroke.get("points"); res.isOk() && res.unwrap().isArray()) {
                    element.points = matjson::Serialize<std::vector<CCPoint>>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = stroke.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
                    element.thickness = res.unwrap().asFloat().unwrap();
                }
                if (auto res = stroke.get("color"); res.isOk() && res.unwrap().isObject()) {
                    element.color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = stroke.get("bounding-box"); res.isOk() && res.unwrap().isArray()) {
                    element.boundingBox = matjson::Serialize<CCRect>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = stroke.get("id"); res.isOk() && res.unwrap().isExactlyUInt()) {
                    element.id = res.unwrap().asUInt().unwrap();
                }
                
                m_strokes.push_back(element);
            }
        }

        if (auto res = json.get("rects"); res.isOk() && res.unwrap().isArray()) {
            for (const auto& rect : res.unwrap()) {
                RectElement element;
                
                if (auto res = rect.get("start"); res.isOk() && res.unwrap().isArray()) {
                    element.start = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = rect.get("end"); res.isOk() && res.unwrap().isArray()) {
                    element.end = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = rect.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
                    element.thickness = res.unwrap().asFloat().unwrap();
                }
                if (auto res = rect.get("color"); res.isOk() && res.unwrap().isObject()) {
                    element.color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = rect.get("bounding-box"); res.isOk() && res.unwrap().isArray()) {
                    element.boundingBox = matjson::Serialize<CCRect>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = rect.get("id"); res.isOk() && res.unwrap().isExactlyUInt()) {
                    element.id = res.unwrap().asUInt().unwrap();
                }

                m_rects.push_back(element);
            }
        }

        if (auto res = json.get("texts"); res.isOk() && res.unwrap().isArray()) {
            for (const auto& text : res.unwrap()) {
                TextElement element;
                
                if (auto res = text.get("position"); res.isOk() && res.unwrap().isArray()) {
                    element.position = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = text.get("anchor"); res.isOk() && res.unwrap().isArray()) {
                    element.anchor = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = text.get("text"); res.isOk() && res.unwrap().isString()) {
                    element.text = res.unwrap().asString().unwrap();
                }
                if (auto res = text.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
                    element.thickness = res.unwrap().asFloat().unwrap();
                }
                if (auto res = text.get("color"); res.isOk() && res.unwrap().isObject()) {
                    element.color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = text.get("bounding-box"); res.isOk() && res.unwrap().isArray()) {
                    element.boundingBox = matjson::Serialize<CCRect>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = text.get("id"); res.isOk() && res.unwrap().isExactlyUInt()) {
                    element.id = res.unwrap().asUInt().unwrap();
                }

                m_texts.push_back(element);
            }
        }
    }

    void ScribbleManager::exportSettings() {
        matjson::Value json;

        json["id"] = m_id;
        json["thickness"] = m_thickness;
        json["eraser-thickness"] = m_eraserThickness;
        json["text-scale"] = m_textScale;
        json["text-anchor"] = matjson::Serialize<CCPoint>::toJson(m_textAnchor);
        json["recent-colors"] = matjson::Serialize<std::vector<ccColor3B>>::toJson(
            std::ranges::to<std::vector>(m_recentColors)
        );
        json["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(m_color);
        json["strokes"] = m_strokes
            | std::views::transform([] (auto& stroke) {
                matjson::Value out;

                out["points"] = matjson::Serialize<std::vector<CCPoint>>::toJson(stroke.points);
                out["thickness"] = stroke.thickness;
                out["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(stroke.color);
                out["bounding-box"] = matjson::Serialize<CCRect>::toJson(stroke.boundingBox);
                out["id"] = stroke.id;

                return out;
            }) 
            | std::ranges::to<std::vector>();
        json["rects"] = m_rects
            | std::views::transform([] (auto& rect) {
                matjson::Value out;

                out["start"] = matjson::Serialize<CCPoint>::toJson(rect.start);
                out["end"] = matjson::Serialize<CCPoint>::toJson(rect.end);
                out["thickness"] = rect.thickness;
                out["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(rect.color);
                out["bounding-box"] = matjson::Serialize<CCRect>::toJson(rect.boundingBox);
                out["id"] = rect.id;

                return out;
            }) 
            | std::ranges::to<std::vector>();
        json["texts"] = m_texts
            | std::views::transform([] (auto& text) {
                matjson::Value out;

                out["position"] = matjson::Serialize<CCPoint>::toJson(text.position);
                out["anchor"] = matjson::Serialize<CCPoint>::toJson(text.anchor);
                out["text"] = text.text;
                out["thickness"] = text.thickness;
                out["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(text.color);
                out["bounding-box"] = matjson::Serialize<CCRect>::toJson(text.boundingBox);
                out["id"] = text.id;

                return out;
            }) 
            | std::ranges::to<std::vector>();

        alpha::level_storage::setSavedValue(editor::layer(), "scribble", json);
    }
}