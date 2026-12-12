#pragma once

#include "tag.h"

#include "util/meta/annotation.h"

#include <utility>

namespace schema {

template <std::meta::info R, typename... Context>
constexpr auto tag_from_annotation(const std::tuple<Context...>& ctx) {
    constexpr auto at_info = std::meta::type_of(R);
    constexpr auto tag_val = std::meta::extract<typename[:at_info:]>(R);

    if constexpr (std::meta::has_template_arguments(at_info) &&
                  std::meta::template_of(at_info) == ^^Rt) {
        constexpr bool invocable =
            requires { tag_val.m_fn(std::declval<const Context&>()...); };

        if constexpr (invocable) {
            return std::apply(
                [&](const Context&... args) { return tag_val.m_fn(args...); },
                ctx);
        } else {
            return tag_val;
        }
    }

    else {
        return tag_val;
    }
}

template <std::meta::info R, typename T, typename... Context>
constexpr std::optional<T> get_tag(const std::tuple<Context...>& ctx) {
    std::optional<T> tag_res{};

    template for (constexpr auto ann : util::meta::ann_arr(R)) {
        auto tag_val = tag_from_annotation<ann>(ctx);

        if constexpr (std::same_as<T, decltype(tag_val)>) {
            tag_res = tag_val;
        }
    }

    return tag_res;
}

template <std::meta::info R, typename T, typename... Context>
constexpr bool has_tag(const std::tuple<Context...>& ctx) {
    return get_tag<R, T>(ctx).has_value();
}

} // namespace schema