#pragma once

#include "error.h"
#include "type.h"

#include <meta>

namespace schema {

namespace detail {

template <typename T> struct GenericType {
  public:
    using in_type = std::optional<T>;
    using out_type = T;

    static constexpr bool is_object_v = false;

    void consume(GenericType type);

    template <std::meta::info R, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    in_type m_data;
};

} // namespace detail

template <typename T> struct Type : detail::GenericType<T> {};
template <> struct Type<std::string> : detail::GenericType<std::string> {};

} // namespace schema

#include "generic_type.tpp"
