#pragma once

#include "generic_type.h"

namespace schema::detail {

template <typename T> void GenericType<T>::consume(GenericType&& type) {
    *this = std::move(type);
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto GenericType<T>::to_out() -> SchemaResult<out_type> {
    return std::move(m_data);
}

} // namespace schema::detail