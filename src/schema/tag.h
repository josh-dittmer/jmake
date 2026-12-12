#pragma once

#include <meta>

namespace schema {

template <typename F> struct Rt {
    explicit consteval Rt(F fn) : m_fn(fn) {}

    F m_fn;
};

template <std::meta::info R, typename... Context>
extern constexpr auto tag_from_annotation(const std::tuple<Context...>& ctx);

template <std::meta::info R, typename T, typename... Context>
extern constexpr std::optional<T> get_tag(const std::tuple<Context...>& ctx);

template <std::meta::info R, typename T, typename... Context>
extern constexpr bool has_tag(const std::tuple<Context...>& ctx);

} // namespace schema

#include "tag.tpp"