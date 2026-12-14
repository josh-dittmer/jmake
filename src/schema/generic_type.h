#pragma once

#include "error.h"
#include "type.h"

#include <meta>
#include <optional>
#include <tuple>

namespace schema {

template <typename T> struct GenericType {
  public:
    using in_type = std::optional<T>;
    using out_type = T;

    static constexpr bool is_object_v = false;

    void consume(GenericType type);

    template <std::meta::info R, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    auto rule() -> Result<>;

    in_type m_data;
};

template <typename T> struct Type : GenericType<T> {};
template <> struct Type<std::string> : GenericType<std::string> {};

} // namespace schema

#include "generic_type.tpp"
