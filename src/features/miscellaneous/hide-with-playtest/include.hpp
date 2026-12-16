#pragma once

#include <feature/include.hpp>

namespace HideWithPlaytest {
    class $feature(HideWithPlaytest) {} feature;
    
    class $setting_category("hide-with-playtest-logo.png"_spr, "Configure what is visible during playtesting");

    inline Setting<bool> hideTriggers{
        "Hide Triggers", feature, true
    };
    inline Setting<OpacityType> triggerOpacity{
        "Trigger Opacity", feature, 0
    };
    inline Setting<bool> hideSpecialBlocks{
        "Hide Special Blocks", feature, true
    };
    inline Setting<OpacityType> specialBlockOpacity{
        "Special Block Opacity", feature, 0
    };
};