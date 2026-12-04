#pragma once

#include "error.h"

#include <meta>

namespace schema {

template <typename T> struct Type;

/*template <typename T, std::meta::info R, typename... Ctx>
concept validatable = requires(const std::tuple<Ctx...>& ctx, const T& data) {
    { T::template validate<R>(ctx, data) } -> std::same_as<SchemaResult<>>;
};

template <typename T>
concept combinable = requires(T::out_type& base, const T::out_type& in) {
    { T::combine(base, in) } -> std::same_as<void>;
};

template <typename T>
concept out_convertible = requires(T::in_type&& in) {
    { T::to_out(in) } -> std::same_as<SchemaResult<T>>;
};*/

} // namespace schema