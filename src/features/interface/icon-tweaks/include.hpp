#pragma once

#include <Geode/modify/EditorUI.hpp>
#include <feature/include.hpp>

namespace IconTweaks {
    class $feature(IconTweaks) {
        void setup() override {
            m_data.reload = SettingReload::Editor;
        }

        void onEditor() override;
    } feature;

    class $setting_category("icon-tweaks-logo.png"_spr, "Retexture some icons in the editor cuz wat was rob actually doing");

    inline Setting<bool> viewTabDeathMarkers{
        "View Tab Death Markets", feature, true, SettingReload::Editor, "claudetop was actually smoking crack when he made these icons"
    };
    inline Setting<bool> hideUIButton{
        "BE Hide UI Button", feature, true, SettingReload::Editor, "i have permission to yoink the icon !"
    };
    inline Setting<bool> objectTabIcons{
        "Object Tab Icons", feature, true, SettingReload::Editor
    };
    inline Setting<std::string> blockTabMode{
        "Block Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> outlineTabMode{
        "Outline Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> slopeTabMode{
        "Slope Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> hazardTabMode{
        "Hazard Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> threedTabMode{
        "3D Tab Mode", feature, "Custom", {"Default", "Custom", "Alt"}, SettingReload::Editor, "has inbuilt alternate texture"
    };
    inline Setting<std::string> portalTabMode{
        "Portal Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> monsterTabMode{
        "Monster Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> pixelTabMode{
        "Pixel Tab Mode", feature, "Custom", {"Default", "Custom", "Alt"}, SettingReload::Editor, "has inbuilt alternate texture"
    };
    inline Setting<std::string> collectibleTabMode{
        "Collectible Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> iconTabMode{
        "Icon Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> decoTabMode{
        "Deco Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> sawbladeTabMode{
        "Sawblade Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> triggerTabMode{
        "Trigger Tab Mode", feature, "Custom", {"Default", "Custom"}, SettingReload::Editor
    };
    inline Setting<std::string> customTabMode{
        "Custom Tab Mode", feature, "Custom", {"Default", "Custom", "Alt"}, SettingReload::Editor, "has inbuilt alternate texture"
    };
}