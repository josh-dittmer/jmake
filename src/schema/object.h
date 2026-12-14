#pragma once

#include "error.h"
#include "type.h"

#include <meta>
#include <optional>
#include <type_traits>

namespace schema {

namespace detail {

template <std::meta::info R, typename T>
extern consteval auto define_in_object_data();

template <std::meta::info R> struct Property {
    static constexpr auto member = R;
    using type = Type<typename[:std::meta::type_of(R):]>;

    type m_data;
};

} // namespace detail

template <std::meta::info R> extern constexpr auto to_out_member();

template <typename T>
    requires std::is_class_v<T>
struct Type<T> {
    struct Data;
    consteval { detail::define_in_object_data<^^Data, T>(); }

    static constexpr bool is_object_v = true;

    using in_type = Data;
    using out_type = T;

    template <typename U> static auto from(const U& source) -> Result<Type>;

    void consume(Type type);

    template <std::meta::info, typename... Ctx>
    auto to_out(out_type& ref, const std::tuple<Ctx...>& ctx) -> SchemaResult<>;

    template <std::meta::info... Path, typename F>
    static constexpr void for_each_leaf(F&& visitor);

    template <std::meta::info First, std::meta::info... Rest> auto& walk();

    in_type m_data;
};

} // namespace schema

#include "object.tpp"