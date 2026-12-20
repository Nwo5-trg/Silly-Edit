#include "include.hpp"

using namespace geode::prelude;

namespace DefaultObjectOptions {    
    void ObjectOptions::addOption(int id, std::string_view customString) {
        m_options[id].append(fmt::format(",{}", customString));

        if (!id) {
            m_defaultOption = true;
        }
    }

    void ObjectOptions::reset() {
        m_options.fill("");
        m_simpleOptionsString.clear();
        m_defaultOption = false;
    }

    ObjectOptions* ObjectOptions::get() {
        static ObjectOptions inst;
        return &inst;
    }

    bool ObjectOptions::idHasOptions(int id) const {
        return id >= 0 && id < m_options.size() && m_options[id].size();
    }
    // starts with ,
    std::string ObjectOptions::getOptionsStringForID(int id) const {
        if (id >= 0 && id < m_options.size()) {
            return m_options[id];
        }

        return "";
    }

    bool ObjectOptions::defaultExists() const {
        return m_defaultOption;
    }
    std::string ObjectOptions::getDefaultOptionsString() const {
        return getOptionsStringForID(DEFAULT_OPTION_ID);
    }

    void ObjectOptions::updateSimpleOptionsString(bool dontFade, bool dontEnter, bool noGlow) {
        // 64 == dont fade prop, 67 == dont enter prop, 96 == no glow prop
        m_simpleOptionsString =  fmt::format(
            ",64,{},67,{},96,{}", 
            static_cast<int>(dontFade), 
            static_cast<int>(dontEnter), 
            static_cast<int>(noGlow)
        );
    }
    std::string ObjectOptions::getSimpleOptionsString() const {
        return m_simpleOptionsString;
    }
}