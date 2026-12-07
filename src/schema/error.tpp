#pragma once

#include "error.h"

#include "util/common_types/overloads.h"

#include <ranges>

namespace schema {

template <typename T>
constexpr auto err(T&& value, Trace trace, std::source_location location)
    -> std::unexpected<SchemaError> {
    return ::err(ErrorInfo{std::forward<T>(value), {std::move(trace)}},
                 location);
}

template <typename T, typename U>
constexpr auto with_trace(Result<T, Error<U>>&& result, Trace trace)
    -> SchemaResult<T> {
    auto taken = std::move(result);
    if (taken.has_value()) {
        return std::move(taken).value();
    }

    auto data = std::move(taken.error().get());
    auto bt = std::move(taken.error().get_bt());
    return std::unexpected(SchemaError(
        ErrorInfo{std::move(data), {std::move(trace)}}, std::move(bt)));
}

template <typename T>
constexpr auto with_trace(SchemaResult<T>&& result, Trace trace)
    -> SchemaResult<T> {
    auto taken = std::move(result);
    if (!taken.has_value()) {
        taken.error().get().m_bt.emplace_back(std::move(trace));
    }
    return taken;
}

} // namespace schema

constexpr auto
std::formatter<schema::ErrorInfo>::parse(std::format_parse_context& ctx) {
    return ctx.begin();
}

constexpr auto
std::formatter<schema::ErrorInfo>::format(const schema::ErrorInfo& error_info,
                                          std::format_context& ctx) {
    using namespace schema;

    auto out = ctx.out();

    for (const auto& t : std::ranges::reverse_view(error_info.m_bt)) {
        // clang-format off
        std::visit(overloads{
            [](const auto&) {},
            [&](const GenericTypeTrace&) {},
            [&](const OptionalTrace&) {},
            [&](const ArrayTrace& t)     { out = std::format_to(out, "[{}]", t.m_index); },
            [&](const DictTrace& t)      { out = std::format_to(out, ".{}", t.m_key);},
            [&](const ObjectTrace& t)    { out = std::format_to(out, ".{}", t.m_key);},
        }, t);
        // clang-format on
    }

    if (!error_info.m_bt.empty()) {
        out = std::format_to(out, ": ");
    }

    return std::format_to(out, "{}", error_info.m_msg);
}