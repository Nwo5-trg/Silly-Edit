#pragma once

#include <utils/include.hpp>

namespace GroupLabelShenanigans {
    enum class Label {
        Primary,
        Secondary,
        PrimaryInput,
        SecondaryInput
    };

    struct ObjectConfig final {
        std::vector<Label> firstRow;
        std::vector<Label> secondRow;
    };

    enum class Extra {
        None,
        ActivateGroup,
        ControlID,
        PulseTarget,
        Override,
        Follow
    };

    struct ExtraConfig final {
        Extra type = Extra::None;
        cocos2d::ccColor4B color = Col::Clear;
        cocos2d::ccColor4B offColor = Col::Clear;
    };
    
    class LabelOptions final {
    protected:
        std::array<ObjectConfig, nwo5::editor::constants::MAX_OBJECT_ID + 1> m_objectConfigs;
        std::array<ExtraConfig, nwo5::editor::constants::MAX_OBJECT_ID + 1> m_extraConfigs;
        std::array<bool, nwo5::editor::constants::MAX_OBJECT_ID + 1> m_blacklist;

    public:
        static constexpr auto BUF_SIZE = 11 * 4 + sizeof('/') * 3 + sizeof('\n') + sizeof('\0');

        LabelOptions();
        
        void addConfig(int id, const ObjectConfig& config);
        void addExtra(int id, const ExtraConfig& config);
        void blacklist(int id);

        void stringForObject(char* buf, GameObject* obj);
        std::optional<cocos2d::ccColor4B> extraForObject(GameObject* obj);

        void reset();
    };

    void parseLabels(LabelOptions& labelOptions);
}