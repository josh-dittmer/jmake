#pragma once

#include "type.h"

#include <meta>
#include <vector>

namespace schema {

template <typename T> struct Type<std::vector<T>> {
  public:
    using in_type = std::vector<Type<T>>;
    using out_type = std::vector<T>;

    static constexpr bool is_object_v = false;

    void consume(Type type);

    template <std::meta::info R, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    in_type m_data;
};

} // namespace schema

#include "array.tpp"