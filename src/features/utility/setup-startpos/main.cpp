#include <utils/include.hpp>
#include "include.hpp"

using namespace geode::prelude;

static int portalToGamemode(GameObject* obj) {
    switch (obj->m_objectID) {
        case ObjectID::ShipPortal: return 1;
        case ObjectID::BallPortal: return 2;
        case ObjectID::UFOPortal: return 3;
        case ObjectID::WavePortal: return 4;
        case ObjectID::RobotPortal: return 5;
        case ObjectID::SpiderPortal: return 6;
        case ObjectID::SwingPortal: return 7;
        default: return 0;
    }
}

static Speed portalToSpeed(GameObject* obj) {
    switch (obj->m_objectID) {
        case ObjectID::SlowSpeedPortal: return Speed::Slow;
        case ObjectID::FastSpeedPortal: return Speed::Fast;
        case ObjectID::FasterSpeedPortal: return Speed::Faster;
        case ObjectID::FastestSpeedPortal: return Speed::Fastest;
        default: return Speed::Normal;
    }
}

namespace SetupStartpos {
    void LevelEditorLayer::setupStartpos(StartPosObject* startpos) {
        const auto startposX = startpos->m_positionX;
        
        GameObject* gamemodeObj = nullptr;
        GameObject* speedObj = nullptr;
        GameObject* miniObj = nullptr;
        GameObject* mirrorObj = nullptr;
        GameObject* dualObj = nullptr;

        std::vector<GameObject*> gravityObjs;

        for (auto obj : CCArrayExt<GameObject>(m_objects)) {
            // hopefully make things quicker
            if (obj->m_isDecoration || obj->m_isNoTouch) {
                continue;
            }

            const auto x = obj->getRealPosition().x;

            if (x > startposX) {
                continue;
            }

            const auto id = obj->m_objectID;

            switch (id) {
                case ObjectID::CubePortal: [[fallthrough]];
                case ObjectID::ShipPortal: [[fallthrough]];
                case ObjectID::BallPortal: [[fallthrough]];
                case ObjectID::UFOPortal: [[fallthrough]];
                case ObjectID::WavePortal: [[fallthrough]];
                case ObjectID::RobotPortal: [[fallthrough]];
                case ObjectID::SpiderPortal: [[fallthrough]];
                case ObjectID::SwingPortal: {
                    if (!gamemodeObj || x >= gamemodeObj->getRealPosition().x) {
                        gamemodeObj = obj;
                    }
                break; }
                case ObjectID::SlowSpeedPortal: [[fallthrough]];
                case ObjectID::NormalSpeedPortal: [[fallthrough]];
                case ObjectID::FastSpeedPortal: [[fallthrough]];
                case ObjectID::FasterSpeedPortal: [[fallthrough]];
                case ObjectID::FastestSpeedPortal: {
                    if (!speedObj || x >= speedObj->getRealPosition().x) {
                        speedObj = obj;
                    }
                break; }
                case ObjectID::RegularSizePortal: [[fallthrough]];
                case ObjectID::MiniSizePortal: {
                    if (!miniObj || x >= miniObj->getRealPosition().x) {
                        miniObj = obj;
                    }
                break; }
                case ObjectID::InverseMirrorPortal: [[fallthrough]];
                case ObjectID::RegularMirrorPortal: {
                    if (!mirrorObj || x >= mirrorObj->getRealPosition().x) {
                        mirrorObj = obj;
                    }
                break; }
                case ObjectID::DualPortal: [[fallthrough]];
                case ObjectID::ExitDualPortal: {
                    if (!dualObj || x >= dualObj->getRealPosition().x) {
                        dualObj = obj;
                    }
                break; }
                case ObjectID::LinkedTeleportPortals: {
                    if (!static_cast<TeleportPortalObject*>(obj)->m_gravityMode) { // unset
                        break;
                    }
                [[fallthrough]]; }
                case ObjectID::BlueGravityPad: [[fallthrough]];
                case ObjectID::SpiderOrb: [[fallthrough]];
                case ObjectID::SpiderPad: [[fallthrough]];
                case ObjectID::NormalGravityPortal: [[fallthrough]];
                case ObjectID::InverseGravityPortal: [[fallthrough]];
                case ObjectID::BlueGravityOrb: [[fallthrough]];
                case ObjectID::GreenGravityOrb: [[fallthrough]];
                case ObjectID::ToggleGravityPortal: [[fallthrough]];
                case ObjectID::GravityDashOrb: {
                    gravityObjs.push_back(obj);
                break;}
                default: break;
            }
        }

        if (SetupStartpos::gamemode) {
            startpos->m_startSettings->m_startMode = gamemodeObj ? portalToGamemode(gamemodeObj) : m_levelSettings->m_startMode;
        }
        if (SetupStartpos::freeMode && gamemodeObj) {
            // clean startpos ues this for freemode
            startpos->m_isIceBlock = static_cast<EffectGameObject*>(gamemodeObj)->m_cameraIsFreeMode;
        }
        if (SetupStartpos::speed) {
            startpos->m_startSettings->m_startSpeed = speedObj ? portalToSpeed(speedObj) : m_levelSettings->m_startSpeed;
        }
        if (SetupStartpos::mini) {
            startpos->m_startSettings->m_startMini = miniObj ? miniObj->m_objectID == 101 : m_levelSettings->m_startMini;
        }
        if (SetupStartpos::mirror) {
            startpos->m_startSettings->m_mirrorMode = mirrorObj ? mirrorObj->m_objectID == 45 : m_levelSettings->m_mirrorMode;
        }
        if (SetupStartpos::dual) {
            startpos->m_startSettings->m_startDual = dualObj ? dualObj->m_objectID == 286 : m_levelSettings->m_startDual;
        }
        if (SetupStartpos::gravity) {
            std::ranges::sort(gravityObjs, [] (auto a, auto b) {
                return a->m_positionX < b->m_positionX;
            });

            bool flip = m_levelSettings->m_isFlipped;

            for (auto obj : gravityObjs) {
                switch (obj->m_objectID) {
                    case ObjectID::BlueGravityPad: [[fallthrough]];
                    case ObjectID::SpiderOrb: [[fallthrough]];
                    case ObjectID::SpiderPad: {
                        flip = !obj->isFacingDown();
                    break; }
                    case ObjectID::NormalGravityPortal: {
                        flip = false;
                    break;}
                    case ObjectID::InverseGravityPortal: {
                        flip = true;
                    break; }
                    case ObjectID::LinkedTeleportPortals: { // portal is a special little girl
                        auto portal = static_cast<TeleportPortalObject*>(obj);

                        if (portal->m_gravityMode == 3) {
                            flip = !flip;
                        }
                        else {
                            flip = portal->m_gravityMode == 2; // flipped is 2
                        }
                    break; }
                    case ObjectID::BlueGravityOrb: [[fallthrough]]; // gravity *flipping* object
                    case ObjectID::GreenGravityOrb: [[fallthrough]];
                    case ObjectID::ToggleGravityPortal: [[fallthrough]];
                    case ObjectID::GravityDashOrb: {
                        flip = !flip;
                    break;}
                }
            }

            startpos->m_startSettings->m_isFlipped = flip;
        }
    }



    GameObject* LevelEditorLayer::createObject(int objectID, CCPoint position, bool noUndo) {
        GameObject* ret = GD::LevelEditorLayer::createObject(objectID, position, noUndo);

        if (SetupStartpos::enabled() && sillyedit::utils::shouldApplyCustomPlacedObjectOptions() && objectID == 31) {
            setupStartpos(static_cast<StartPosObject*>(ret));
        }
        
        return ret;
    }
}