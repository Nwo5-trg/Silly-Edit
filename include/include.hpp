#pragma once

#include <Geode/loader/EventExport.hpp>

#undef MY_MOD_ID
#define MY_MOD_ID "nwo5.sillyedit"


namespace nwo5::sillyedit {
    /// toggle a feature
    /// @param feature feature id, features listed in src/feature/registry.hpp (e.g. FloodFill has id "Flood Fill")
    /// @param enable whether to enable or disable the feature
    /// @param mod what mod is disabling the feature, you can just leave this alone
    GEODE_EVENT_EXPORT(void, toggleFeature, (geode::ZStringView id, bool enable, geode::Mod* mod = geode::Mod::get()), (id, enable, mod));
    
    /// check if feature is enabled (accounts for enabled setting + mods disabling feature)
    /// @param feature feature id, features listed in src/feature/registry.hpp (e.g. FloodFill has id "Flood Fill")
    /// @returns if feature is enabled or false if feature doesnt exist
    GEODE_EVENT_EXPORT(bool, featureEnabled, (geode::ZStringView id), (id));
    // check if feature is force disabled (disabled by other mod(s))
    /// @param feature feature id, features listed in src/feature/registry.hpp (e.g. FloodFill has id "Flood Fill")
    /// @returns if feature is force disabled or false if feature doesnt exist
    GEODE_EVENT_EXPORT(bool, featureForceDisabled, (geode::ZStringView id), (id));
};