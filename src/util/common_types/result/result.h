#pragma once

#include "error.h"
#include "util/common_types/none.h"

#include <expected>
#include <source_location>
#include <type_traits>

#define HUH(expr)                                                              \
    ({                                                                         \
        auto&& res = (expr);                                                   \
        if (!res.has_value())                                                  \
            return err(std::move(res));                                        \
        std::move(res).value();                                                \
    })

template <typename T = None, typename E = Error<>>
using Result = std::expected<T, E>;

namespace detail {

template <typename T> inline constexpr bool is_result_v = false;

template <typename T, typename E>
inline constexpr bool is_result_v<std::expected<T, E>> = true;

} // namespace detail

template <typename T>
    requires(!detail::is_result_v<std::remove_cvref_t<T>>)
extern constexpr std::unexpected<Error<std::decay_t<T>>>
err(T&& value, std::source_location location = std::source_location::current());

template <typename T, typename U>
extern constexpr std::unexpected<Error<U>>
err(Result<T, Error<U>>&& result,
    std::source_location location = std::source_location::current());

template <typename T, typename U>
constexpr std::unexpected<Error<U>>
err(Result<T, Error<U>>&,
    std::source_location = std::source_location::current()) = delete;

extern constexpr None ok();

#include "result.tpp"
