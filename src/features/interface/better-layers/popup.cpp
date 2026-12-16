#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace BetterLayers {
    bool EditLayerPopup::init(LayerSettings* settings) {
        if (!Popup::init(WIDTH, HEIGHT)) {
            return false;
        }

        this->setTitle(fmt::format("Edit Layer {}", editor::currentLayer()));

        m_settings = settings;

        m_layer = editor::currentLayer();

        m_opacityInput = ui::input(INPUT_SIZE, "1", [this] (const std::string& str) {
            if (str.empty()) {
                m_settings->unsetLayerOpacity(m_layer);
            }
            else {
                const auto num = std::clamp(utils::numFromString<float>(str).unwrapOrDefault(), 0.0f, 1.0f);

                m_settings->setLayerOpacity(m_layer, static_cast<unsigned char>(std::round(num * 255)));

                if (num == 1.0f) {
                    m_opacityInput->setString("1");
                }
            }
        })
            .id("opacity-input"_spr)
            .filter(CommonFilter::UFloat)
            .maxCharCount(5);

        if (m_settings->getLayerOpacity(m_layer).has_value()) {
            m_opacityInput->setString(misc::formatFloat(static_cast<float>(m_settings->getLayerOpacity(m_layer).value()) / 255, 2));
        }

        Setup(ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(GAP)
            .autoScale(false)
            .crossAlignment(AxisAlignment::Center)
            .crossOverflow()
        ))
            .id("opacity-menu"_spr)
            .width(205.0f)
            .layoutAnchor(Anchor::Center)
            .children(
                ui::label("Opacity:", Font::Default)
                    .id("opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_opacityInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_opacityInput->setString("", true);
                })
                    .id("clear-opacity-button"_spr)
                    .scaleToFit(DELETE_BUTTON_SIZE)
                    .layoutSameLine()
                    .layoutBreakLine(),
                ui::label("Hidden:", Font::Default)
                    .id("opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                ui::togglerBase([this] (auto, bool toggled) {
                    m_settings->setLayerHidden(m_layer, toggled);
                })
                    .id("hide-layer-toggle"_spr)
                    .scaleToFit(BUTTON_SIZE)
                    .pos(WIDTH - PADDING - BUTTON_SIZE / 2, HEIGHT / 2)
                    .toggle(m_settings->isLayerHidden(m_layer))
                    .layoutBreakLine(),
                ui::label("Focused:", Font::Default)
                    .id("opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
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
            )
            .parent(m_mainLayer);

        m_closeBtn->setVisible(false);
        
        ui::button(
            ui::buttonBG("OK")
                .padding(Padding::symmetric(8.0f, 4.0f)),
            [this] (auto) {
                m_closeBtn->activate();

                if (auto ptr = sillyedit::shared::getLayerSettingsPtr()) {
                    ptr->exportSettings();
                }
            }
        )
            .layoutAnchor(geode::Anchor::Bottom).layoutAnchorOffsetY(PADDING / 2)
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

        this->setTitle("Edit Level Layers");

        m_settings = settings;

        m_defaultOpacityInput = ui::input(INPUT_SIZE, misc::formatFloat(static_cast<float>(BetterLayers::layerOpacity.getDefault()) / 255, 2), [this] (const std::string& str) {
            if (str.empty()) {
                m_settings->unsetDefaultOpacity();
            }
            else {
                const auto num = std::clamp(utils::numFromString<float>(str).unwrapOrDefault(), 0.0f, 1.0f);

                m_settings->setDefaultOpacity(static_cast<unsigned char>(std::round(num * 255)));

                if (num == 1.0f) {
                    m_defaultOpacityInput->setString("1");
                }
            }
        })
            .id("default-opacity-input"_spr)
            .filter(CommonFilter::UFloat)
            .maxCharCount(5);

        if (m_settings->getDefaultOpacity().has_value()) {
            m_defaultOpacityInput->setString(misc::formatFloat(static_cast<float>(m_settings->getDefaultOpacity().value()) / 255), 2);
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
            .layoutAnchor( Anchor::Center)
            .width(WIDTH)
            .children(
                ui::label("Default Opacity:", Font::Default)
                    .id("defualt-opacity-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_defaultOpacityInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_defaultOpacityInput->setString("", true);
                })
                    .id("clear-default-opacity-button"_spr)
                    .scaleToFit(DELETE_BUTTON_SIZE),
                ui::label("Focused Layer:", Font::Default)
                    .id("focused-layer-label"_spr)
                    .scaleHeightToFit(LABEL_HEIGHT),
                m_focusedLayerInput,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [this] (auto) {
                    m_focusedLayerInput->setString("", true);
                })
                    .id("unfocus-layer-button"_spr)
                    .scaleToFit(DELETE_BUTTON_SIZE)
            )
            .parent(m_mainLayer);

        m_closeBtn->setVisible(false);

        ui::button(
            ui::buttonBG("OK")
                .padding(Padding::symmetric(8.0f, 4.0f)),
            [this] (auto) {
                m_closeBtn->activate();
                
                if (auto ptr = sillyedit::shared::getLayerSettingsPtr()) {
                    ptr->exportSettings();
                }
            }
        )
            .layoutAnchor(geode::Anchor::Bottom).layoutAnchorOffsetY(PADDING / 2)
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