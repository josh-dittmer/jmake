#pragma once

#include "type.h"

#include <map>
#include <meta>

namespace schema {

template <typename T> struct Type<std::map<std::string, T>> {
  public:
    using in_type = std::map<std::string, Type<T>>;
    using out_type = std::map<std::string, T>;

    static constexpr bool is_object_v = false;

    void consume(Type type);

    template <std::meta::info R, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    in_type m_data;
};

} // namespace schema

#include "dict.tpp"