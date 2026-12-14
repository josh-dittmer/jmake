#pragma once

#include "generic_type.h"
#include "schema/error.h"

namespace schema {

template <typename T> void GenericType<T>::consume(GenericType type) {
    // data available?
    if (!type.m_data.has_value()) {
        return;
    }

    m_data = std::move(type.m_data);
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto GenericType<T>::to_out(out_type& ref, const std::tuple<Ctx...>& ctx)
    -> SchemaResult<> {
    constexpr bool has_default = std::meta::has_default_member_initializer(R);

    if (!m_data.has_value()) {
        if constexpr (has_default) {
            return ok();
        }

        return err("missing required value", GenericTypeTrace{});
    }

    ref = std::move(*m_data);

    return ok();
}

template <typename T> auto GenericType<T>::rule() -> Result<> { return ok(); }

} // namespace schema