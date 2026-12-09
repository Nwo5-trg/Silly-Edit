#include "include.hpp"

using namespace geode::prelude;

namespace CM {
    OptionsRegistry::OptionsRegistry() {
        Option::registerOptions(m_options);
    }

    std::vector<const Option*> OptionsRegistry::forObjects(CCArray* objects) const {
        auto ui = editor::ui();

        std::vector<const Option*> out;

        const auto count = objects->count();

        for (const auto& option : m_options) {
            auto condition = option.condition.type;

            if (condition == Option::Condition::Static && *option.m_enabled == "Static Only") {
                condition = Option::Condition::StaticOnly;
            }
            
            switch (option.condition.type) {
                case Option::Condition::Default: {
                    if (!count) {
                        continue;
                    }
                break; }
                case Option::Condition::DisallowMultiple: {
                    if (count != 1) {
                        continue;
                    }
                break; }
                case Option::Condition::StaticOnly: {
                    if (count) {
                        continue;
                    }
                break; }
                default: break;
            }

            if (option.condition.predicate && !option.condition.predicate()) {
                continue;
            }

            out.push_back(&option);
        }
        
        std::ranges::stable_sort(out, [] (auto a, auto b) {
            return a->m_group->get() < b->m_group->get();
        });

        return out;
    }
}