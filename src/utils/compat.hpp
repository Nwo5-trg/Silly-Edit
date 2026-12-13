#pragma once

#include <nwo5.silly-api/include.hpp>

namespace sillyedit::utils {
    static constexpr std::string_view BETTER_EDIT_ID{"hjfod.betteredit"};
    bool isBetterEditLoaded();
    geode::Mod* getBetterEdit();
    template<typename T>
    std::optional<T> getBetterEditSetting(std::string_view key) {
        auto be = getBetterEdit();

        if (!be) {
            return std::nullopt;
        }

        return be->getSettingValue<T>(key);
    }
    template<typename T>
    bool setBetterEditSetting(std::string_view key, T val) {
        auto be = getBetterEdit();

        if (!be) {
            return false;
        }

        be->setSettingValue<T>(key, val);

        return true;
    }
    
    static constexpr std::string_view TINKER_EDIT_ID{"alphalaneous.tinker"};
    bool isTinkerLoaded();
    geode::Mod* getTinker();
    template<typename T>
    std::optional<T> getTinkerSetting(std::string_view key) {
        auto tinker = getTinker();

        if (!tinker) {
            return std::nullopt;
        }

        return tinker->getSettingValue<T>(key);
    }
    template<typename T>
    bool setTinkerSetting(std::string_view key, T val) {
        auto tinker = getTinker();

        if (!tinker) {
            return false;
        }

        tinker->setSettingValue<T>(key, val);

        return true;
    }

    void enableHook(geode::Mod* mod, std::string_view key);
    void disableHook(geode::Mod* mod, std::string_view key);
    void conditionallyEnableHook(bool enable, geode::Mod* mod, std::string_view key);

    template <typename T, typename Callback>
    geode::ListenerHandle* listenToSetting(cocos2d::CCNode* parent, std::string_view id, std::string_view mod, std::string key, Callback&& callback, int priority) {
        using Ty = typename geode::SettingTypeForValueType<T>::SettingType;
        using Ret = geode::utils::function::Return<decltype(callback)>;
        if constexpr (std::is_same_v<Ret, void>) {
            return parent->addEventListener(id, geode::SettingChangedEventV3(std::string{mod}, std::move(key)), [callback = std::forward<Callback>(callback)] (std::shared_ptr<geode::SettingV3> setting) {
                    if (auto ty = geode::cast::typeinfo_pointer_cast<Ty>(setting)) {
                        return callback(ty->getValue());
                    }
                },
                priority
            );
        }
        else {
            return parent->addEventListener(id, geode::SettingChangedEventV3(std::string{mod}, std::move(key)), [callback = std::forward<Callback>(callback)] (std::shared_ptr<geode::SettingV3> setting) {
                    if (auto ty = geode::cast::typeinfo_pointer_cast<Ty>(setting)) {
                        return callback(ty->getValue());
                    }
                    return Ret{};
                },
                priority
            );
        }
    }
}

template <size_t N>
struct StringConcatTinkerID {
    static constexpr size_t extra = sizeof("alphalaneous.tinker");
    char buffer[extra + N]{};
    constexpr StringConcatTinkerID(const char (&pp)[N]) {
        char id[] = "alphalaneous.tinker";
        for (int i = 0; i < sizeof(id); ++i) {
            buffer[i] = id[i];
        }
        buffer[extra - 1] = '/';
        for (int i = 0; i < N; ++i) {
            buffer[extra + i] = pp[i];
        }
    }
};

template <StringConcatTinkerID Str>
constexpr auto operator""_tinker() {
    return Str.buffer;
}