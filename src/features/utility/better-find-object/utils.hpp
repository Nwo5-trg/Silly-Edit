#pragma once

namespace BetterFindObject {
    enum class SearchMode {
        All,
        Primary,
        Secondary,
        AllTargets,
        PrimaryInput,
        SecondaryInput,
        AllInputs
    };

    SearchMode getSearchMode(std::string str);
}