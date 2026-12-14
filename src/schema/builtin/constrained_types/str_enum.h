#pragma once

#include "schema/error.h"
#include "schema/type.h"

namespace schema {

template <typename E> class StrEnum {};

template <typename E> struct Type<StrEnum<E>> {
  public:
    using in_type = Type<std::string>;
    using out_type = E;

    static constexpr bool is_object_v = false;

    void consume(Type type);

    template <std::meta::info R, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    in_type m_data;
};

} // namespace schema

#include "str_enum.tpp"