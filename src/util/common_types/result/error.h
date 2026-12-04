#pragma once

#include <concepts>
#include <format>
#include <source_location>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace detail {

using ErrorBacktrace = std::vector<std::source_location>;

template <typename T> inline constexpr bool is_error_v = false;

} // namespace detail

template <typename T = std::string> class Error {
  public:
    template <typename V>
        requires std::constructible_from<T, V&&> &&
                     (!detail::is_error_v<std::remove_cvref_t<V>>)
    explicit constexpr Error(
        V&& data, std::source_location loc = std::source_location::current())
        : m_data(std::forward<V>(data)), m_bt{loc} {}

    template <typename V>
        requires std::constructible_from<T, V&&> &&
                     (!detail::is_error_v<std::remove_cvref_t<V>>)
    constexpr Error(V&& data, detail::ErrorBacktrace bt)
        : m_data(std::forward<V>(data)), m_bt(std::move(bt)) {}

    template <typename U>
        requires std::constructible_from<T, U&&> && (!std::same_as<T, U>)
    constexpr Error( // NOLINT(hicpp-explicit-conversions)
        Error<U>&&
            other) // NOLINT(cppcoreguidelines-rvalue-reference-param-not-moved)
        : m_data(std::move(other.get())), m_bt(std::move(other.get_bt())) {}

    constexpr T& get() & { return m_data; }
    constexpr const T& get() const& { return m_data; }
    constexpr T&& get() && { return std::move(m_data); }

    constexpr detail::ErrorBacktrace& get_bt() & { return m_bt; }
    constexpr const detail::ErrorBacktrace& get_bt() const& { return m_bt; }
    constexpr detail::ErrorBacktrace&& get_bt() && { return std::move(m_bt); }

  private:
    T m_data;
    detail::ErrorBacktrace m_bt;

    friend struct std::formatter<Error<T>>;
};

template <typename T> inline constexpr bool detail::is_error_v<Error<T>> = true;

// formatter for error
template <typename T> struct std::formatter<Error<T>> {
    constexpr auto parse(std::format_parse_context& ctx);
    constexpr auto format(const Error<T>& error,
                          std::format_context& ctx) const;

  private:
    enum class Mode : uint8_t { TRACE, FILE, MIN } m_mode = Mode::MIN;

    constexpr auto format_trace(const Error<T>& error,
                                std::format_context& ctx) const;
    constexpr auto format_file(const Error<T>& error,
                               std::format_context& ctx) const;
    constexpr auto format_min(const Error<T>& error,
                              std::format_context& ctx) const;
};

#include "error.tpp"
