#pragma once

#include "result.h"

#include <utility>

template <typename T>
    requires(!detail::is_result_v<std::remove_cvref_t<T>>)
constexpr std::unexpected<Error<std::decay_t<T>>>
err(T&& value, std::source_location location) {
    return std::unexpected(
        Error<std::decay_t<T>>(std::forward<T>(value), location));
}

template <typename T, typename U>
constexpr std::unexpected<Error<U>> err(Result<T, Error<U>>&& result,
                                        std::source_location location) {
    auto taken = std::move(result);
    taken.error().get_bt().push_back(location);
    return std::unexpected(std::move(taken).error());
}

constexpr None ok() { return None{}; }
