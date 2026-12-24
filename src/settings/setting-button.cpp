#include <utils/include.hpp>
#include "core/general.hpp"
#include "popup.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace sillyedit::settings {
    bool SettingButtonBase::init(GenericSetting* genericSetting) {
        if (!CCNode::init() || !genericSetting->validOnPlatform()) {
            return false;
        }

        m_setting = genericSetting;

        Setup(this)
            .id("{}-setting"_spr, genericSetting->key())
            .size(SIZE)
            .anchor(Anchor::Center);

        m_label = ui::label(m_setting->name(), Font::Default)
            .id("label"_spr)
            .anchor(Anchor::Left)
            .alignment(Label::Alignment::Left)
            .pos(INPUT_SIZE.width + LABEL_PADDING / 2, SIZE.height / 2)
            .parent(this);

        m_inputMenu = ui::menu(true)
            .id("input-menu"_spr)
            .size(INPUT_SIZE)
            .pos(INPUT_SIZE / 2)
            .parent(this);

        m_helpButton = ui::buttonFrame(resources::frame::HELP, [this] (auto) {
            FLAlertLayer::create(
                "Help",
                m_setting->description(),
                "OK"
            )->show();
        })
            .id("help-button"_spr)
            .scaleToFit(HELP_BUTTON_SIZE)
            .hide();

        m_resetButton = ui::circleButtonFrame(resources::frame::RELOAD, [this] (auto) {
            this->resetSetting();
        })
            .id("reset-button"_spr)
            .scaleToFit(HELP_BUTTON_SIZE)
            .userObject("nwo5.silly-api/tooltip", TooltipInfo::create("Reset setting"))
            .hide();

        m_reloadIndicator = ui::buttonFrame(resources::frame::UPDATE)
            .id("reload-button"_spr)
            .scaleToFit(HELP_BUTTON_SIZE)
            .hide();

        m_helpMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::End)
            .gap(HELP_GAP)
            .autoScale(false)
            .grow()
            .reverse()
            .ignoreInvisible()
        )
            .id("help-menu"_spr)
            .height(HELP_BUTTON_SIZE)
            .anchor(Anchor::Right)
            .pos(ccAdd(SIZE, HELP_BUTTON_SIZE / 2))
            .children(
                m_helpButton,
                m_resetButton,
                m_reloadIndicator
            )
            .parent(this);

        return true;
    }

    GenericSetting* SettingButtonBase::getSetting() const {
        return m_setting;
    }
    Label* SettingButtonBase::getLabel() const {
        return m_label;
    }
    void SettingButtonBase::updateFont(geode::ZStringView font, geode::ZStringView secondary) {
        m_label->setFont(font);
    }

    bool NumberSettingButtonBase::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        m_input = ui::input(
            INPUT_SIZE.width - INPUT_PADDING, INPUT_SIZE.height * (2.0f / 3.0f) - INPUT_PADDING,
            std::nullopt, {}, Font::Default
        )
            .id("input"_spr)
            .pos(CCPoint{})
            .parent(m_inputMenu)
            .fontScale(0.4f);

        m_label->setFitBox({LABEL_SIZE.width - LABEL_PADDING, LABEL_SIZE.height - LABEL_PADDING}, 0.5f);

        return true;
    }
    void NumberSettingButtonBase::updateFont(geode::ZStringView font, geode::ZStringView secondary) {
        SettingButtonBase::updateFont(font, secondary);
        
        m_input->getContentLabel()->setFont(font);
        m_input->getPlaceholderLabel()->setFont(font);
    }

    bool ColorSettingButtonBase::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        m_colorFill = ui::sprite("color-button-fill.png"_spr);

        ui::button(m_colorFill, [this] (auto) {
            this->setupColorPicker();
        })
            .id("color-button"_spr)
            .scaleToFit(INPUT_SIZE.width * (4.0f/5.0f) - INPUT_PADDING)
            .pos(CCPoint{})
            .parent(m_inputMenu);

        m_colorFill->addChildAtPosition(ui::sprite("color-button-frame.png"_spr), Anchor::Center);

        m_label->setFitBox({LABEL_SIZE.width - LABEL_PADDING, LABEL_SIZE.height - LABEL_PADDING}, 0.5f);

        return true;
    }

    #define SE_SETUP_SETTING_BUTTON_CREATE(name) \
    name * name ::create(GenericSetting* genericSetting) { \
        auto ret = new name ; \
    \
        if (!ret->init(genericSetting)) { \
            delete ret; \
    \
            return nullptr; \
        } \
    \
        ret->autorelease(); \
    \
        return ret; \
    }

    bool BoolSettingButton::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();
        
        this->setup<T>();

        m_toggler = ui::togglerBase([this] (auto, bool toggled) {
            this->set<T>(toggled);
        })
            .id("toggle"_spr)
            .scaleToFit(INPUT_SIZE.width * (4.0f/5.0f) - INPUT_PADDING)
            .pos(CCPoint{})
            .parent(m_inputMenu)
            .toggle(setting->get());
        
        m_label->setFitBox({LABEL_SIZE.width - LABEL_PADDING, LABEL_SIZE.height - LABEL_PADDING}, 0.5f);

        return true;
    }
    void BoolSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        m_toggler->toggle(true);
    }
    SE_SETUP_SETTING_BUTTON_CREATE(BoolSettingButton)

    bool IntSettingButton::init(GenericSetting* genericSetting) {
        if (!NumberSettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        std::string placeholder;
        
        if (setting->hasMin()) {
            placeholder.append(fmt::format("{}<=", setting->min()));
        }
        placeholder.append(fmt::format("({})", fmt::to_string(setting->getDefault())));
        if (setting->hasMax()) {
            placeholder.append(fmt::format("<={}", setting->max()));
        }

        Setup(m_input)
            .placeholder(placeholder)
            .filter(CommonFilter::Int)
            .string(fmt::to_string(setting->get()))
            .callback([this] (const std::string& str) {
                auto setting = this->setting<T>();

                if (str.empty()) {
                    this->set<T>(setting->getDefault());
                }
                else {
                    this->set<T>(std::clamp(geode::utils::numFromString<T>(str).unwrapOrDefault(), setting->min(), setting->max()));
                    
                    if (str != "0") {
                        m_input->setString(fmt::to_string(setting->get()));
                    }
                }
            });

        if (const auto labelSize = cocos::getLabelSize(placeholder, Font::Default).width, inputSize = ui::w(m_input); labelSize > inputSize) {
            m_input->setPlaceholderScale(inputSize / labelSize);
        }

        return true;
    }
    void IntSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        m_input->setString(fmt::to_string(setting->getDefault()), true);
    }
    SE_SETUP_SETTING_BUTTON_CREATE(IntSettingButton)

    bool FloatSettingButton::init(GenericSetting* genericSetting) {
        if (!NumberSettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        std::string placeholder;
        
        if (setting->hasMin()) {
            placeholder.append(fmt::format("{}<=", setting->min()));
        }
        placeholder.append(fmt::format("({})", misc::formatFloat(setting->getDefault())));
        if (setting->hasMax()) {
            placeholder.append(fmt::format("<={}", setting->max()));
        }

        Setup(m_input)
            .placeholder(placeholder)
            .filter(CommonFilter::Float)
            .string(misc::formatFloat(setting->get()))
            .callback([this] (const std::string& str) {
                auto setting = this->setting<T>();

                if (str.empty()) {
                    this->set<T>(setting->getDefault());
                }
                else {
                    this->set<T>(std::clamp(geode::utils::numFromString<T>(str).unwrapOrDefault(), setting->min(), setting->max()));

                    if (!str.ends_with('.') && !str.ends_with('-') && str != "0") {
                        m_input->setString(misc::formatFloat(setting->get()));
                    }
                }
            });
        
        if (const auto labelSize = cocos::getLabelSize(placeholder, Font::Default).width, inputSize = ui::w(m_input); labelSize > inputSize) {
            m_input->setPlaceholderScale(inputSize / labelSize);
        }

        return true;
    }
    void FloatSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        m_input->setString(misc::formatFloat(setting->getDefault()), true);
    }
    SE_SETUP_SETTING_BUTTON_CREATE(FloatSettingButton)

    bool OpacitySettingButton::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        m_inputMenu->setPosition(CCPoint{});

        m_slider = Setup(
            SliderNode::create([this] (auto, auto) {
                auto setting = this->setting<T>();

                this->set<T>(std::clamp<int>(m_slider->getPercent() * 255, 0, 255));

                this->updateVisuals();
            }, true)
        )
            .id("input"_spr)
            .pos(SIZE.width / 2, SIZE.height * (3.0f/4.0f) - SLIDER_OFFSET)
            .scaleWidthToFit(SIZE.width * (3.0f/4.0f) - PADDING)
            .callbackSelect([this] (auto, auto) {
                if (auto popup = static_cast<SettingsPopup*>(CCDirector::get()->getRunningScene()->getChildByID("settings-popup"_spr))) {
                    popup->toggleSettingsDrag(false);
                }
            })
            .callbackUnselect([this] (auto, auto) {
                if (auto popup = static_cast<SettingsPopup*>(CCDirector::get()->getRunningScene()->getChildByID("settings-popup"_spr))) {
                    popup->toggleSettingsDrag(true);
                }
            })
            .parent(m_inputMenu);

        m_opacityLabel = ui::label("255", Font::Default)
            .scaleToFit(ui::w(m_slider->getThumb()) * 2.0f)
            .parent(m_slider->getThumb()).center().move(0.5f, 1.5f);

        m_slider->setPercent(setting->get() / 255.0f);

        Setup(m_label)
            .anchor(Anchor::Center)
            .scaleHeightToFit(SIZE.height / 2 - PADDING / 2)
            .limitScaleWidthToFit(SIZE.width - PADDING)
            .pos(SIZE.width / 2, SIZE.height * (1.0f/4.0f));

        return true;
    }
    void OpacitySettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        this->set<T>(setting->getDefault());

        m_slider->setPercent(setting->get() / 255.0f);
        this->updateVisuals();
    }
    void OpacitySettingButton::updateVisuals() {
        auto setting = this->setting<T>();

        m_slider->getBar()->setOpacity(setting->get());
        m_slider->getGroove()->setOpacity(setting->get() ? setting->get() : 255);
        m_slider->getGroove()->setColor(setting->get() ? *Col::White : Col::DarkGray);
        
        m_opacityLabel->setText(nwo5::utils::formatFloat(m_slider->getPercent() * 100.0f, 0));
    }
    SE_SETUP_SETTING_BUTTON_CREATE(OpacitySettingButton)

    bool StringSettingButton::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        m_inputMenu->setPosition(CCPoint{});

        m_input = ui::input(
            SIZE.width - PADDING, SIZE.height / 2 - PADDING / 2,
            std::nullopt,
            [this] (const std::string& str) {
                auto setting = this->setting<T>();

                if (str.empty()) {
                    this->set<T>(setting->getDefault());
                }
                else if (str == "\\0") {
                    this->set<T>("");
                }
                else {
                    this->set<T>(str);
                }
            },
            Font::Default
        )
            .id("input"_spr)
            .pos(SIZE.width / 2, SIZE.height * (3.0f/4.0f))
            .filter(CommonFilter::Any)
            .placeholder(setting->getDefault())
            .string(setting->get())
            .parent(m_inputMenu)
            .fontScale(0.4f);

        Setup(m_label)
            .anchor(Anchor::Center)
            .scaleHeightToFit(SIZE.height / 2 - PADDING / 2)
            .limitScaleWidthToFit(SIZE.width - PADDING)
            .pos(SIZE.width / 2, SIZE.height * (1.0f/4.0f));

        return true;
    }
    void StringSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        m_input->setString(setting->getDefault(), true);
    }
    void StringSettingButton::updateFont(geode::ZStringView font, geode::ZStringView secondary) {
        SettingButtonBase::updateFont(font, secondary);
        
        m_input->getContentLabel()->setFont(font);
        m_input->getPlaceholderLabel()->setFont(font);
    }
    SE_SETUP_SETTING_BUTTON_CREATE(StringSettingButton)

    bool StrenumSettingButton::init(GenericSetting* genericSetting) {
        if (!SettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        m_inputMenu->setPosition(CCPoint{});

        m_currentLabel = ui::label(Font::Gold)
            .id("current-label"_spr)
            .pos(SIZE.width / 2, SIZE.height * (3.0f/4.0f))
            .parent(m_inputMenu);

        m_nextArrow = ui::buttonFrame(resources::frame::GREEN_ARROW , [this] (auto) {
            this->setOption(
                (m_currentOption + 1) % this->setting<T>()->strenumValues().size(), true
            );
        })
            .id("next-button"_spr)
            .pos(SIZE.width - ARROW_SIZE / 2 - PADDING / 2, SIZE.height * (3.0f/4.0f))
            .scaleToFit(ARROW_SIZE)
            .parent(m_inputMenu)
            .flipX();
        
        m_prevArrow = ui::buttonFrame(resources::frame::GREEN_ARROW, [this] (auto) {
            // what the fuck even is this code what was i doing
            this->setOption(
                m_currentOption 
                    ? (m_currentOption - 1) % this->setting<T>()->strenumValues().size()
                    : this->setting<T>()->strenumValues().size() - 1, true
            );
        })
            .id("previous-button"_spr)
            .pos(0.0f + ARROW_SIZE / 2 + PADDING / 2, SIZE.height * (3.0f/4.0f))
            .scaleToFit(ARROW_SIZE)
            .parent(m_inputMenu);

        Setup(m_label)
            .anchor(Anchor::Center)
            .scaleHeightToFit(SIZE.height / 2 - PADDING / 2)
            .limitScaleWidthToFit(SIZE.width - PADDING)
            .pos(SIZE.width / 2, SIZE.height * (1.0f/4.0f));

        for (int i = 0; i < setting->strenumValues().size(); i++) {
            if (setting->strenumValues()[i] == setting->get()) {
                this->setOption(i, false);

                break;
            }
        }

        this->setOption(
            std::ranges::find(setting->strenumValues(), setting->get()) - setting->strenumValues().begin(), false
        );

        return true;
    }
    void StrenumSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        this->setOption(
            std::ranges::find(setting->strenumValues(), setting->getDefault()) - setting->strenumValues().begin(), true
        );
    }
    void StrenumSettingButton::updateFont(geode::ZStringView font, geode::ZStringView secondary) {
        SettingButtonBase::updateFont(font, secondary);
        
        m_currentLabel->setFont(secondary);

        Setup(m_currentLabel)
            .scaleHeightToFit(SIZE.height * (1.0f/2.0f) - PADDING / 2)
            .limitScaleWidthToFit(SIZE.width * (3.0f/4.0f) - PADDING);
    }

    void StrenumSettingButton::setOption(int option, bool set) {
        auto setting = this->setting<T>();

        const auto& str = setting->strenumValues()[option];

        Setup(m_currentLabel)
            .string(str)
            .scaleHeightToFit(SIZE.height * (1.0f/2.0f) - PADDING / 2)
            .limitScaleWidthToFit(SIZE.width * (3.0f/4.0f) - PADDING);

        if (set) {
            this->set<T>(str);
        }

        m_currentOption = option;
    }
    SE_SETUP_SETTING_BUTTON_CREATE(StrenumSettingButton)

    bool RGBSettingButton::init(GenericSetting* genericSetting) {
        if (!ColorSettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        m_colorFill->setColor(setting->get());

        return true;
    }
    void RGBSettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        this->set<T>(setting->getDefault());

        m_colorFill->setColor(setting->get());
    }
    void RGBSettingButton::setupColorPicker() {
        auto popup = ColorPickPopup::create(this->setting<T>()->get());

        popup->setCallback([this] (const ccColor4B& col4b) {
            const auto col = to3B(col4b);

            m_colorFill->setColor(col);
        
            auto setting = this->setting<T>();

            this->set<T>(col);
        });

        popup->show();
    }
    SE_SETUP_SETTING_BUTTON_CREATE(RGBSettingButton)

    bool RGBASettingButton::init(GenericSetting* genericSetting) {
        if (!ColorSettingButtonBase::init(genericSetting)) {
            return false;
        }

        auto setting = this->setting<T>();

        this->setup<T>();

        m_colorFill->setColor(color_cast<ccColor3B>(setting->get()));
        m_colorFill->setOpacity(setting->get().a);

        return true;
    }
    void RGBASettingButton::resetSetting() {
        auto setting = this->setting<T>();

        if (setting->get() == setting->getDefault()) {
            return;
        }

        this->set<T>(setting->getDefault());

        m_colorFill->setColor(color_cast<ccColor3B>(setting->get()));
        m_colorFill->setOpacity(setting->get().a);
    }
    void RGBASettingButton::setupColorPicker() {
        auto popup = ColorPickPopup::create(this->setting<T>()->get());

        popup->setCallback([this] (const ccColor4B& col) {
            m_colorFill->setColor(to3B(col));
            m_colorFill->setOpacity(col.a);

            auto setting = this->setting<T>();

            this->set<T>(col);
        });
        popup->show();
    }
    SE_SETUP_SETTING_BUTTON_CREATE(RGBASettingButton)

    SettingButtonBase* createSettingButton(GenericSetting* genericSetting) {
        switch (genericSetting->type()) {
            case SettingType::Bool: return BoolSettingButton::create(genericSetting);
            case SettingType::Int: return IntSettingButton::create(genericSetting);
            case SettingType::Opacity: return OpacitySettingButton::create(genericSetting);
            case SettingType::Float: return FloatSettingButton::create(genericSetting);
            case SettingType::String: {
                if (static_cast<Setting<std::string>*>(genericSetting)->isStrenum()) {
                    return StrenumSettingButton::create(genericSetting);
                }
                else {
                    return StringSettingButton::create(genericSetting);
                }
            }
            case SettingType::RGB: return RGBSettingButton::create(genericSetting);
            case SettingType::RGBA: return RGBASettingButton::create(genericSetting);
            default: return nullptr;
        }
    }
}