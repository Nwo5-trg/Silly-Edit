#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace BetterLayers {
    bool EditLayerPopup::init(LayerSettings* settings) {
        if (!Popup::init(WIDTH, HEIGHT)) {
            return false;
        }

        this->setTitle(fmt::format("Edit Layer ({}) Settings", editor::currentLayer()));

        m_settings = settings;

        m_layer = editor::currentLayer();

        m_opacityInput = ui::input(INPUT_SIZE, "255", [this] (const std::string& str) {
            if (str.empty()) {
                m_settings->unsetLayerOpacity(m_layer);
            }
            else {
                const auto num = std::clamp(utils::numFromString<int>(str).unwrapOrDefault(), 0, 255);

                m_settings->setLayerOpacity(m_layer, num);

                if (num == 255) {
                    m_opacityInput->setString("255");
                }
            }
        })
            .id("opacity-input"_spr)
            .filter(CommonFilter::Uint)
            .maxCharCount(3);

        if (m_settings->getLayerOpacity(m_layer).has_value()) {
            m_opacityInput->setString(fmt::to_string(m_settings->getLayerOpacity(m_layer).value()));
        }

        Setup(ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(GAP)
            .autoScale(false)
            .grow()
        ))
            .id("opacity-menu"_spr)
            .pos(WIDTH / 2, HEIGHT / 2)
            .children(
                ui::label("Opacity:", Font::Default)
                    .id("opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_opacityInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_opacityInput->setString("", true);
                })
                    .id("clear-opacity-button"_spr)
            )
            .parent(m_mainLayer);

        ui::togglerFrame("edit_ePHideBtn_001.png", "edit_ePShowBtn_001.png", [this] (auto, bool toggled) {
            m_settings->setLayerHidden(m_layer, toggled);
        })
            .id("hide-layer-toggle"_spr)
            .scaleToFit(BUTTON_SIZE)
            .pos(WIDTH - PADDING - BUTTON_SIZE / 2, HEIGHT / 2)
            .toggle(m_settings->isLayerHidden(m_layer))
            .parent(m_buttonMenu);
        ui::togglerFrame(resources::frame::GRAY_STAR, resources::frame::STAR, [this] (auto, bool toggled) {
            if (m_settings->getFocusedLayer() == m_layer) {
                m_settings->unsetFocusedLayer();
            }
            else {
                m_settings->setFocusedLayer(m_layer);
            }
        })
            .id("focus-layer-toggle"_spr)
            .scaleToFit(BUTTON_SIZE)
            .pos(PADDING + BUTTON_SIZE / 2, HEIGHT / 2)
            .toggle(m_settings->getFocusedLayer().has_value() && m_settings->getFocusedLayer().value() == m_layer)
            .parent(m_buttonMenu);

        ui::label(
            "layer opacity is from 0-255, 0.75 = 191, 0.5 = 127, 0.25 = 63", Font::Chat
        )
            .id("label-for-the-children-because-i-dont-wanna-make-the-inputs-convert-from-float-cuz-im-lazy-this-also-pads-out-space-in-the-popup-tho-uwu"_spr)
            .scaleHeightToFit(10.0f)
            .layoutAnchor(Anchor::Bottom).layoutAnchorOffsetY(GAP)
            .parent(m_mainLayer);

        return true;
    }

    EditLayerPopup* EditLayerPopup::create(LayerSettings* settings) {
        auto ret = new EditLayerPopup;

        if (!ret->init(settings)) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }



    

    bool EditAllLayersPopup::init(LayerSettings* settings) {
        if (!Popup::init(WIDTH, HEIGHT)) {
            return false;
        }

        this->setTitle("Edit Level Layer Settings");

        m_settings = settings;

        m_defaultOpacityInput = ui::input(INPUT_SIZE, fmt::to_string(BetterLayers::layerOpacity.getDefault()), [this] (const std::string& str) {
            if (str.empty()) {
                m_settings->unsetDefaultOpacity();
            }
            else {
                const auto num = std::clamp(utils::numFromString<int>(str).unwrapOrDefault(), 0, 255);

                m_settings->setDefaultOpacity(num);

                if (num == 255) {
                    m_defaultOpacityInput->setString("255");
                }
            }
        })
            .filter(CommonFilter::Uint)
            .maxCharCount(3)
            .id("default-opacity-input"_spr);

        if (m_settings->getDefaultOpacity().has_value()) {
            m_defaultOpacityInput->setString(fmt::to_string(m_settings->getDefaultOpacity().value()));
        }

        m_focusedLayerInput = ui::input(INPUT_SIZE, "None", [this] (const std::string& str) {
            if (str.empty()) {
                m_settings->unsetFocusedLayer();
            }
            else {
                const auto num = std::clamp(utils::numFromString<int>(str).unwrapOrDefault(), 0, editor::constants::MAX_LAYERS);

                m_settings->setFocusedLayer(num);

                if (num == editor::constants::MAX_LAYERS) {
                    m_focusedLayerInput->setString("9999");
                }
            }
        })
            .id("focused-layer-input"_spr)
            .filter(CommonFilter::Uint)
            .maxCharCount(4);

        if (m_settings->getFocusedLayer().has_value()) {
            m_focusedLayerInput->setString(fmt::to_string(m_settings->getFocusedLayer().value()));
        }

        Setup(ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .gap(GAP)
            .crossAlignment(AxisAlignment::End)
            .autoScale(false)
            .grow(false)
        ))
            .id("menu"_spr)
            .pos(WIDTH / 2, HEIGHT / 2)
            .width(WIDTH)
            .children(
                ui::label("Default Opacity:", Font::Default)
                    .id("defualt-opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_defaultOpacityInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_defaultOpacityInput->setString("", true);
                })
                    .id("clear-default-opacity-button"_spr),
                ui::label("Focused Layer:", Font::Default)
                    .id("focused-layer-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_focusedLayerInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_focusedLayerInput->setString("", true);
                })
                    .id("unfocus-layer-button"_spr)
            )
            .parent(m_mainLayer);

        ui::label(
            "layer opacity is from 0-255, 0.75 = 191, 0.5 = 127, 0.25 = 63", Font::Chat
        )
            .id("label-for-the-children-because-i-dont-wanna-make-the-inputs-convert-from-float-cuz-im-lazy-this-also-pads-out-space-in-the-popup-tho-uwu"_spr)
            .scaleHeightToFit(10.0f)
            .layoutAnchor(Anchor::Bottom).layoutAnchorOffsetY(GAP)
            .parent(m_mainLayer);

        return true;
    }

    EditAllLayersPopup* EditAllLayersPopup::create(LayerSettings* settings) {
        auto ret = new EditAllLayersPopup;

        if (!ret->init(settings)) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}