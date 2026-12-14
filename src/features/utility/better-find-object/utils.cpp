#include "include.hpp"

using namespace geode::prelude;

namespace BetterFindObject {
    SearchMode getSearchMode(std::string str) {
        static std::unordered_map<std::string, SearchMode> map{
            {"All", SearchMode::All}, {"Primary", SearchMode::Primary},
            {"Secondary", SearchMode::Secondary},{"All Targets", SearchMode::AllTargets},
            {"Primary Input", SearchMode::PrimaryInput}, {"Secondary Input", SearchMode::SecondaryInput},
            {"All Inputs", SearchMode::AllInputs}
        };

        return map[str];
    }
}