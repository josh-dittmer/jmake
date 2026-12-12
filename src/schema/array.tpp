#pragma once

#include "array.h"

#include "rule.h"

#include <ranges>

namespace schema {

template <typename T> void Type<std::vector<T>>::consume(Type type) {
    m_data.append_range(std::views::as_rvalue(type.m_data));
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto Type<std::vector<T>>::to_out(out_type& ref, const std::tuple<Ctx...>& ctx)
    -> SchemaResult<> {
    ref.reserve(m_data.size());

    for (std::size_t i = 0; i < m_data.size(); i++) {
        // temp container for converted data
        T out{};

        // recursively convert to out
        HUH(with_trace(m_data[i].template to_out<R>(out, ctx), ArrayTrace{i}));

        // move in data
        ref.emplace_back(std::move(out));
    }

    return ok();
}

} // namespace schema