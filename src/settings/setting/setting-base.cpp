#include "setting.hpp"

using namespace geode::prelude;

namespace sillyedit::settings {
    std::string generateKey(std::string key) {
        return string::toLower(string::replace(key, " ", "-"));
    }
    std::string generateKey(std::string key, std::string category) {
        return string::toLower(string::replace(fmt::format("{}-{}", key, category), " ", "-"));
    }
}