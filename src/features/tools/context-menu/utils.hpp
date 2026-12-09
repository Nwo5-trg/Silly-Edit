#pragma once

#include <settings/include.hpp>

namespace CM {
    class Option;

    class ContextMenuNode final : public cocos2d::CCNode {
    protected:
        cocos2d::CCMenu* m_optionsMenu = nullptr;
        geode::NineSlice* m_background = nullptr;
        std::vector<std::pair<geode::Label*, const Option*>> m_labels;

        bool m_specialDown;

        static constexpr float WIDTH = 75.0f;
        static constexpr float SCREEN_PADDING = 10.0f;
        static constexpr float PADDING = 10.0f;
        static constexpr float GAP = 2.5f;

        static constexpr float OPTION_HEIGHT = 7.5f;
        static constexpr float OPTION_GAP = 2.5f;
        static constexpr float ICON_SIZE = 7.5f;
        static constexpr float LABEL_WIDTH = 35.0f;
        static constexpr float SPACER_HEIGHT = 1.5f;

        bool init();
        void update(float forceUpdate);

        void setup(std::vector<const Option*> options);

    public:
        void show(cocos2d::CCPoint pos, cocos2d::CCArray* objects);
        void hide();

        static ContextMenuNode* create();
    };

    class Option final {
    protected: 
        GenericSetting* getSetting(std::string suffix = "");
        
    public:
        // this is just so i dont have to type Options:: lol
        static void registerOptions(std::deque<Option>& options);

        enum class Condition {
            Default,
            DisallowMultiple,
            Static,
            StaticOnly
        };

        using Callback = geode::CopyableFunction<void(bool specialDown)>;

        struct NameType {
            std::string label;
            std::optional<std::string> special = std::nullopt;

            NameType() = default;
            NameType(const char* label, std::optional<std::string> special = std::nullopt)
                : label(label), special(std::move(special)) {}
        } name;
        struct ConditionType {
            Condition type = Condition::Default;
            geode::CopyableFunction<bool()> predicate = nullptr;

            ConditionType() = default;
            ConditionType(Condition type, geode::CopyableFunction<bool()> predicate = nullptr)
                : type(type), predicate(std::move(predicate)) {}
        } condition;
        Callback callback = nullptr;
        
        Setting<std::string>* m_enabled = static_cast<Setting<std::string>*>(getSetting());
        Setting<cocos2d::ccColor3B>* m_color = static_cast<Setting<cocos2d::ccColor3B>*>(getSetting(" Color"));
        Setting<int>* m_group = static_cast<Setting<int>*>(getSetting(" Group"));

        Option(NameType name, ConditionType condition, Callback callback)
            : name(std::move(name)), condition(std::move(condition)), callback(std::move(callback)) {}
        Option(NameType name, Callback callback)
            : name(std::move(name)), callback(std::move(callback)) {}

        bool enabled() const;
    };

    class OptionsRegistry final {
    protected:
        std::deque<Option> m_options;

        OptionsRegistry();

    public:
        static OptionsRegistry* get() {
            static OptionsRegistry inst;
            return &inst;
        }

        std::vector<const Option*> forObjects(cocos2d::CCArray* objects) const;
    };
}