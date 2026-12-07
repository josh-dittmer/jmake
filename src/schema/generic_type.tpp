#pragma once

#include "generic_type.h"
#include "schema/error.h"

namespace schema::detail {

template <typename T> void GenericType<T>::consume(GenericType type) {
    // data available? steal if yes
    if (type.m_data.has_value()) {
        m_data = std::move(type.m_data);
    }
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto GenericType<T>::to_out(const std::tuple<Ctx...>& ctx)
    -> SchemaResult<out_type> {
    if (!m_data.has_value()) {
        return err("missing required value", GenericTypeTrace{});
    }

    return *m_data;
}

} // namespace schema::detail