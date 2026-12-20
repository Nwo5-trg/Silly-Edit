#pragma once

#include <utils/include.hpp>

namespace DefaultObjectOptions {
    class ObjectOptions final {
    protected:
        std::array<std::string, nwo5::editor::constants::MAX_OBJECT_ID + 1> m_options;
        bool m_defaultOption = false;

        std::string m_simpleOptionsString;

        static constexpr size_t DEFAULT_OPTION_ID = 0;

        template<typename T>
        void addOption(int id, int key, T val) {
            m_options[id].append(fmt::format(",{},{}", key, val));

            if (!id) {
                m_defaultOption = true;
            }
        }
        template<>
        void addOption<bool>(int id, int key, bool val) {
            m_options[id].append(fmt::format(",{},{}", key, static_cast<int>(val)));

            if (!id) {
                m_defaultOption = true;
            }
        }
        void addOption(int id, std::string_view customString);

        void reset();

    public:
        static ObjectOptions* get();

        bool idHasOptions(int id) const;
        // starts with ,
        std::string getOptionsStringForID(int id) const;

        bool defaultExists() const;
        // starts with ,
        std::string getDefaultOptionsString() const;

        void updateSimpleOptionsString(bool dontFade, bool dontEnter, bool noGlow);
        // starts with ,
        std::string getSimpleOptionsString() const;

        void load();
    };
}