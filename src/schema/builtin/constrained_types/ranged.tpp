#pragma once

#include "ranged.h"

namespace schema {

template <std::totally_ordered T, T min, T max>
auto Ranged<T, min, max>::create(T val) -> Result<Ranged> {
    if (val < min || val > max) {
        return ::err("out of range");
    }

    return Ranged{val};
}

} // namespace schema

template <std::totally_ordered T, T min, T max>
template <auto Opts>
void glz::from<glz::JSON, std::optional<::schema::Ranged<T, min, max>>>::op(
    std::optional<::schema::Ranged<T, min, max>>& value,
    glz::is_context auto&& ctx, auto&& it, auto&& end) {
    T in{};
    glz::parse<glz::JSON>::template op<Opts>(in, ctx, it, end);
    if (bool(ctx.error)) {
        return;
    }

    auto res = ::schema::Ranged<T, min, max>::create(in);
    if (!res) {
        ctx.error = glz::error_code::constraint_violated;
        return;
    }

    value = std::move(*res);
}

template <std::totally_ordered T, T min, T max>
Result<schema::Ranged<T, min, max>>
util::cmd::arg_parser<schema::Ranged<T, min, max>>::parse(
    const std::string& value) {
    using ranged_type = schema::Ranged<T, min, max>;

    auto val = HUH(arg_parser<T>::parse(value));
    return HUH(ranged_type::create(val));
}

template <std::totally_ordered T, T min, T max>
constexpr auto std::formatter<schema::Ranged<T, min, max>>::parse(
    std::format_parse_context& ctx) {
    return ctx.begin();
}

template <std::totally_ordered T, T min, T max>
auto std::formatter<schema::Ranged<T, min, max>>::format(
    const schema::Ranged<T, min, max>& value, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "{}", value.get());
}