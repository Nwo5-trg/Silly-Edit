#include <Geode/loader/ModSettingsManager.hpp>
#include <utils/include.hpp>
#include "core/popup.hpp"
#include "popup.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace sillyedit::settings {
    bool SettingsPopup::init(std::optional<std::string> page) {
        if (!Popup::init(SIZE.width, SIZE.height, resources::sprite::EMPTY_BACKGROUND)) {
            return false;
        }

        Setup(m_mainLayer->getChildByType<NineSlice>())
            .id("outline"_spr)
            .order(5);

        m_closeBtn->setVisible(false);

        const float POPUP_OFFSET = 10.0f / CCDirector::get()->getContentScaleFactor();

        Setup(this)
            .id("settings-popup"_spr)
            .opacity(sillyedit::settings::popupOverlayOpacity.get());

        m_background = ui::sprite("game_bg_13_001.png");

        Setup(m_background)
            .id("background"_spr)
            .layoutAnchor(Anchor::Center)
            .ignoreAnchorForPos(false)
            .order(-1)
            .textureRect({{0.0f, ui::h(m_background) - SIZE.height - POPUP_OFFSET * 2}, SIZE - POPUP_OFFSET * 2})
            .parent(m_mainLayer);

        if (sillyedit::settings::showTooltips) {
            m_tooltip = Setup(Tooltip::create(Font::Chat))
                .id("tooltip"_spr)
                .scale(0.35f)
                .parent(m_mainLayer);
        }

        m_versionLabel = ui::label(Font::Chat)
            .id("version-label"_spr)
            .layoutAnchor(Anchor::Left).layoutAnchorOffsetX(PADDING / 2)
            .string(fmt::format("sillyedit {} <3", Mod::get()->getVersion().toVString()))
            .scaleHeightToFit(VERSION_LABEL_HEIGHT)
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Is it \"sillyedit\" or \"SillyEdit\" (idk !)"));

        m_keybindsButton = ui::button(ui::buttonBG("Open Keybinds"), [this] (auto) {
                auto popup = geode::openSettingsPopup(Mod::get(), sillyedit::settings::popupTheme != "Geode");

                if (!popup) {
                    return;
                }

                auto content = popup->getChildByIDRecursive("content-layer");
                auto input = popup->getChildByIDRecursive("search-input");
                auto label = popup->m_mainLayer->getChildByType<Label>();

                if (!content || !input || !label) {
                    return;
                }

                const auto selectedFeature = m_settingsMap[m_selectedFeature].category->name;

                static_cast<TextInput*>(input)->setPlaceholder("Search Keybinds...");

                if (selectedFeature == "General") {
                    label->setString("Keybinds");

                    return;
                }

                label->setString(fmt::format("{} Keybinds", selectedFeature).c_str());

                if (auto resetButton = *Query(popup->m_mainLayer).byID<Button>("reset-settings-button")) {
                    Setup(resetButton)
                        .size(CCSizeZero)
                        .hide();
                    static_cast<ButtonSprite*>(resetButton->getDisplayNode())->setOpacity(0);
                }

                struct SettingNode {
                    CCNode* self = nullptr;
                    Toggler* toggler = nullptr;
                    Label* label = nullptr;
                };
                std::vector<SettingNode> titleNodes;
                
                for (auto child : content->getChildrenExt()) {
                    if (auto toggler = *Query(child).byID<Toggler>("collapse-toggler")) {
                        if (auto label = *Query(child).byID("name-menu").byID<Label>("setting-name-label"); label && label->getFont()->getFontFile() == Font::Gold) {
                            titleNodes.emplace_back(child, toggler, label);
                        }
                    }
                }

                for (const auto& node : titleNodes) {
                    const auto feature = node.label->getString();

                    node.self->setContentHeight(0.0f);
                    for (auto child : node.self->getChildrenExt()) {
                        child->setVisible(false);
                    }

                    if (selectedFeature != feature) {
                        node.toggler->activate();
                    }

                    node.toggler->setVisible(false);
                }
        })
            .id("keybinds-button"_spr)
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Open keybinds"))
            .scaleHeightToFit(TOP_BAR_BUTTON_SIZE);

        m_resetAllButton = ui::button(ui::buttonBG("Reset All"), [this] (auto) {
                geode::createQuickPopup(
                    "Reset All",
                    "are u sureeeee u wanna reset all settings, no taksies backsies",
                    "Nvm", "Yes !",
                    [this] (FLAlertLayer*, bool btn2) {
                        if (!btn2) {
                            return;
                        }

                        for (auto& button : m_settingsMap[m_selectedFeature].buttons) {
                            button->resetSetting();
                        }
                    },
                    true, true
                );
        })
            .id("reset-all-button"_spr)
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Reset all settings"))
            .scaleHeightToFit(TOP_BAR_BUTTON_SIZE);

        m_incompatWarningButton = ui::button(
            ui::dummy(ui::row()
                .alignment(AxisAlignment::Start)
                .gap(2.5f)
                .autoScale(false)
                .grow()
            )
                .children(
                    ui::frame(resources::frame::WARNING)
                        .scaleToFit(INCOMPAT_WARNING_HEIGHT),
                    ui::label("Potential Incompat", Font::Gold)
                        .scaleHeightToFit(INCOMPAT_WARNING_HEIGHT * (3.0f/4.0f))
                ),
            [this] (auto) {
                FLAlertLayer::create(
                    "Incompat warning !",
                    m_settingsMap[m_selectedFeature].feature->data().incompatMessage,
                    "Oki"
                )->show();
            }
        )
            .id("incompat-warning-button")
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Feature potentially conflicting with installed mods, click for more info"));

        m_topShadow = ui::frame("d_gradient_c_01_001.png")
            .id("shadow"_spr)
            .layoutAnchor(Anchor::Bottom)
            .anchor(Anchor::Top)
            .flipY()
            .stretchToFit(SIZE.width, TOP_BAR_SHADOW_HEIGHT);

        m_topBar = Setup(CCLayerColor::create())
            .id("top-bar"_spr)
            .layout(AnchorLayout::create())
            .layoutAnchor(Anchor::Top).layoutAnchorOffsetY(-POPUP_OFFSET)
            .ignoreAnchorForPos(false)
            .size(SIZE.width - POPUP_OFFSET * 2, TOP_BAR_HEIGHT)
            .order(-1)
            .children(
                m_versionLabel,
                ui::menu(ui::row()
                    .alignment(AxisAlignment::End)
                    .gap(TOP_BAR_BUTTON_GAP)
                    .autoScale(false)
                    .grow()
                    .reverse()
                )
                    .id("top_bar_menu"_spr)
                    .layoutAnchor(Anchor::Right).layoutAnchorOffsetX(-PADDING / 2)
                    .height(TOP_BAR_BUTTON_SIZE)
                    .children(
                        m_keybindsButton,
                        m_resetAllButton,
                        ui::circleButtonFrame(resources::frame::FOLDER, [] (auto) {
                            file::openFolder(Mod::get()->getConfigDir());
                        })
                            .id("config-dir-button"_spr)
                            .scaleToFit(TOP_BAR_BUTTON_SIZE)
                            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Open config dir")),
                        ui::circleButtonFrame(resources::frame::SAVE, [] (auto) {
                            file::openFolder(Mod::get()->getSaveDir());
                        })
                            .id("save-dir-button"_spr)
                            .scaleToFit(TOP_BAR_BUTTON_SIZE)
                            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Open save dir")),
                        ui::circleButton(ui::label("C", Font::Default), [] (auto) {
                            MDPopup::create("Credits", CREDITS_STRING, "Close")->show();
                        })
                            .id("credits-button"_spr)
                            .scaleToFit(TOP_BAR_BUTTON_SIZE)
                            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Credits")),
                        m_incompatWarningButton
                    ),
                m_topShadow
            )
            .parent(m_mainLayer);

        m_sideBar = Setup(CCLayerColor::create())
            .id("side-bar"_spr)
            .layout(AnchorLayout::create())
            .layoutAnchor(Anchor::BottomLeft).layoutAnchorOffset(POPUP_OFFSET, POPUP_OFFSET)
            .ignoreAnchorForPos(false)
            .size(SIDE_BAR_WIDTH, SIZE.height - POPUP_OFFSET * 2 - ui::h(m_topBar))
            .order(-1)
            .parent(m_mainLayer);

        m_featuresScroll = Setup(alpha::ui::AdvancedScrollLayer::create(ui::size(m_sideBar)))
            .id("feature-scroll"_spr)
            .layoutAnchor(Anchor::Center)
            .parent(m_sideBar);
        m_featuresScroll->setOvershoot(15.0f);
        m_featuresScroll->getContentLayer()->setLayout(ui::column()
            .alignment(AxisAlignment::End)
            .gap(SIDE_BAR_LABEL_GAP)
            .crossAlignment(AxisAlignment::Start)
            .cross(false)
            .autoScale(false)
            .crossOverflow(false)
            .reverse()
            .grow()
            .ignoreInvisible(false)
            .crossLineAlignment(AxisAlignment::Start)
            .padding({PADDING / 2, 2.5f, 0.0f, 5.0f})
        );

        auto featuresScrollbar = alpha::ui::AdvancedScrollBar::create(
            m_featuresScroll, alpha::ui::ScrollOrientation::Vertical
        );

        auto featuresScrollbarStyle = alpha::ui::RoundedScrollStyle();
        featuresScrollbarStyle.m_track = [] {
            auto track = alpha::ui::RoundedScrollTrack::create();
            
            track->setClickColor({0, 0, 0, 0});
            track->setBackgroundColor({0, 0, 0, 0});

            return track;
        };
        
        featuresScrollbar->setStyle(featuresScrollbarStyle);

        Setup(featuresScrollbar)
            .id("features-scroll-bar"_spr)
            .layoutAnchor(Anchor::BottomRight)
            .size(FEATURE_SCROLLBAR_WIDTH, ui::sh(m_featuresScroll))
            .parent(m_sideBar);

        m_settingsScroll = Setup(alpha::ui::AdvancedScrollLayer::create(
            {SIZE - CCSize{SIDE_BAR_WIDTH, TOP_BAR_HEIGHT} - POPUP_OFFSET * 2}
        ))
            .id("settings-scroll"_spr)
            .layoutAnchor(Anchor::BottomRight).layoutAnchorOffset(-POPUP_OFFSET, POPUP_OFFSET)
            .parent(m_mainLayer);
        m_settingsScroll->setOvershoot(20.0f);
        m_settingsScroll->getContentLayer()->setLayout(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(SETTING_BUTTON_GAP)
            .crossAlignment(AxisAlignment::End)
            .autoScale(false)
            .crossOverflow()
            .ignoreInvisible(false)
            .padding({0.0f, PADDING / 2 + 5.0f, 0.0f, 0.0f})
        );

        for (auto& category : SettingsManager::get()->categories()) {
            auto name = category.name;

            if (const auto pos = name.find("Title"); pos != std::string::npos) {
                name.erase(name.find("Title"));

                auto label = *ui::label(name, Font::Gold)
                    .scaleHeightToFit(TITLE_LABEL_HEIGHT)
                    .anchor(Anchor::Left);

                ui::dummy(ui::row()
                    .alignment(AxisAlignment::Center)
                    .gap(FEATURE_LABEL_ICON_GAP)
                    .autoScale(false)
                    .grow()
                    .crossOverflow()
                )
                    .id("{}-title"_spr, string::replace(string::toLower(name), " ", "-"))
                    .height(TITLE_LABEL_HEIGHT)
                    .anchor(Anchor::Left)
                    .children(
                        label
                    )
                    .parent(m_featuresScroll);

                m_titles.push_back(label);

                continue;
            }

            auto& entry = m_settingsMap[name];
            entry = {FeatureManager::get()->getFeature(name), &category, nullptr, {}};

            for (auto setting : category.settings) {
                auto settingButton = sillyedit::settings::createSettingButton(setting);

                // it returns false if setting is invalid on platform
                if (!settingButton) {
                    if (setting->name() == "Enabled") {
                        break;
                    }

                    continue;
                }

                if (setting->name() == "Enabled") {
                    settingButton->setZOrder(-1);
                }

                entry.buttons.push_back(settingButton);
            }

            auto featureButton = *ui::button(ui::label(name, Font::Default), [this, name, invalid = !entry.validOnPlatform()] (auto) {
                if (invalid) {
                    return Notification::create("feature unsupported on platform 3:", NotificationIcon::Error)->show();
                }

                m_selectedFeature = name;
                
                this->updateCurrentFeature();
            });
                
            ui::menu(ui::row()
                .alignment(AxisAlignment::Center)
                .gap(FEATURE_LABEL_ICON_GAP)
                .autoScale(false)
                .grow()
            )
                .id("{}-category"_spr, string::replace(string::toLower(name), " ", "-"))
                .height(FEATURE_LABEL_HEIGHT)
                .anchor(Anchor::Left)
                .children(
                    ui::sprite(category.logo)
                        .scaleHeightToFit(FEATURE_LABEL_HEIGHT),
                    Setup(featureButton)
                        .scaleHeightToFit(FEATURE_LABEL_HEIGHT)
                        .anchor(Anchor::Left)
                        // one liner abuse :3
                        .userFlag(entry.validOnPlatform() ? "" : "unavailable-on-platform"_spr)
                        .userObject("nwo5.silly-api/tooltip", TooltipInfo::create(category.description))
                )
                .parent(m_featuresScroll);

            entry.featureButton = featureButton;
        }

        // i need to update it or it just breaks :3
        m_featuresScroll->getContentLayer()->updateLayout();
        m_featuresScroll->setScrollX(0.0f);
        m_featuresScroll->setScrollY(0.0f);

        ui::dummy()
            .id("let-me-scroll-further-down-uwu"_spr)
            .size(ui::w(m_settingsScroll->getContentLayer()), SettingButtonBase::SIZE.height * 2)
            .order(1)
            .parent(m_settingsScroll);

        m_closeButton = ui::button(ui::buttonBG("Close"), [this] (auto) {
            this->onClose(m_closeBtn);
        })
            .id("close-button"_spr)
            .layoutAnchor(geode::Anchor::BottomRight).layoutAnchorOffset(-POPUP_OFFSET - PADDING / 2, POPUP_OFFSET + PADDING / 2)
            .scaleHeightToFit(FLOATING_MENU_BUTTON_SIZE)
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("I should add commiting settings icl"));

        auto searchSpacer = *ui::frame("edit_vLine_001.png")
            .id("search-spacer"_spr)
            .stretchToFit(1.0f, FLOATING_MENU_BUTTON_SIZE)
            .hide();

        auto searchCycleDownButton = *ui::buttonFrame(resources::frame::BLUE_ARROW, [this] (auto) {
            if (--m_searchIndex < 0) {
                m_searchIndex = m_currentSearchMatches - 1;
            }

            this->updateCurrentSearch();
        })
            .id("search-cycle-down-button"_spr)
            .rotation(-90.0f)
            .scaleWidthToFit(SEARCH_CYCLE_BUTTON_SIZE)
            .hide()
            .layoutPrevGap(SEARCH_CYCLE_BUTTON_GAP);

        auto searchCycleUpButton = *ui::buttonFrame(resources::frame::BLUE_ARROW, [this] (auto) {
            if (++m_searchIndex >= m_currentSearchMatches) {
                m_searchIndex = 0;
            }

            this->updateCurrentSearch();
        })
            .id("search-cycle-up-button"_spr)
            .rotation(90.0f)
            .scaleWidthToFit(SEARCH_CYCLE_BUTTON_SIZE)
            .hide();

        m_searchInput = ui::input(SEARCH_INPUT_SIZE, "Query...", [this] (const std::string& str) {
            m_searchIndex = 0;
            m_currentSearch = str;
            
            this->updateCurrentSearch();
        }, Font::Default)
            .id("search-input"_spr)
            .hide();

        m_searchIndexLabel = ui::label("0/0", Font::Gold)
            .id("search-index-label"_spr)
            .scaleHeightToFit(FLOATING_MENU_BUTTON_SIZE)
            .hide();

        m_searchNodes = {
            searchSpacer,
            searchCycleDownButton,
            searchCycleUpButton,
            m_searchInput,
            m_searchIndexLabel
        };

        m_floatingMenuBackground = Setup(CCLayerColor::create())
            .id("floating-menu-background"_spr)
            .size(ui::w(m_topBar) - ui::w(m_sideBar), FLOATING_MENU_BUTTON_SIZE + PADDING / 2)
            .layout(ui::anchor())
            .layoutAnchor(geode::Anchor::BottomRight).layoutAnchorOffset(-POPUP_OFFSET, POPUP_OFFSET)
            .children(
                ui::menu(ui::row()
                    .alignment(AxisAlignment::End)
                    .gap(FLOATING_MENU_GAP)
                    .autoScale(false)
                    .grow()
                    .reverse()
                )
                    .id("floating-menu"_spr)
                    .order(10)
                    .layoutAnchor(geode::Anchor::Right).layoutAnchorOffsetX(-PADDING / 2)
                    .children(
                        m_closeButton,
                        ui::circleButtonFrame(resources::frame::SEARCH, [this] (auto) {
                            if (m_searchInput->isVisible()) {
                                for (auto node : m_searchNodes) {
                                    node->setVisible(false);
                                }

                                m_searchInput->getParent()->updateLayout();
                                m_searchInput->unfocus();

                                m_currentSearch = "";
                                this->updateCurrentSearch();
                            }
                            else {
                                for (auto node : m_searchNodes) {
                                    node->setVisible(true);
                                }
                                
                                m_searchInput->getParent()->updateLayout();
                                m_searchInput->focus();

                                m_currentSearch = m_searchInput->getString();
                                
                                // if the search is empty i dont want settings scroll to weirdly snap to 0.0f
                                if (!m_currentSearch.empty()) {
                                    this->updateCurrentSearch();
                                }
                            }
                        })
                            .scaleToFit(FLOATING_MENU_BUTTON_SIZE)
                            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Toogle search settings")),
                        searchSpacer,
                        searchCycleDownButton,
                        searchCycleUpButton,
                        m_searchInput,
                        m_searchIndexLabel
                    )
            )
            .parent(m_mainLayer);

        if (page.has_value()) {
            m_selectedFeature = page.value();
            m_pageInitialized = true;
        }
        else {
            m_selectedFeature = sillyedit::settings::saveSettingPage
                ? Mod::get()->getSavedValue<std::string>("general-settings-page")
                : "General";
        }

        this->updateTheme();
        this->updateCurrentFeature();

        this->scheduleUpdate();

        this->addEventListener(SettingChangedEvent(), [this] (GenericSetting* setting) {
            if (setting->requiresReload()) {
                m_reloadSettingsActivated[setting->key()] = setting->reload();
            }

            if (setting->key().ends_with(settings::generateKey(FeatureEnum::Popup))) {
                this->updateTheme();
            }
        });

        return true;
    }
    void SettingsPopup::update(float) {
        if (m_versionLabel) {
            m_versionLabel->setColor(misc::getChroma<ccColor3B>(1.5f, {}, 0.5f));
        }

        for (const auto& [index, tuple] : m_settingsMap) {
            if (auto button = tuple.featureButton) {
                if (button->getUserFlag("unavailable-on-platform"_spr)) {
                    button->setColor(Col::Gray);
                }
                else if (m_unmatchedFeatures.contains(index)) {
                    button->setColor(m_theme.unmatchedSettingColor);
                }
                else {
                    button->setColor(m_theme.textColor);
                }
            }
        }

        if (m_settingsMap.contains(m_selectedFeature)) {
            const auto col = m_unmatchedFeatures.contains(m_selectedFeature)
                ? misc::getChroma<ccColor3B>(1.5f, 180.0f, (1.0f/3.0f), m_theme.unmatchedSelectedFeatureDarkness)
                : misc::getChroma<ccColor3B>(1.5f, 180.0f, (1.0f/3.0f));

            m_settingsMap[m_selectedFeature].featureButton->setColor(col);
        }
    }

    void SettingsPopup::updateCurrentFeature() {
        if (!m_settingsMap.contains(m_selectedFeature)) {
            m_selectedFeature = "General";
        }

        if (!m_pageInitialized) {
            Mod::get()->setSavedValue<std::string>("general-settings-page", m_selectedFeature);
        }

        for (auto node : m_settingsScroll->getContentLayer()->getChildrenExt().toVector()) {
            // so i dont remove the dummy node letting me scroll further
            if (node->getZOrder() != 1) {
                m_settingsScroll->removeChild(node, true);
            }
        }
        
        for (const auto& button : m_settingsMap[m_selectedFeature].buttons) {
            m_settingsScroll->addChild(button);
        }

        this->updateSettingLabels(false);

        m_settingsScroll->getContentLayer()->updateLayout();
        // dont even fucking question it
        m_settingsScroll->setScrollY(0.05f);
        m_settingsScroll->setScrollY(0.0f);

        m_incompatWarningButton->setVisible(false);

        if (auto feature = m_settingsMap[m_selectedFeature].feature) {
            if (const auto& data = feature->data(); data.hasIncompats()) {
                for (const auto& mod : data.incompatMods.list) {
                    if (Loader::get()->isModLoaded(mod)) {
                        m_incompatWarningButton->setVisible(true);

                        break;
                    }
                }
            }
        }

        m_incompatWarningButton->getParent()->updateLayout();

        if (ModSettingsManager::from(Mod::get())->get(m_settingsMap[m_selectedFeature].category->name).get()) {
            static_cast<ButtonBackgroundSprite*>(m_keybindsButton->getDisplayNode())->setColor(Col::White);
            m_keybindsButton->setEnabled(true);
        }
        else {
            static_cast<ButtonBackgroundSprite*>(m_keybindsButton->getDisplayNode())->setColor(Col::Gray);
            m_keybindsButton->setEnabled(false);
        }
    }
    void SettingsPopup::updateCurrentSearch() {
        m_unmatchedFeatures.clear();
        m_unmatchedSettings.clear();

        m_currentSearchMatches = 0;
        
        if (m_currentSearch.empty()) {
            this->updateCurrentFeature();

            m_searchIndexLabel->setText("0/0");

            return;
        }

        CCNode* matchedFeatureButton = nullptr;
        CCNode* matchedSettingButton = nullptr;

        for (auto [featureName, tuple] : m_settingsMap) {
            if (!tuple.validOnPlatform()) {
                continue;
            }

            double weighted = 0.0;
            const auto featureMatched = misc::weightedFuzzyMatch(featureName, m_currentSearch, 1, weighted);

            if (featureMatched && weighted >= 60.0 + 10.0 * m_currentSearch.size()) {
                if (m_currentSearchMatches++ == m_searchIndex) {
                    m_selectedFeature = featureName;
                    matchedFeatureButton = tuple.featureButton;
                }
            }
            else {
                bool settingMatchFound = false;

                for (auto button : tuple.buttons) {
                    weighted = 0;
                    const auto settingMatched = misc::weightedFuzzyMatch(button->getSetting()->name(), m_currentSearch, 1, weighted);

                    if (settingMatched && weighted >= 60.0 + 10.0 * m_currentSearch.size()) {
                        settingMatchFound = true;

                        if (m_currentSearchMatches++ == m_searchIndex) {
                            m_selectedFeature = featureName;
                            matchedFeatureButton = tuple.featureButton;
                            matchedSettingButton = button;
                        }
                    }
                    else {
                        m_unmatchedSettings.insert(button);
                    }
                }

                if (!settingMatchFound) {
                    m_unmatchedFeatures.insert(featureName);
                }
            }
        }

        this->updateCurrentFeature();

        if (!m_currentSearchMatches) {
            m_searchIndexLabel->setText("0/0");
            m_searchInput->setTextColor(Col::LightGray);

            return;
        }

        m_searchInput->setTextColor(color_cast<ccColor4B>(m_theme.textColor));
        m_searchIndexLabel->setText(fmt::format("{}/{}", m_searchIndex + 1, m_currentSearchMatches));

        m_featuresScroll->getContentLayer()->updateLayout();
        m_featuresScroll->setScrollY(
            matchedFeatureButton 
                ? ((ui::h(m_featuresScroll->getContentLayer()) - ui::y(matchedFeatureButton->getParent())) - ui::sh(matchedFeatureButton->getParent()) * 1.5f - 5.0f)
                : 0.0f
        );
        m_settingsScroll->getContentLayer()->updateLayout();
        m_settingsScroll->setScrollY(
            matchedSettingButton 
                ? ((ui::h(m_settingsScroll->getContentLayer()) - ui::y(matchedSettingButton)) - ui::sh(matchedSettingButton) / 2 - 5.0f)
                : 0.0f
        );

        // bandaid fix to nodes occasionally being invisible when seacrhing for some reason
        // still doesnt fix it rarely scrolling to the wrong place but wtv idec
        for (auto node : m_settingsScroll->getContentLayer()->getChildrenExt()) {
            node->setVisible(true);
        }
    }

    void SettingsPopup::updateTheme() {
        // allow themes to customize unmatched feature/setting color, unmatched selected feature darkness, floating menu opacity/color (fuck it the opacity for all the menus also making floating menu color different for geode theme), top menu shadow opacity
        static StringMap<Theme> THEME_MAP{
            {"Default", {{152, 86, 51, 255}, {84, 84, 84, 255}, {104, 104, 104, 255}, {0, 0, 0, 100}, {0, 0, 0, 50}, Col::White, {127, 127, 127}, 0.5f}},
            {"Alt", {{192, 104, 64, 255}, {114, 60, 35, 255}, {150, 150, 150, 255}, {0, 0, 0, 100}, {0, 0, 0, 50}, Col::White, {127, 127, 127}, 0.5f}},
            {"Geode", {{29, 28, 38, 255}, {16, 15, 21, 255}, {22, 21, 29, 255}, {0, 0, 0, 100}, {13, 11, 16, 200}, Col::White, Col::DarkGray, 0.5f}},
            {"Catpuccin", {{17, 17, 27, 255}, {30, 30, 46, 255}, {24, 24, 37, 255}, {0, 0, 0, 100}, {13, 11, 16, 200}, {205, 214, 244}, {108, 112, 134}, 0.5f}}
        };

        if (sillyedit::settings::popupTheme == "Custom") {
            m_theme = {
                sillyedit::settings::backgroundColor,
                sillyedit::settings::sideBarColor,
                sillyedit::settings::topBarColor,
                sillyedit::settings::topShadowColor,
                sillyedit::settings::floatingMenuColor,
                sillyedit::settings::textColor,
                sillyedit::settings::unmatchedSettingColor,
                sillyedit::settings::unmatchedSelectedFeatureDarkness
            };
        }
        else {
            m_theme = THEME_MAP[sillyedit::settings::popupTheme.get()];
        }

        m_theme.mainFont = fmt::format("{}{}.fnt", sillyedit::settings::mainFont.get().starts_with("silly") ? ""_spr : "", sillyedit::settings::mainFont.get()),
        m_theme.secondaryFont = fmt::format("{}{}.fnt", sillyedit::settings::secondaryFont.get().starts_with("silly") ? ""_spr : "", sillyedit::settings::secondaryFont.get()),
        m_theme.enumFont = fmt::format("{}{}.fnt", sillyedit::settings::enumFont.get().starts_with("silly") ? ""_spr : "", sillyedit::settings::enumFont.get()),
        
        Setup(m_background)
            .color(color_cast<ccColor3B>(m_theme.background))
            .opacity(m_theme.background.a);

        m_background->setTexture(CCTextureCache::get()->addImage(
            fmt::format("game_bg_{:02}_001.png", sillyedit::settings::useCustomBackground ? sillyedit::settings::settingsBackground : 13).c_str(), true
        ));

        Setup(m_sideBar)
            .color(color_cast<ccColor3B>(m_theme.sideBar))
            .opacity(m_theme.sideBar.a);

        Setup(m_topBar)
            .color(color_cast<ccColor3B>(m_theme.topBar))
            .opacity(m_theme.topBar.a);

        Setup(m_topShadow)
            .color(color_cast<ccColor3B>(m_theme.topShadow))
            .opacity(m_theme.topShadow.a);

        Setup(m_floatingMenuBackground)
            .color(color_cast<ccColor3B>(m_theme.floatingMenuBackground))
            .opacity(m_theme.floatingMenuBackground.a);

        m_searchInput->getContentLabel()->setFont(m_theme.mainFont);
        m_searchInput->getPlaceholderLabel()->setFont(m_theme.mainFont);

        m_searchIndexLabel->setFont(m_theme.secondaryFont);
        Setup(m_searchIndexLabel).scaleHeightToFit(FLOATING_MENU_BUTTON_SIZE);

        Setup(static_cast<ButtonBackgroundSprite*>(m_closeButton->getDisplayNode()))
            .font(m_theme.secondaryFont)
            .scaleHeightToFit(FLOATING_MENU_BUTTON_SIZE);
        m_closeButton->setContentWidth(ui::sw(m_closeButton->getDisplayNode()));

        m_closeButton->updateLayout();

        Setup(static_cast<ButtonBackgroundSprite*>(m_keybindsButton->getDisplayNode()))
            .font(m_theme.secondaryFont)
            .scaleHeightToFit(TOP_BAR_BUTTON_SIZE);
        m_keybindsButton->setContentWidth(ui::sw(m_keybindsButton->getDisplayNode()));
        Setup(static_cast<ButtonBackgroundSprite*>(m_resetAllButton->getDisplayNode()))
            .font(m_theme.secondaryFont)
            .scaleHeightToFit(TOP_BAR_BUTTON_SIZE);
        m_resetAllButton->setContentWidth(ui::sw(m_resetAllButton->getDisplayNode()));

        m_resetAllButton->getParent()->updateLayout();

        this->updateSettingLabels(true);
    }
    void SettingsPopup::updateSettingLabels(bool updateTheme) {
        for (const auto& [_, tuple] : m_settingsMap) {
            for (auto button : tuple.buttons) {
                button->getLabel()->setColor(m_unmatchedSettings.contains(button) ? m_theme.unmatchedSettingColor : m_theme.textColor);

                if (updateTheme) {
                    button->updateFont(m_theme.mainFont, m_theme.enumFont);
                }
            }

            if (updateTheme) {
                static_cast<Label*>(tuple.featureButton->getDisplayNode())->setFont(m_theme.mainFont);
            }
        }

        if (updateTheme) {
            for (auto title : m_titles) {
                title->setFont(m_theme.secondaryFont);
                Setup(title).scaleHeightToFit(TITLE_LABEL_HEIGHT);
            }
        }
    }

    void SettingsPopup::toggleSettingsDrag(bool enable) {
        m_settingsScroll->setDraggingEnabled(enable);
    }

    void SettingsPopup::onClose(CCObject* sender) {
        if (!sillyedit::settings::showReloadWarnings || m_reloadSettingsActivated.empty()) {
            return Popup::onClose(sender);
        }
        
        std::vector<SettingReload> reloads;

        for (auto [_, reload] : m_reloadSettingsActivated) {
            reloads.push_back(reload);
        }

        Popup::onClose(sender);

        std::string str;

        if (const auto count = std::ranges::count(reloads, SettingReload::Editor)) {
            str.append(fmt::format("{} settings that require editor reload, ", count));
        }
        if (const auto count = std::ranges::count(reloads, SettingReload::Game)) {
            str.append(fmt::format("{} settings that require game reload, ", count));
        }
        if (const auto count = std::ranges::count(reloads, SettingReload::Pause)) {
            str.append(fmt::format("{} settings that require editor pause menu reload, ", count));
        }
        if (const auto count = std::ranges::count(reloads, SettingReload::Popup)) {
            str.append(fmt::format("{} settings that require settings popup reload, ", count));
        }

        str.pop_back();
        str.pop_back();

        if (const auto i = str.find_last_of(','); i != std::string::npos) {
            str.replace(str.find_last_of(','), 1, ", and");
        }
        
        str.append(" have been changed");

        if (str.empty()) {
            return;
        }
        
        FLAlertLayer::create(
            "BTW",
            {str},
            "OK"
        )->show();
    }

    SettingsPopup* SettingsPopup::create(std::optional<std::string> page) {
        auto ret = new SettingsPopup;

        if (!ret->init(std::move(page))) {
            delete ret;
            
            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}