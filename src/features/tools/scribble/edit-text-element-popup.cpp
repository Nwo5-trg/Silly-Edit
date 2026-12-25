#include <settings/popup.hpp>
#include "include.hpp"

using namespace geode::prelude;
using namespace nwo5::ui::prelude;

namespace Scribble {
    void EditTextElementPopup::setAlignment(cocos2d::CCPoint anchor, geode::Toggler* toggler) {
        m_anchor = anchor;
        ScribbleManager::get()->setTextAnchor(m_anchor);

        for (auto c : m_alignmentTogglers) {
            c->setToggled(false);
        }

        toggler->setToggled(true);

        if (anchor == LEFT_CENTER_ANCHOR) {
            m_input->setAlignment(geode::Label::Alignment::Left);
        }
        else if (anchor == RIGHT_CENTER_ANCHOR) {
            m_input->setAlignment(geode::Label::Alignment::Right);
        }
        else {
            m_input->setAlignment(geode::Label::Alignment::Center);
        }
    }

    bool EditTextElementPopup::init(std::optional<size_t> id, cocos2d::CCPoint position, cocos2d::CCPoint anchor, std::string text) {
        if (!Popup::init(WIDTH, HEIGHT)) {
            return false;
        }

        m_id = id;
        m_position = position;
        m_anchor = anchor;

        this->setTitle("Edit Text");

        m_input = ui::input(INPUT_SIZE, "rawr", nullptr, Font::Chat)
            .id("input"_spr)
            .filter(CommonFilter::Any)
            .layoutAnchor(Anchor::Center)
            .string(text)
            .fontScale(0.75f)
            .padding({5.0f, 5.0f})
            .focus()
            .parent(m_mainLayer);

        auto createAlignmentToggle = [this] (CCPoint anchor, ZStringView icon, ZStringView id) {
            auto toggle = *ui::toggler(
                ui::buttonBG(ui::label(icon, Font::BigFont), "GJ_button_04.png")
                    .absoluteSize(40.0f, 40.0f)
                    .padding({2.0f, 2.0f, 2.0f, 8.0f}),
                ui::buttonBG(ui::label(icon, Font::BigFont), "GJ_button_02.png")
                    .absoluteSize(40.0f, 40.0f)
                    .padding({2.0f, 2.0f, 2.0f, 8.0f}),
                [this, anchor] (auto toggler, bool) {
                    this->setAlignment(anchor, toggler);
                }
            )
                .id("{}-alignment-button"_spr, id)
                .scaleToFit(ALIGNMENT_TOGGLE_SIZE);

            m_alignmentTogglers.push_back(toggle);

            return toggle;
        };

        auto alignmentMenu = *ui::menu(ui::row()
            .alignment(geode::AxisAlignment::Start)
            .gap(ALIGNMENT_TOGGLE_GAP)
            .autoScale(false)
            .grow()
        )
            .id("alignment-menu"_spr)
            .layoutAnchor(Anchor::BottomLeft).layoutAnchorOffset(PADDING / 2, PADDING / 2)
            .children(
                createAlignmentToggle(LEFT_CENTER_ANCHOR, "[", "left"),
                createAlignmentToggle(CENTER_ANCHOR, "|", "center"),
                createAlignmentToggle(RIGHT_CENTER_ANCHOR, "]", "right")
            )
            .parent(m_mainLayer);

        if (anchor == LEFT_CENTER_ANCHOR) {
            this->setAlignment(anchor, Query(alignmentMenu).byID<Toggler>("left-alignment-button"_spr));
        }
        else if (anchor == RIGHT_CENTER_ANCHOR) {
            this->setAlignment(anchor, Query(alignmentMenu).byID<Toggler>("right-alignment-button"_spr));
        }
        else {
            this->setAlignment(anchor, Query(alignmentMenu).byID<Toggler>("center-alignment-button"_spr));
        }

        m_closeBtn->setVisible(false);

        ui::button(
            ui::buttonBG("OK")
                .padding(Padding::symmetric(8.0f, 4.0f)),
            [this] (auto) {
                m_closeBtn->activate();
            }
        )
            .id("close-button-but-cool"_spr)
            .layoutAnchor(geode::Anchor::Bottom).layoutAnchorOffsetY(PADDING / 2)
            .scaleHeightToFit(ALIGNMENT_TOGGLE_SIZE)
            .parent(m_mainLayer);

        return true;
    }

    EditTextElementPopup* EditTextElementPopup::create(size_t id, cocos2d::CCPoint anchor, std::string text) {
        auto ret = new EditTextElementPopup;

        if (!ret->init(id, {}, anchor, text)) {
            delete ret;

            return ret;
        }

        ret->autorelease();

        return ret;
    }
    EditTextElementPopup* EditTextElementPopup::create(cocos2d::CCPoint position) {
        auto ret = new EditTextElementPopup;

        if (!ret->init(std::nullopt, position, ScribbleManager::get()->getTextAnchor(), "")) {
            delete ret;

            return ret;
        }

        ret->autorelease();

        return ret;
    }

    void EditTextElementPopup::onClose(cocos2d::CCObject* sender) {
        Popup::onClose(sender);

        const auto string = m_input->getString().empty() ? "rawr" : m_input->getString();

        if (m_id.has_value()) {
            ScribbleManager::get()->commitEditText(m_id.value(), m_anchor, string);
        }
        else {
            ScribbleManager::get()->commitText(m_position, m_anchor, string);
        }
    }
}