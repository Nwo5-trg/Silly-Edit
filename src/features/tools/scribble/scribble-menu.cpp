#include <settings/popup.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace Scribble {
    bool ScribbleMenu::init() {
        if (!CCNode::init()) {
            return false;
        }

        Setup(this)
            .layout(ui::anchor())
            .anchor(Anchor::Center);

        auto createToolToggle = [this] (ScribbleTool tool, ZStringView id) {
            auto toggle = *ui::toggler(
                ui::buttonBG(ui::sprite(fmt::format("scribble-{}.png"_spr, id)), "GJ_button_04.png"),
                ui::buttonBG(ui::sprite(fmt::format("scribble-{}.png"_spr, id)), "GJ_button_03.png"),
                [this, tool] (auto toggler, bool toggled) {
                    this->setTool(tool, toggler);
                }
            )
                .id("{}-button"_spr, id)
                .scaleToFit(TOOL_BUTTON_SIZE);

            m_toolTogglers.push_back(toggle);

            return toggle;
        };

        m_toolsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .crossAlignment(AxisAlignment::End)
            .autoScale(false)
            .gap(TOOL_BUTTON_GAP)
            .crossOverflow()
        )
            .id("tools-menu"_spr)
            .width(TOOL_BUTTON_SIZE * 5 + TOOL_BUTTON_GAP * 4)
            .layoutAnchor(Anchor::TopLeft).layoutAnchorOffset(EDGE_PADDING / 2, -EDGE_PADDING / 2)
            .children(
                createToolToggle(ScribbleTool::Erase, "erase"),
                createToolToggle(ScribbleTool::PixelErase, "pixel-erase"),
                createToolToggle(ScribbleTool::Stroke, "stroke"),
                createToolToggle(ScribbleTool::Rect, "rect"),
                createToolToggle(ScribbleTool::Text, "text")
            )
            .parent(this);

        m_colorFill = ui::frame("GJ_colorBtn_001.png")
            .color(color_cast<ccColor3B>(ScribbleManager::get()->getColor().color));

        m_chromaColorFill = ui::frame("GJ_colorBtn_001.png")
            .dontDraw(!ScribbleManager::get()->getColor().chroma)
            .parent(m_colorFill).center();

        // i love this silly little thing i might make it a helper function later
        m_chromaColorFill->runAction(CCRepeatForever::create(CCSequence::create(CallFuncExt::create([self = m_chromaColorFill] {
            self->setColor(misc::getChroma<ccColor3B>(sillyedit::settings::sayoDeviceSensitivity, 0.0f, 0.5f));
        }), nullptr)));

        m_thicknessLabel = ui::label("Thickness", Font::Gold)
            .scaleHeightToFit(THICKNESS_LABEL_HEIGHT);

        m_thicknessInput = ui::input(THICKNESS_INPUT_SIZE, "5", [this] (const std::string& str) {
            if (str.empty() || str.ends_with('.')) {
                return;
            }

            m_thicknessSlider->setValue(
                std::clamp(utils::numFromString<float>(str).unwrapOrDefault(), 1.0f, 50.0f)
            );

        })
            .id("thickness-input"_spr)
            .filter(CommonFilter::UFloat)
            .maxCharCount(6)
            .fontScale(0.45f);

        m_thicknessSlider = Setup(SliderNode::create([this] (auto, float value) {
            m_thicknessInput->setString(misc::formatFloat(value, 2));

            switch (m_tool) {
                case ScribbleTool::Erase: [[fallthrough]];
                case ScribbleTool::PixelErase: return ScribbleManager::get()->setEraserThickness(value);
                case ScribbleTool::Stroke: [[fallthrough]];
                case ScribbleTool::Rect: return ScribbleManager::get()->setThickness(value);
                case ScribbleTool::Text: return ScribbleManager::get()->setTextScale(value);
            }
        }))
            .id("thickness-slider"_spr)
            .min(1.0f)
            .max(50.0f)
            .snapStep(1.0f)
            .value(ScribbleManager::get()->getThicknessForTool(m_tool))
            .scaleWidthToFit(THICKNESS_SLIDER_WIDTH);
    
        m_colorPaletteModeTogle =  ui::circleTogglerFrame("GJ_sRecentIcon_001.png", "GJ_paintBtn_001.png", [this] (auto, bool) {
            this->updateRecentColorButtons();
        }, CircleBaseColor::Green, CircleBaseColor::Gray)
            .id("color-palette-mode-button"_spr)
            .scaleToFit(COLOR_SHORTCUT_SIZE)
            .order(1);


        auto createColorShortcut = [this] (ccColor3B col, ZStringView id) {
            auto button =  ui::buttonFrame("GJ_colorBtn_001.png", [this, col] (auto) {
                m_colorFill->setColor(col);
                ScribbleManager::get()->setColor(col);
            })
                .id("{}-color-shortcut"_spr, id)
                .color(col)
                .scaleToFit(COLOR_SHORTCUT_SIZE);

            m_colorShortcutButtons.push_back(button);

            return button;
        };

        m_colorMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .autoScale(false)
            .gap(TOOL_BUTTON_GAP)
            .grow()
        )
            .id("color-menu"_spr)
            .children(
                createColorShortcut(Col::White, "white"),
                createColorShortcut(Col::Black, "black"),
                createColorShortcut(Col::LightRed, "red"),
                createColorShortcut(Col::LightYellow, "yellow"),
                createColorShortcut(Col::LightGreen, "green"),
                createColorShortcut(Col::LightBlue, "blue"),
                createColorShortcut(Col::Pink, "pink"),
                m_colorPaletteModeTogle
            );

        for (int i = 0; i < 7; i++) {
            auto button =  ui::buttonFrame("GJ_colorBtn_001.png", [this, i] (auto) {
                auto& recents = ScribbleManager::get()->getRecentColors();

                const auto col = i < recents.size() ? recents[i] : Col::White;

                m_colorFill->setColor(col);
                ScribbleManager::get()->setColor(col);
            })
                .id("recent-color-shortcut-{}"_spr, i + 1)
                .hide()
                .scaleToFit(COLOR_SHORTCUT_SIZE)
                .parent(m_colorMenu);

            m_recentColorButtons.push_back(button);
        }

        this->updateRecentColorButtons();

        m_toolOptionsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .reverse()
            .autoScale(false)
            .gap(TOOL_OPTIONS_GAP)
            .crossLineAlignment(AxisAlignment::End)
            .grow()
        )
            .id("tool-options-menu"_spr)
            .layoutAnchor(Anchor::TopRight).layoutAnchorOffset(-EDGE_PADDING / 2, -EDGE_PADDING / 2)
            .children(
                ui::menu(ui::row()
                    .alignment(AxisAlignment::Start)
                    .autoScale(false)
                    .gap(TOOL_OPTIONS_TOGGLE_GAP)
                    .crossAlignment(AxisAlignment::End)
                    .crossOverflow()
                )
                    .id("toggler-menu"_spr)
                    .width(TOOL_OPTIONS_TOGGLE_SIZE + TOOL_OPTIONS_TOGGLE_GAP + TOOL_OPTIONS_TOGGLE_LABEL_BOX.width)
                    .children(
                        ui::button(m_colorFill, [this] (auto) {
                            auto popup = ColorPickPopup::create(color_cast<ccColor3B>(ScribbleManager::get()->getColor().color));
                            // see im such a good girl all memory managing and shit
                            popup->setCallback([this, spr = Ref{m_colorFill}] (ccColor4B col) {
                                const auto col3B = color_cast<ccColor3B>(col);

                                spr->setColor(color_cast<ccColor3B>(col3B));
                                ScribbleManager::get()->setColor(col3B);
                                this->updateRecentColorButtons();
                            });
                            popup->show();
                        })
                            .id("color-button"_spr)
                            .scaleToFit(TOOL_OPTIONS_TOGGLE_SIZE),
                        ui::label("Color", Font::Default)
                            .id("color-label"_spr)
                            .fitBox(TOOL_OPTIONS_TOGGLE_LABEL_BOX, 0.45f)
                            .layoutBreakLine(),
                        ui::togglerBase([this] (auto, bool toggled) {
                            ScribbleManager::get()->setChroma(toggled);
                            m_chromaColorFill->m_bDontDraw = !toggled;
                        })
                            .id("chroma-toggle"_spr)
                            .toggle(ScribbleManager::get()->getColor().chroma)
                            .scaleToFit(TOOL_OPTIONS_TOGGLE_SIZE),
                        ui::label("Chroma", Font::Default)
                            .id("chroma-label"_spr)
                            .fitBox(TOOL_OPTIONS_TOGGLE_LABEL_BOX, 0.45f)
                            .layoutBreakLine(),
                        ui::togglerBase([] (auto, bool toggled) {
                            ScribbleManager::get()->setShadow(toggled);
                        })
                            .id("shadow-toggle"_spr)
                            .toggle(ScribbleManager::get()->getColor().shadow)
                            .scaleToFit(TOOL_OPTIONS_TOGGLE_SIZE),
                        ui::label("Shadow", Font::Default)
                            .id("shadow-label"_spr)
                            .fitBox(TOOL_OPTIONS_TOGGLE_LABEL_BOX, 0.45f)
                    ),
                ui::menu(ui::column()
                    .alignment(AxisAlignment::End)
                    .reverse()
                    .autoScale(false)
                    .gap(THICKNESS_MENU_GAP)
                    .crossLineAlignment(AxisAlignment::Center)
                    .grow()
                )
                    .id("thickness-menu"_spr)
                    .children(
                       m_thicknessLabel,
                        m_thicknessInput,
                        m_thicknessSlider,
                        m_colorMenu
                    )
            )
            .parent(this);

        this->setTool(ScribbleTool::Stroke, Query(m_toolsMenu).byID<Toggler>("stroke-button"_spr));

        m_undoButton = ui::buttonFrame(resources::frame::UNDO_BUTTON, [this] (auto) {
            ScribbleManager::get()->undoLastAction();

            this->updateUndoButton();
        })
            .id("undo-button"_spr)
            .scaleToFit(UNDO_MENU_BUTTON_SIZE);

        m_undoMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .autoScale(false)
            .gap(UNDO_MENU_GAP)
            .grow()
        )
            .id("undo-menu"_spr)
            .layoutAnchor(Anchor::BottomLeft).layoutAnchorOffset(EDGE_PADDING / 2, EDGE_PADDING / 2)
            .children(
                m_undoButton,
                ui::buttonFrame(resources::frame::TRASH_BUTTON, [] (auto) {
                    geode::createQuickPopup(
                        "Reset All",
                        "are u sureeeee u wanna delete everything",
                        "Nvm", "Yes !",
                        [] (FLAlertLayer*, bool btn2) {
                            if (btn2) {
                                ScribbleManager::get()->clearAll();
                            }
                        },
                        true, true
                    );
                })
                    .id("clear-all-button"_spr)
                    .scaleToFit(UNDO_MENU_BUTTON_SIZE),
                ui::buttonFrame("GJ_optionsBtn02_001.png", [] (auto) {
                    sillyedit::settings::SettingsPopup::create(feature)->show();
                })
                    .id("settings-button"_spr)
                    .scaleToFit(UNDO_MENU_BUTTON_SIZE)
            )
            .parent(this);

        this->updateUndoButton();

        return true;
    }

    void ScribbleMenu::setTool(ScribbleTool tool, geode::Toggler* toggler) {
        m_tool = tool;

        for (auto c : m_toolTogglers) {
            c->setToggled(false);
        }

        toggler->setToggled(true);

        m_thicknessSlider->setValue(ScribbleManager::get()->getThicknessForTool(m_tool));

        Setup(m_thicknessLabel)
                .text(tool == ScribbleTool::Text ? "Text Scale" : "Thickness")
                .scaleHeightToFit(THICKNESS_LABEL_HEIGHT);
    }

    void ScribbleMenu::updateRecentColorButtons() {
        auto& recents = ScribbleManager::get()->getRecentColors();

        for (auto button : m_colorShortcutButtons) {
            button->setVisible(!m_colorPaletteModeTogle->isToggled());
        }

        for (auto button : m_recentColorButtons) {
            button->setVisible(m_colorPaletteModeTogle->isToggled());
            button->setColor(Col::White);
        }

        for (int i = 0; i < recents.size(); i++) {
            m_recentColorButtons[i]->setColor(recents[i]);
        }

        m_colorPaletteModeTogle->getParent()->updateLayout();
    }

    ScribbleTool ScribbleMenu::getCurrentTool() const {
        return m_tool;
    }

    void ScribbleMenu::updateUndoButton() {
        Setup(m_undoButton)
            .color(ScribbleManager::get()->undoAvailable() ? *Col::White : Col::Gray)
            .enabled(ScribbleManager::get()->undoAvailable());
    }
    void ScribbleMenu::position() {
        auto bg = editor::ui()->getChildByID("background-sprite");
        auto leftLine = editor::ui()->getChildByID("spacer-line-left");
        auto rightLine = editor::ui()->getChildByID("spacer-line-right");

        if (!bg || !leftLine || !rightLine) {
            return;
        }

        const auto scale = bg->getScaleY();

        Setup(m_toolsMenu)
            .scale(scale)
            .updateLayout();

        Setup(m_toolOptionsMenu)
            .scale(scale)
            .updateLayout();

        Setup(m_undoMenu)
            .scale(scale)
            .updateLayout();

        Setup(this)
            .size(
                ui::left(rightLine).x - ui::right(leftLine).x,
                ui::sh(bg)
            );

        this->updateLayout();
    }
        
    ScribbleMenu* ScribbleMenu::create() {
        auto ret = new ScribbleMenu;

        if (!ret->init()) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}