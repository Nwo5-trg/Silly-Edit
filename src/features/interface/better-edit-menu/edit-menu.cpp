#include <alphalaneous.editortab_api/API.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;
using namespace alpha::prelude;

namespace BetterEditMenu {
    bool EditMenu::init() {
        if (!CCNode::init()) {
            return false;
        }

        Setup(this)
            .layout(ui::anchor())
            .anchor(Anchor::Center);

        m_buttonsScroll = Setup(AdvancedScrollLayer::create(CCSizeZero))
            .id("buttons-scroll"_spr);
        m_buttonsScroll->getContentLayer()->setLayout(ui::row()
            .alignment(AxisAlignment::Start)
            .autoScale(false)
            .gap(2.5f)
            .grow()
            .cross(false)
            .ignoreInvisible(false)
            // so the scaling animation doesnt get clipped
            .padding({5.0f, 5.0f, 5.0f, 5.0f})
        );
                
        m_buttonsScroll->setKeyboardEnabled(false);
        m_buttonsScroll->setOvershoot(BUTTONS_SCROLL_OVERSHOOT);
        m_buttonsScroll->setVerticalScroll(false);
        m_buttonsScroll->setHorizontalScroll(true);

        this->addEventListener(AdvancedScrollLayer::ScrollEvent(m_buttonsScroll), [this] (auto, auto) {
            this->updateArrowButtons();
        });

        m_leftArrow = ui::buttonFrame(resources::frame::BLUE_ARROW, [this] (auto) {
            m_buttonsScroll->setScrollX(m_buttonsScroll->getScrollPoint().x - ui::w(m_buttonsScroll), true);

            this->updateArrowButtons();
        })
            .id("previous-button"_spr)
            .scaleToFit(BUTTONS_SCROLL_ARROW_SIZE);

        m_rightArrow = ui::buttonFrame(resources::frame::BLUE_ARROW, [this] (auto) {
            m_buttonsScroll->setScrollX(m_buttonsScroll->getScrollPoint().x + ui::w(m_buttonsScroll), true);

            this->updateArrowButtons();
        })
            .id("next-button"_spr)
            .scaleToFit(BUTTONS_SCROLL_ARROW_SIZE)
            .flipX();

        m_buttonsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Center)
            .autoScale(false)
            .gap(BUTTONS_SCROLL_ARROW_GAP)
            .grow()
        )
            .id("buttons-menu"_spr)
            .layoutAnchor(Anchor::Bottom).layoutAnchorOffsetY(EDGE_PADDING / 2)
            .children(
                m_leftArrow,
                m_buttonsScroll,
                m_rightArrow
            )
            .parent(this);

        m_moveShortcutsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .crossAlignment(AxisAlignment::End)
            .gap(MOVE_SHORTCUT_GAP)
            .autoScale(false)
        )
            .id("move-shortcuts-menu"_spr)
            .size(MOVE_SHORTCUT_SIZE * 3 + MOVE_SHORTCUT_GAP * 2, MOVE_SHORTCUT_SIZE * 2 + MOVE_SHORTCUT_GAP);

        const auto moveInputDefaultString = misc::formatFloat(BetterEditMenu::moveInputDefault.get());

        m_moveAmountInput = ui::input(MOVE_AMOUNT_INPUT_SIZE, moveInputDefaultString)
            .id("move-amount-input"_spr)
            .filter("1234567890.")
            .string(moveInputDefaultString)
            .fontScale(0.45f);

        m_moveMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .reverse()
            .autoScale(false)
            .grow()
            .crossOverflow(false)
        )
            .id("move-menu"_spr)
            .height(MAIN_MENU_HEIGHT)
            .layoutAnchor(Anchor::TopRight).layoutAnchorOffset(-EDGE_PADDING / 2, -EDGE_PADDING / 2)
            .children(
                m_moveShortcutsMenu,
                ui::menu(ui::row()
                    .alignment(AxisAlignment::Start)
                    .crossAlignment(AxisAlignment::End)
                    .gap(MOVE_INPUT_MENU_GAP)
                    .autoScale(false)
                )
                    .id("move-input-menu"_spr)
                    .size(MOVE_AMOUNT_INPUT_SIZE.width, MOVE_INPUT_EXTRA_SIZE * 2 + MOVE_INPUT_MENU_GAP)
                    .children(
                        m_moveAmountInput,
                        ui::circleButtonFrame(resources::frame::HORIZONTAL_ARROWS, [this] (auto) {
                            editor::ui()->transformObjectCall(EditCommand::FlipX);
                            editor::update();
                        })
                            .scaleToFit(MOVE_INPUT_EXTRA_SIZE),
                        ui::circleButtonFrame(resources::frame::VERTICAL_ARROWS, [this] (auto) {
                            editor::ui()->transformObjectCall(EditCommand::FlipX);
                            editor::update();
                        })
                            .scaleToFit(MOVE_INPUT_EXTRA_SIZE)
                    ),
                ui::menu(ui::column()
                    .alignment(AxisAlignment::Center)
                    .crossAlignment(AxisAlignment::Start)
                    .gap(MOVE_BUTTON_GAP)
                    .autoScale(false)
                )
                    .id("move-buttons-menu"_spr)
                    .size(MOVE_BUTTON_SIZE * 3 + MOVE_BUTTON_GAP * 2, MOVE_BUTTON_SIZE * 2 + MOVE_BUTTON_GAP)
                    .children(
                        // this ordering doesnt have any logic behind it icl its js wat works after a bit of trial and error
                        ui::button(EditorButtonSprite::createWithSprite("direction-5.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_moveAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::moveBy(selection::get(), {res.unwrap(), 0.0f}, true);
                            editor::update();
                        })
                            .scaleToFit(MOVE_BUTTON_SIZE)
                            .layoutBreakLine(),
                        ui::button(EditorButtonSprite::createWithSprite("direction-7.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_moveAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::moveBy(selection::get(), {0.0f, -res.unwrap()}, true);
                            editor::update();
                        })
                            .scaleToFit(MOVE_BUTTON_SIZE),
                        ui::button(EditorButtonSprite::createWithSprite("direction-1.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_moveAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::moveBy(selection::get(), {0.0f, res.unwrap()}, true);
                            editor::update();
                        })
                            .scaleToFit(MOVE_BUTTON_SIZE)
                            .layoutBreakLine(),
                        ui::button(EditorButtonSprite::createWithSprite("direction-3.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_moveAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::moveBy(selection::get(), {-res.unwrap(), 0.0f}, true);
                            editor::update();
                        })
                            .scaleToFit(MOVE_BUTTON_SIZE)
                    )
            )
            .parent(this);

        const auto rotationInputDefaultString = misc::formatFloat(BetterEditMenu::rotationInputDefault.get());

        m_rotationAmountInput = ui::input(ROTATION_INPUT_SIZE, rotationInputDefaultString)
            .id("rotation-amount-input"_spr)
            .filter("1234567890.")
            .string(rotationInputDefaultString)
            .fontScale(0.45f);

        m_rotationLock = ui::togglerFrame("warpLockOffBtn_001.png", "warpLockOnBtn_001.png")
            .id("rotation-lock-toggle"_spr)
            .scaleToFit(ROTATION_LOCK_SIZE);

        m_rotationShortcutsMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .crossAlignment(AxisAlignment::End)
            .gap(ROTATION_SHORTCUT_GAP)
            .autoScale(false)
        )
            .id("move-input-menu"_spr)
            .size(ROTATION_INPUT_SIZE.width + ROTATION_SHORTCUT_GAP + ROTATION_SHORTCUT_SIZE, ROTATION_SHORTCUT_SIZE * 2 + ROTATION_SHORTCUT_GAP)
            .children(
                m_rotationLock,
                m_rotationAmountInput
            );


        m_rotationMenu = ui::menu(ui::row()
            .alignment(AxisAlignment::Start)
            .autoScale(false)
            .grow()
            .crossOverflow(false)
        )
            .id("rotation-menu"_spr)
            .height(MAIN_MENU_HEIGHT)
            .layoutAnchor(Anchor::TopLeft).layoutAnchorOffset(EDGE_PADDING / 2, -EDGE_PADDING / 2)
            .children(
                m_rotationShortcutsMenu,
                ui::menu(ui::row()
                    .alignment(AxisAlignment::Start)
                    .gap(ROTATION_BUTTON_GAP)
                    .autoScale(false)
                    .grow()
                )
                    .id("rotation-buttons-menu"_spr)
                    .children(
                        ui::button(EditorButtonSprite::createWithSprite("rotate-ccw.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_rotationAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::rotateBy(selection::get(), -res.unwrap(), true, std::nullopt, !m_rotationLock->isToggled());
                            editor::update();
                        })
                            .scaleToFit(ROTATION_BUTTON_SIZE),
                        ui::button(EditorButtonSprite::createWithSprite("rotate-cw.png"_spr, 0.85f, EditorBaseColor::Green), [this] (auto) {
                            const auto res = utils::numFromString<float>(m_rotationAmountInput->getString());

                            if (res.isErr() || selection::empty()) {
                                return;
                            }

                            object::rotateBy(selection::get(), res.unwrap(), true, std::nullopt, !m_rotationLock->isToggled());
                            editor::update();
                        })
                            .scaleToFit(ROTATION_BUTTON_SIZE)
                    )
            )
            .parent(this);

        this->createMoveShortcuts();
        this->createRotationShortcuts();
        this->position();

        return true;
    }

    void EditMenu::updateArrowButtons() {
        const auto scrollX = m_buttonsScroll->getScrollPoint().x;

        m_leftArrow->setColor(Col::White);
        m_leftArrow->setEnabled(true);
        m_rightArrow->setColor(Col::White);
        m_rightArrow->setEnabled(true);

        if (scrollX < 5.0f) {
            m_leftArrow->setColor(Col::Gray);
            m_leftArrow->setEnabled(false);
        }
        if (scrollX > (m_buttonsScroll->getHorizontalMax() - 5.0f)) {
            m_rightArrow->setColor(Col::Gray);
            m_rightArrow->setEnabled(false);
        }

        const auto hide = !m_rightArrow->isEnabled() && !m_leftArrow->isEnabled();
        m_leftArrow->setVisible(!BetterEditMenu::hideArrowsIfUnused || !hide);
        m_rightArrow->setVisible(!BetterEditMenu::hideArrowsIfUnused || !hide);
    }

    void EditMenu::createMoveShortcuts() {
        m_moveShortcutsMenu->removeAllChildrenWithCleanup(true);

        auto createButton = [this] (std::string_view str) {
            auto split = string::splitView(str, ";");
            float value = 0.0f;
            std::string text;

            if (!split.empty()) {
                value = utils::numFromString<float>(split.front()).unwrapOrDefault();

                if (split.size() > 1) {
                    text = split.back();
                }
                else {
                    text = split.front();
                }
            }

            m_moveShortcutsMenu->addChild(
                ui::circleButton(ui::label(text, Font::Default), [this, str = misc::formatFloat(value)] (auto) {
                    m_moveAmountInput->setString(str);
                })
                    .scaleToFit(MOVE_SHORTCUT_SIZE)
            );
        };

        createButton(BetterEditMenu::moveShortcut1.get());
        createButton(BetterEditMenu::moveShortcut2.get());
        createButton(BetterEditMenu::moveShortcut3.get());
        createButton(BetterEditMenu::moveShortcut4.get());
        createButton(BetterEditMenu::moveShortcut5.get());
        createButton(BetterEditMenu::moveShortcut6.get());

        m_moveShortcutsMenu->updateLayout();
        m_moveMenu->updateLayout();
    }
    void EditMenu::createRotationShortcuts() {
        // this entire loop could js be avoided if i wouldnt compine the shortcuts menu with the input but im lazy !
        for (auto node : m_rotationShortcutsMenu->getChildrenExt().toVector()) {
            if (typeinfo_cast<CCMenuItemSpriteExtra*>(node)) {
                node->removeMeAndCleanup();
            }
        }

        auto createButton = [this] (std::string_view str) {
            auto split = string::splitView(str, ";");
            float value = 0.0f;
            std::string text;

            if (!split.empty()) {
                value = utils::numFromString<float>(split.front()).unwrapOrDefault();

                if (split.size() > 1) {
                    text = split.back();
                }
                else {
                    text = split.front();
                }
            }

            m_rotationShortcutsMenu->addChild(
                ui::circleButton(ui::label(text, Font::Default), [this, str = misc::formatFloat(value)] (auto) {
                    m_rotationAmountInput->setString(str);
                })
                    .scaleToFit(ROTATION_SHORTCUT_SIZE)
            );
        };

        createButton(BetterEditMenu::rotateShortcut1.get());
        createButton(BetterEditMenu::rotateShortcut2.get());
        createButton(BetterEditMenu::rotateShortcut3.get());

        m_rotationShortcutsMenu->updateLayout();
        m_rotationMenu->updateLayout();
    }

    void EditMenu::createButtons(CCArray* buttonArray) {
        m_buttonsScroll->removeAllChildrenWithCleanup(true);

        for (auto node : CCArrayExt(buttonArray)) {
            auto button = typeinfo_cast<CCMenuItemSpriteExtra*>(node);

            if (!button) {
                continue;
            }

            Setup(Button::createWithNode(MirrorNode::create(button), [sender = button, target = button->m_pListener, selector = button->m_pfnSelector] (auto) {
                std::invoke(selector, target, sender);
            }))
                .tag(button->getTag())
                .scale(BUTTONS_SCROLL_BUTTON_SCALE)
                .parent(m_buttonsScroll);
        }

        m_buttonsScroll->getContentLayer()->updateLayout();
        this->position();
        this->updateArrowButtons();
    }

    void EditMenu::position() {
        auto bg = editor::ui()->getChildByID("background-sprite");
        auto leftLine = editor::ui()->getChildByID("spacer-line-left");
        auto rightLine = editor::ui()->getChildByID("spacer-line-right");

        if (!bg || !leftLine || !rightLine) {
            return;
        }

        const auto scale = bg->getScaleY();

        static_cast<AxisLayout*>(m_moveMenu->getLayout())->setGap(BetterEditMenu::menuGap);
        Setup(m_moveMenu)
            .scale(scale)
            .updateLayout();

        static_cast<AxisLayout*>(m_rotationMenu->getLayout())->setGap(BetterEditMenu::menuGap);
        Setup(m_rotationMenu)
            .scale(scale)
            .updateLayout();

        Setup(this)
            .size(
                (ui::x(rightLine) - ui::sw(rightLine) / 2) - (ui::x(leftLine) + ui::sw(leftLine) / 2),
                ui::sh(bg)
            )
            .pos((ui::pos(leftLine) + ui::pos(rightLine)) / 2);

        Setup(m_buttonsScroll)
            .size((std::min(ui::w(m_buttonsScroll->getContentLayer()), (ui::w(this) * BUTTONS_SCROLL_MAX_WIDTH_PERCENT) / scale)), ui::h(m_buttonsScroll->getContentLayer()))
            .updateLayout();

        Setup(m_buttonsMenu)
            .scale(scale)
            .updateLayout();

        this->updateLayout();
        this->updateArrowButtons();
    }

    // i was getting a weird bug where it would just show whenever i paused the game no matter what tab i was on so wtv, its dumb but it works
    void EditMenu::setVisible(bool visible) {
        CCNode::setVisible(visible && alpha::editor_tabs::getCurrentTabID() == "edit");
    }

    EditMenu* EditMenu::create() {
        auto ret = new EditMenu;

        if (!ret->init()) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}