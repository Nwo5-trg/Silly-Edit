#include <settings/popup.hpp>
#include "include.hpp"
#include "utils.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static bool filterObject(GameObject* obj, BetterFindObject::SearchMode searchMode, trigger::InputType type, bool findTarget, int id) {
    if (id) {
        return false;
    }

    if (!findTarget) {
        switch (type) {
            case trigger::InputType::Group: {
                return editor::object::hasGroup(obj, id);
            }
            case trigger::InputType::Item: {
                return obj->m_objectID == ObjectID::CounterLabel && trigger::primaryTarget(obj) == id;
            }
            case trigger::InputType::Collision: {
                return obj->m_objectID == ObjectID::CollisionBlock && trigger::primaryTarget(obj) == id;
            }
            default: return false;
        }
    }

    if (trigger::type(obj) == trigger::ObjectType::Normal || obj->m_objectID == ObjectID::CounterLabel || obj->m_objectID == ObjectID::CollisionBlock) {
        return false;
    }

    const std::array<int, 4> ids{
        trigger::primaryTargetType(obj) == type ? trigger::primaryTarget(obj) : 0,
        trigger::secondaryTargetType(obj) == type ? trigger::secondaryTarget(obj) : 0,
        trigger::primaryInputType(obj) == type ? trigger::primaryInput(obj) : 0,
        trigger::secondaryInputType(obj) == type ? trigger::secondaryInput(obj) : 0,
    };

    switch (searchMode) {
        case BetterFindObject::SearchMode::All: {
            return ids[0] == id || ids[1] == id || ids[2] == id || ids[3] == id;
        }
        case BetterFindObject::SearchMode::Primary: {
            return ids[0] == id;
        }
        case BetterFindObject::SearchMode::Secondary: {
            return ids[1] == id;
        }
        case BetterFindObject::SearchMode::AllTargets: {
            return ids[0] == id || ids[1] == id;
        }
        case BetterFindObject::SearchMode::PrimaryInput: {
            return ids[2] == id;
        }
        case BetterFindObject::SearchMode::SecondaryInput: {
            return ids[3] == id;
        }
        case BetterFindObject::SearchMode::AllInputs: {
            return ids[2] == id || ids[3] == id;
        }
    }
}

namespace BetterFindObject {
    bool EditorWindowPopup::initWindow(EditorUI* editorUI, float width, float height, int windowID, int unused) {
        if (BetterFindObject::enabled() && typeinfo_cast<GD::FindObjectPopup*>(this)) {
            width = 300.0f;
            height = 100.0f;
        }

        return GD::EditorWindowPopup::initWindow(editorUI, width, height, windowID, unused);
    }





    void FindObjectPopup::updateSearch(bool show) {
        auto fields = m_fields.self();

        const auto split = string::splitView(fields->input->getString(), ",");
        const auto groups = split
            | std::views::transform([] (const auto& pStr) {
                return utils::numFromString<int>(pStr).unwrapOr(0);
            });

        const auto searchMode = BetterFindObject::getSearchMode(BetterFindObject::targetSearchMode);
        const bool selectionFilter = BetterFindObject::useSelectionAsFilter && editor::selection::count();
        auto objs = selectionFilter ? editor::selection::get() : editor::layer()->m_objects;

        auto found = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            if (BetterFindObject::logicalAnd) {
                if (!std::ranges::all_of(groups, [&] (int id) {
                    return filterObject(obj, searchMode, fields->type, fields->findTargetToggle->isToggled(), id); 
                })) {
                    continue;
                }
            }
            else {
                if (!std::ranges::any_of(groups, [&] (int id) {
                    return filterObject(obj, searchMode, fields->type, fields->findTargetToggle->isToggled(), id); 
                })) {
                    continue;
                }
            }

            found->addObject(obj);
        }

        fields->foundObjects.clear();

        if (!found->count()) {
            return;
        }

        object::cluster(fields->foundObjects, found, BetterFindObject::clustering);

        if (show) {
            fields->foundObjectIndex = 1;
            showCurrentIndex();
        }
        else {
            fields->foundObjectIndex = -1;
            fields->foundObjectsLabel->setText(fmt::format("0/{}", fields->foundObjects.size()));
        }
    }

    void FindObjectPopup::showCurrentIndex() {
        auto fields = m_fields.self();

        fields->foundObjectsLabel->setText(fmt::format("{}/{}", fields->foundObjectIndex + 1, fields->foundObjects.size()));

        const bool selectionFilter = BetterFindObject::useSelectionAsFilter && editor::selection::count();

        if (BetterFindObject::includeCurrentSelection && !selectionFilter) {
            editor::selection::add(fields->foundObjects[fields->foundObjectIndex], true);
        }
        else {
            editor::selection::set(fields->foundObjects[fields->foundObjectIndex], true);
        }

        if (BetterFindObject::moveCameraToSelection) {
            editor::moveTo(fields->foundObjects[fields->foundObjectIndex], true, 1.5f, BetterFindObject::zoomLimit, editor::zoom());
        }

        editor::update();
    }



    void FindObjectPopup::valueDidChange(int property, float value) {
        GD::FindObjectPopup::valueDidChange(property, value);

        if (!BetterFindObject::enabled()) {
            return;
        }

        auto fields = m_fields.self();

        if (!fields->updatingOriginal) {
            fields->input->setString(nwo5::utils::formatFloat(value, 0), true);
        }
    }

    void FindObjectPopup::onBuildWindowContent() {
        GD::FindObjectPopup::onBuildWindowContent();

        auto fields = m_fields.self();

        fields->title = m_mainLayer->getChildByType<CCLabelBMFont>();

        Setup(m_scrollContentMenu->getChildByTag(1)).moveX(30.0f);
        Setup(m_scrollContentMenu->getChildByTag(2)).moveX(-30.0f);

        auto select = m_scrollContentMenu->getChildByIndex(0);
        select->setVisible(false);

        fields->foundObjectsLabel = ui::label("0/0", Font::Default)
            .id("found-objects-label"_spr)
            .pos(select)
            .scaleHeightToFit(ui::sh(select) * (2.0f/3.0f))
            .parent(m_scrollContentMenu);

        auto idNameInput = static_cast<IDNameInput*>(m_idNameInputs->objectForKey(51));

        idNameInput->m_textInput->setVisible(false);

        fields->input = ui::input(ui::ssize(idNameInput->m_background), "1,2,3...", [this, idNameInput] (const std::string& str) {
            m_fields->updatingOriginal = true;
            idNameInput->m_textInput->setString(str);
            idNameInput->updateAutocomplete();
            m_fields->updatingOriginal = false;

            this->updateSearch(false);
        })
            .id("input"_spr)
            .pos(idNameInput->m_background)
            .fontScale(0.45f)
            .parent(m_mainLayer);

        fields->input->getBGSprite()->setOpacity(0);

        auto optionsButton = m_buttonMenu->getChildByTag(-1);

        ui::buttonFrame(resources::frame::HELP, [] (auto) {
            FLAlertLayer::create(
                "Help", R"(Togglers on the right determine group type, block id is collision id
Find target toggle finds triggers targeting the group, instead of objects containing the group
Do note that counter labels and collision blocks count as "having" their group, not targeting it)",
                "Ok"
            )->show();
        })
            .id("help-button"_spr)
            .scaleToFit(ui::sw(optionsButton))
            .pos(ui::left(optionsButton, 5.0f + ui::sw(optionsButton) / 2))
            .parent(m_buttonMenu);
    }

    void FindObjectPopup::onFieldEnter() {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onFieldEnter();
        }

        this->onFindStep(misc::CCTag::create(2));
    }

    void FindObjectPopup::onFindStep(cocos2d::CCObject* sender) {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onFindStep(sender);
        }
        
        auto fields = m_fields.self();

        if (fields->foundObjects.empty()) {
            fields->foundObjectsLabel->setColor(Col::LightRed);
            fields->foundObjectsLabel->runAction(CCTintTo::create(0.5f, 255, 255, 255));

            return;
        }

        if (sender->getTag() == 1) {
            if (--fields->foundObjectIndex < 0) {
                fields->foundObjectIndex = fields->foundObjects.size() - 1;
            }
        }
        else {
            if (++fields->foundObjectIndex >= fields->foundObjects.size()) {
                fields->foundObjectIndex = 0;
            }
        }

        this->showCurrentIndex();
    }

    void FindObjectPopup::onOptions(cocos2d::CCObject* sender) {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onOptions(sender);
        }

        sillyedit::settings::SettingsPopup::create(feature)->show();
    }





    void Feature::onSettingChanged(std::string, GenericSetting*) {
        if (!BetterFindObject::enabled()) {
            return;
        }

        if (auto popup = static_cast<BetterFindObject::FindObjectPopup*>(CCDirector::get()->getRunningScene()->getChildByType<GD::FindObjectPopup>())) {
            popup->updateSearch(true);
        }
    }
}