#pragma once

#include "rule.h"

#include "util/meta/annotation.h"

namespace schema {

template <std::meta::info R, typename T, typename... Context>
Result<> rules_satisfied(const T& data, const std::tuple<Context...>& ctx) {
    template for (constexpr auto ann : util::meta::ann_arr(R)) {
        auto tag = tag_from_annotation<R>(ctx);

        constexpr bool is_rule = requires(decltype(tag) t) {
            { t.rule(data) } -> std::same_as<Result<>>;
        };

        if constexpr (is_rule) {
            HUH(tag.rule(data));
        }
    }

    return ok();
}

} // namespace schema
