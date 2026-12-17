#include <settings/popup.hpp>
#include "include.hpp"
#include "utils.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

static bool filterObject(GameObject* obj, BetterFindObject::SearchMode searchMode, trigger::InputType type, bool findTarget, int id) {
    if (!id) {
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
            width = FindObjectPopup::WIDTH;
            height = FindObjectPopup::HEIGHT;
        }

        return GD::EditorWindowPopup::initWindow(editorUI, width, height, windowID, unused);
    }





    void FindObjectPopup::updateSearch() {
        auto fields = m_fields.self();

        const auto split = string::splitView(fields->input->getString(), ",");
        const auto groups = split
            | std::views::transform([] (const auto& pStr) {
                return utils::numFromString<int>(pStr).unwrapOr(0);
            });

        const auto searchMode = BetterFindObject::getSearchMode(BetterFindObject::targetSearchMode);
        auto objs = (BetterFindObject::useSelectionAsFilter && editor::selection::count()) ? editor::selection::get() : editor::layer()->m_objects;
        const auto filter = GameManager::get()->getGameVariable(GameVar::FindObjectApplyFilters);

        auto found = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(objs)) {
            if (BetterFindObject::logicalAnd) {
                if (!std::ranges::all_of(groups, [&] (int id) {
                    return (filter ? editor::ui()->canSelectObject(obj) : true) && filterObject(obj, searchMode, fields->type, fields->findTargetToggle->isToggled(), id); 
                })) {
                    continue;
                }
            }
            else {
                if (!std::ranges::any_of(groups, [&] (int id) {
                    return (filter ? editor::ui()->canSelectObject(obj) : true) && filterObject(obj, searchMode, fields->type, fields->findTargetToggle->isToggled(), id); 
                })) {
                    continue;
                }
            }

            found->addObject(obj);
        }

        fields->foundObjects.clear();

        if (!found->count()) {
            fields->foundObjectsLabel->setText("0/0");
            // highkey abusing this function but lol it works and is technically safe
            this->onFindStep();

            return;
        }

        object::cluster(fields->foundObjects, found, BetterFindObject::clustering);

        fields->foundObjectIndex = 1;
        this->showCurrentIndex();
    }

    void FindObjectPopup::showCurrentIndex() {
        auto fields = m_fields.self();

        fields->foundObjectsLabel->setText(fmt::format("{}/{}", fields->foundObjectIndex + 1, fields->foundObjects.size()));

        if (BetterFindObject::includeCurrentSelection && (!BetterFindObject::useSelectionAsFilter || editor::selection::empty())) {
            selection::add(fields->foundObjects[fields->foundObjectIndex], true);
        }
        else {
            selection::set(fields->foundObjects[fields->foundObjectIndex], true);
        }

        if (BetterFindObject::moveCameraToSelection) {
            editor::moveTo(fields->foundObjects[fields->foundObjectIndex], true, 1.5f, BetterFindObject::zoomLimit, editor::zoom());
        }

        editor::update();
    }

    void FindObjectPopup::setType(trigger::InputType type, Toggler* toggler) {
        auto fields = m_fields.self();

        fields->type = type;

        for (auto c : fields->typeToggles) {
            c->setToggled(false);
        }

        toggler->setToggled(true);

        this->updateLabel();

        if (BetterFindObject::liveUpdateSearch) {
            this->updateSearch();
        }
    }

    void FindObjectPopup::updateLabel() {
        auto fields = m_fields.self();
        const std::string targetText{fields->findTargetToggle->isToggled() ? " Target" : ""};
        const std::string selectionFilterText{(BetterFindObject::useSelectionAsFilter && editor::selection::count()) ? " In Selection" : ""};

        switch (fields->type) {
            case nwo5::editor::trigger::InputType::Group: {
                fields->title->setString(fmt::format("Find{} Group ID{}", targetText, selectionFilterText).c_str());
            break; }
            case nwo5::editor::trigger::InputType::Item: {
                fields->title->setString(fmt::format("Find{} Item ID{}", targetText, selectionFilterText).c_str());
            break; }
            case nwo5::editor::trigger::InputType::Collision: {
                fields->title->setString(fmt::format("Find{} Block ID{}", targetText, selectionFilterText).c_str());
            break; }
            default: break;
        }

        Setup(fields->title)
            .scaleHeightToFit(15.0f)
            .limitScaleWidthToFit(175.0f);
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

        if (!BetterFindObject::enabled()) {
            return;
        }

        auto fields = m_fields.self();

        Setup(m_scrollContentMenu->getChildByTag(1))
            .move(30.0f, VANILLA_OFFSET);
        Setup(m_scrollContentMenu->getChildByTag(2))
            .move(-30.0f, VANILLA_OFFSET);

        for (auto c : m_buttonMenu->getChildrenExt()) {
            if (c->getTag() == 51) {
                c->setPositionY(ui::y(c) + VANILLA_OFFSET);
            }
        }

        auto select = *Setup(m_scrollContentMenu->getChildByIndex(0))
            .moveY(VANILLA_OFFSET)
            .hide();

        fields->foundObjectsLabel = ui::label("0/0", Font::Default)
            .id("found-objects-label"_spr)
            .pos(select)
            .scaleHeightToFit(ui::sh(select) * (2.0f/3.0f))
            .parent(m_scrollContentMenu);

        auto idNameInput = static_cast<IDNameInput*>(m_idNameInputs->objectForKey(51));

        idNameInput->m_textInput->setVisible(false);
        Setup(idNameInput->m_background)
            .moveY(VANILLA_OFFSET);

        fields->title = Setup(idNameInput->m_label)
            .anchor(Anchor::Top)
            .pos(ui::top(m_background, -PADDING / 2));

        fields->input = ui::input(ui::ssize(idNameInput->m_background), "1,2,3...", [this, idNameInput] (const std::string& str) {
            m_fields->updatingOriginal = true;
            idNameInput->m_textInput->setString(str);
            idNameInput->updateAutocomplete();
            m_fields->updatingOriginal = false;

            if (BetterFindObject::liveUpdateSearch) {
                this->updateSearch();
            }
        })
            .id("input"_spr)
            .pos(idNameInput->m_background)
            .fontScale(0.45f)
            .parent(m_mainLayer);

        fields->input->getBGSprite()->setOpacity(0);

        auto optionsButton = m_buttonMenu->getChildByTag(-1);

        Setup(InfoAlertButton::create(
            "Help", R"(Togglers on the <cp>right</c> determine group type, block id is collision id
<cf>Find target</c> toggle finds triggers <co>targeting</c> the group, instead of objects <cy>containing</c> the group
Do note that <cr>counter labels and collision blocks</c>  count as "having" their group, not targeting it)",
            1.0f
        ))
            .id("help-button"_spr)
            .scaleToFit(15.0f)
            .pos(optionsButton)
            .parent(m_buttonMenu);

        optionsButton->setPosition(ui::left(optionsButton, 10.0f));

        auto groupToggle = ui::togglerBase([this] (Toggler* toggler, bool toggled) {
            if (toggled) {
                this->setType(trigger::InputType::Group, toggler);
            }
        })
            .id("group-type-toggler"_spr)
            .toggle(true)
            .scaleToFit(TOGGLER_SIZE);
        fields->typeToggles.push_back(groupToggle);

        auto itemToggle = ui::togglerBase([this] (Toggler* toggler, bool toggled) {
            if (toggled) {
                this->setType(trigger::InputType::Item, toggler);
            }
        })
            .id("item-type-toggler"_spr)
            .scaleToFit(TOGGLER_SIZE);
        fields->typeToggles.push_back(itemToggle);

        auto blockToggle = ui::togglerBase([this] (Toggler* toggler, bool toggled) {
            if (toggled) {
                this->setType(trigger::InputType::Collision, toggler);
            }
        })
            .id("block-type-toggler"_spr)
            .scaleToFit(TOGGLER_SIZE);
        fields->typeToggles.push_back(blockToggle);

        ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(LABEL_GAP)
            .autoScale(false)
            .crossAlignment(AxisAlignment::End)
            .crossOverflow()
        )
            .id("type-menu"_spr)
            .width(TOGGLER_SIZE + LABEL_GAP + LABEL_BOX.width)
            .anchor(Anchor::BottomRight)
            .pos(ui::bottomRight(m_background, -PADDING / 2))
            .children(
                groupToggle,
                ui::label("Group", Font::Default)
                    .id("group-type-label"_spr)
                    .fitBox(LABEL_BOX, 0.35f)
                    .layoutBreakLine(),
                itemToggle,
                ui::label("Item", Font::Default)
                    .id("item-type-label"_spr)
                    .fitBox(LABEL_BOX, 0.35f)
                    .layoutBreakLine(),
                blockToggle,
                ui::label("Block", Font::Default)
                    .id("block-type-label"_spr)
                    .fitBox(LABEL_BOX, 0.35f)
            )
            .parent(m_mainLayer);

        fields->findTargetToggle = ui::togglerBase([this] (auto, bool toggled) {
            this->updateLabel();

            if (BetterFindObject::liveUpdateSearch) {
                this->updateSearch();
            }
        })
            .id("find-target-toggler"_spr)
            .scaleToFit(TOGGLER_SIZE);

        auto findButton = *ui::button(
            ui::buttonBG("Find")
                .padding(Padding::symmetric(8.0f, 4.0f)),
            [this] (auto) {
                this->updateSearch();
            }
        )
            .id("find-button"_spr)
            .anchor(Anchor::Bottom)
            .scaleHeightToFit(20.0f)
            .pos(ui::bottom(m_background, -PADDING / 2))
            .parent(m_mainLayer);

        auto togglesMenu = *ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .gap(LABEL_GAP)
            .autoScale(false)
            .crossAlignment(AxisAlignment::Start)
            .crossOverflow()
        )
            .id("toggles-menu"_spr)
            .width(TOGGLER_SIZE + LABEL_GAP + LABEL_BOX.width)
            .anchor(Anchor::BottomLeft)
            .pos(ui::bottomLeft(m_background, -PADDING / 2))
            .children(
                ui::togglerBase([this] (auto, bool toggled) {
                    GameManager::get()->setGameVariable(GameVar::FindObjectApplyFilters, toggled);

                    if (BetterFindObject::liveUpdateSearch) {
                        this->updateSearch();
                    }
                })
                    .id("apply-filters-toggle"_spr)
                    .scaleToFit(TOGGLER_SIZE)
                    .toggle(GameManager::get()->getGameVariable(GameVar::FindObjectApplyFilters)),
                ui::label("Apply\nFilters", Font::Default)
                    .id("apply-filters-label"_spr)
                    .fitBox(LABEL_BOX, 1.0f)
                    .layoutBreakLine(),
                fields->findTargetToggle,
                ui::label("Find\nTarget", Font::Default)
                    .id("find-target-label"_spr)
                    .fitBox(LABEL_BOX, 1.0f)
                    .layoutBreakLine()
            )
            .parent(m_mainLayer);

        auto deselectAllButtonSprite = *ui::buttonBG("Deselect", Font::Gold, "GJ_button_04.png")
            .absoluteSize(ui::w(togglesMenu), TOGGLER_SIZE)
            .padding(Padding::symmetric(8.0f, 4.0f));
            deselectAllButtonSprite->getBG()->setScaleMultiplier(findButton->getDisplayNode()->getScale());

        *ui::button(
            deselectAllButtonSprite,
            [] (auto) {
                selection::clear(true);
                editor::update();
            }
        )
            .id("deselect-all-button"_spr)
            .parent(togglesMenu);

        this->updateLabel();

        this->addEventListener(ObjectsSelectedEvent(), [this] (auto) {
            this->updateLabel();
        });
        this->addEventListener(ObjectsDeselectedEvent(), [this] (auto) {
            this->updateLabel();
        });
    }

    void FindObjectPopup::onFieldEnter() {
        if (!BetterFindObject::enabled()) {
            return GD::FindObjectPopup::onFieldEnter();
        }

        this->onFindStep();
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





    void Feature::onToggled(bool) {
        if (auto popup = CCDirector::get()->getRunningScene()->getChildByType<GD::FindObjectPopup>()) {
            popup->onClose(nullptr);
        }
    }
    void Feature::onSettingChanged(std::string, GenericSetting*) {
        if (!BetterFindObject::enabled()) {
            return;
        }

        if (auto popup = static_cast<BetterFindObject::FindObjectPopup*>(CCDirector::get()->getRunningScene()->getChildByType<GD::FindObjectPopup>())) {
            popup->updateSearch();
        }
    }
}