#include "include.hpp"

using namespace nwo5::ui::prelude;

namespace sillyedit::utils {
    void TextDrawLayer::draw() {
        while (m_buffer.size() > m_labels.size()) {
            m_labels.push_back(
                ui::label()
                    .parent(this)
            );
        }

        while (m_labels.size() > m_buffer.size()) {
            m_labels.back()->removeMeAndCleanup();
            m_labels.pop_back();
        }

        for (auto [label, info] : std::views::zip(m_labels, m_buffer)) {
            Setup(label)
                .pos(info.position)
                .color(info.color)
                .opacity(info.opacity)
                .anchor(info.anchor)
                .scale(info.scale)
                .rotation(info.rotation);

            if (label->getText() != info.text) {
                label->setText(info.text);
            }

            if (label->getFont()->getFontFile() != info.font) {
                label->setFont(info.font);
            }
        }
    }

    void TextDrawLayer::clear() {
        m_buffer.clear();
    }

    void TextDrawLayer::drawText(cocos2d::CCPoint position, std::string text, std::string font, cocos2d::ccColor4F color, float scale, cocos2d::CCPoint anchor, float rotation) {
        m_buffer.emplace_back(
            position, color_cast<cocos2d::ccColor3B>(color), static_cast<unsigned char>(std::clamp(color.a * 255, 0.0f, 255.0f)),
            std::move(text), std::move(font), scale, anchor, rotation
        );
    }

    TextDrawLayer* TextDrawLayer::create() {
        auto ret = new TextDrawLayer;

        if (!ret->init()) {
            delete ret;

            return nullptr;
        }

        ret->autorelease();

        return ret;
    }
}