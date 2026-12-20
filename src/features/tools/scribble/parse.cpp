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

        if (auto res = json.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
            m_thickness = res.unwrap().asFloat().unwrap();
        }
        if (auto res = json.get("color"); res.isOk() && res.unwrap().isObject()) {
            m_color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
        }

        if (auto res = json.get("strokes"); res.isOk() && res.unwrap().isArray()) {
            for (const auto& stroke : res.unwrap()) {
                StrokeElement element;
                
                if (auto res = json.get("points"); res.isOk() && res.unwrap().isArray()) {
                    element.points = matjson::Serialize<std::vector<CCPoint>>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = json.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
                    element.thickness = res.unwrap().asFloat().unwrap();
                }
                if (auto res = json.get("color"); res.isOk() && res.unwrap().isObject()) {
                    element.color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = json.get("bounding-box"); res.isOk() && res.unwrap().isArray()) {
                    element.boundingBox = matjson::Serialize<CCRect>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                
                m_strokes.push_back(element);
            }
        }

        if (auto res = json.get("rects"); res.isOk() && res.unwrap().isArray()) {
            for (const auto& stroke : res.unwrap()) {
                RectElement element;
                
                if (auto res = json.get("start"); res.isOk() && res.unwrap().isArray()) {
                    element.start = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = json.get("end"); res.isOk() && res.unwrap().isArray()) {
                    element.end = matjson::Serialize<CCPoint>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = json.get("thickness"); res.isOk() && res.unwrap().isNumber()) {
                    element.thickness = res.unwrap().asFloat().unwrap();
                }
                if (auto res = json.get("color"); res.isOk() && res.unwrap().isObject()) {
                    element.color = matjson::Serialize<Scribble::ElementColor>::fromJson(res.unwrap()).unwrapOrDefault();
                }
                if (auto res = json.get("bounding-box"); res.isOk() && res.unwrap().isArray()) {
                    element.boundingBox = matjson::Serialize<CCRect>::fromJson(res.unwrap()).unwrapOrDefault();
                }

                m_rects.push_back(element);
            }
        }
    }

    void ScribbleManager::exportSettings() {
        matjson::Value json;

        json["thickness"] = m_thickness;
        json["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(m_color);
        json["strokes"] = m_strokes
            | std::views::transform([] (auto& stroke) {
                matjson::Value out;

                out["points"] = matjson::Serialize<std::vector<CCPoint>>::toJson(stroke.points);
                out["thickness"] = stroke.thickness;
                out["color"] = matjson::Serialize<Scribble::ElementColor>::toJson(stroke.color);
                out["bounding-box"] = matjson::Serialize<CCRect>::toJson(stroke.boundingBox);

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

                return out;
            }) 
            | std::ranges::to<std::vector>();

        alpha::level_storage::setSavedValue(editor::layer(), "scribble", json);
    }
}