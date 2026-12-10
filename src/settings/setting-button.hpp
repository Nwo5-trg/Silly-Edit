#pragma once

#include <nwo5.silly-api/utils/include.hpp>
#include <nwo5.silly-api/nodes/include.hpp>
#include <nwo5.silly-api/ui/include.hpp>
#include "include.hpp"

namespace sillyedit::settings {
    class SettingButtonBase : public cocos2d::CCNode {
    public:
        static constexpr cocos2d::CCSize SIZE{90.0f, 30.0f};

    protected:
        GenericSetting* m_setting = nullptr;
        geode::Label* m_label = nullptr;
        cocos2d::CCMenu* m_inputMenu = nullptr;
        cocos2d::CCMenu* m_helpMenu = nullptr;
        geode::Button* m_helpButton = nullptr;
        geode::Button* m_resetButton = nullptr;
        geode::Button* m_reloadIndicator = nullptr;

        static constexpr cocos2d::CCSize INPUT_SIZE = {SIZE.width * (3.0f / 10.0f), SIZE.height};
        static constexpr float INPUT_PADDING = 5.0f;

        static constexpr cocos2d::CCSize LABEL_SIZE = {SIZE.width * (7.0f / 10.0f), SIZE.height};
        static constexpr float LABEL_PADDING = 5.0f;

        static constexpr float HELP_BUTTON_SIZE = 7.5f;
        static constexpr float HELP_GAP = 5.0f;

        bool init(GenericSetting* settingpSetting);

        template<typename T>
        void setup() {
            auto cast = this->setting<T>();

            m_resetButton->setVisible(cast->get() != cast->getDefault());

            // idek it wasnt working now it is and im not sure this is a reason - it shoudlnt be the reason - but im scared
            const auto shouldShowHelp = m_setting->hasDescription();
            m_helpButton->setVisible(shouldShowHelp);

            if (shouldShowHelp) {
                const auto str = m_setting->description();
                nwo5::nodes::TooltipInfo::create(m_helpButton, geode::utils::string::toUpper(str.substr(0, 1)) + str.substr(1));
            }

            const auto shouldShowReload = cast->requiresReload();
            m_reloadIndicator->setVisible(shouldShowReload);

            m_helpMenu->updateLayout();
            
            if (!shouldShowReload) {
                return;
            }

            switch (cast->reload()) {
                case SettingReload::Editor: {
                    nwo5::ui::Setup(m_reloadIndicator)
                        .color(nwo5::utils::Col::Orange)
                        .callback([] (auto) {
                            geode::Notification::create("editor reload is required to apply setting !", geode::NotificationIcon::Info)->show();
                        })
                        .userObject("nwo5.silly-api/tooltip", nwo5::nodes::TooltipInfo::create("Editor reload required"));
                break; }
                case SettingReload::Pause: {
                    nwo5::ui::Setup(m_reloadIndicator)
                        .color(nwo5::utils::Col::Red)
                        .callback([] (auto) {
                            geode::Notification::create("pause menu reload is required to apply setting !", geode::NotificationIcon::Info)->show();
                        })
                        .userObject("nwo5.silly-api/tooltip", nwo5::nodes::TooltipInfo::create("Pause reload required"));
                break; }
                case SettingReload::Popup: {
                    nwo5::ui::Setup(m_reloadIndicator)
                        .color(nwo5::utils::Col::Blue)
                        .callback([] (auto) {
                            geode::Notification::create("settings popup reload is required to apply setting !", geode::NotificationIcon::Info)->show();
                        })
                        .userObject("nwo5.silly-api/tooltip", nwo5::nodes::TooltipInfo::create("Popup reload required"));
                break; }
                case SettingReload::Game: {
                    nwo5::ui::Setup(m_reloadIndicator)
                        .color(nwo5::utils::Col::Gray)
                        .callback([] (auto) {
                            geode::Notification::create("game reload is required to apply setting !", geode::NotificationIcon::Info)->show();
                        })
                        .userObject("nwo5.silly-api/tooltip", nwo5::nodes::TooltipInfo::create("Game reload required"));
                break; }
                default: return;
            }
        }

        template<typename T>
        void set(const T& val) {
            auto cast = static_cast<Setting<T>*>(m_setting);

            cast->set(val);
            m_resetButton->setVisible(val != cast->getDefault());
            m_helpMenu->updateLayout();
            SettingChangedEvent().send(m_setting);
        }

        template<typename T>
        Setting<T>* setting() const {
            return static_cast<Setting<T>*>(m_setting);
        }
    
    public:
        GenericSetting* getSetting() const;
        geode::Label* getLabel() const;
        virtual void updateFont(geode::ZStringView font, geode::ZStringView secondary);

        virtual void resetSetting() = 0;
    };
    class NumberSettingButtonBase : public SettingButtonBase {
    protected:
        geode::TextInput* m_input;

        bool init(GenericSetting* genericSetting);
        void updateFont(geode::ZStringView font, geode::ZStringView secondary) override;
    };
    class ColorSettingButtonBase : public SettingButtonBase {
    protected:
        cocos2d::CCSprite* m_colorFill;

        bool init(GenericSetting* genericSetting);

        virtual void setupColorPicker() = 0;
    };

    class BoolSettingButton final : public SettingButtonBase {
    private:
        geode::Toggler* m_toggler = nullptr;

        using T = bool;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;
    public:
        static BoolSettingButton* create(GenericSetting* genericSetting);
    };
    class IntSettingButton final : public NumberSettingButtonBase {
    private:
        using T = int;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;

    public:
        static IntSettingButton* create(GenericSetting* genericSetting);
    };
    class FloatSettingButton final : public NumberSettingButtonBase {
    private:
        using T = float;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;
        
    public:
        static FloatSettingButton* create(GenericSetting* genericSetting);
    };
    class OpacitySettingButton final : public SettingButtonBase {
    private:
        geode::Label* m_opacityLabel = nullptr;
        geode::SliderNode* m_slider = nullptr;

        static constexpr float PADDING = 2.5f;
        static constexpr float SLIDER_OFFSET = 5.0f;
        
        using T = int;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;

        void updateVisuals();
        
    public:
        static OpacitySettingButton* create(GenericSetting* genericSetting);
    };
    class StringSettingButton final : public SettingButtonBase {
    private:
        geode::TextInput* m_input = nullptr;

        static constexpr float PADDING = 2.5f;
        
        using T = std::string;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;
        void updateFont(geode::ZStringView font, geode::ZStringView secondary) override;
        
    public:
        static StringSettingButton* create(GenericSetting* genericSetting);
    };
    class StrenumSettingButton final : public SettingButtonBase {
    private:
        geode::Button* m_nextArrow;
        geode::Button* m_prevArrow;
        geode::Label* m_currentLabel;

        int m_currentOption;

        static constexpr float PADDING = 2.5f;
        static constexpr float ARROW_SIZE = 10.0f;
        // static constexpr float ARROW_GAP = 10.0f;

        using T = std::string;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;
        void updateFont(geode::ZStringView font, geode::ZStringView secondary) override;

        void setOption(int option, bool set);
        
    public:
        static StrenumSettingButton* create(GenericSetting* genericSetting);
    };
    class RGBSettingButton final : public ColorSettingButtonBase {
    private:
        using T = cocos2d::ccColor3B;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;

        virtual void setupColorPicker() override;
    public:
        static RGBSettingButton* create(GenericSetting* genericSetting);
    };
    class RGBASettingButton final : public ColorSettingButtonBase {
    private:
        using T = cocos2d::ccColor4B;

        bool init(GenericSetting* genericSetting);
        void resetSetting() override;

        virtual void setupColorPicker() override;
    public:
        static RGBASettingButton* create(GenericSetting* genericSetting);
    };

    SettingButtonBase* createSettingButton(GenericSetting* genericSetting);
}