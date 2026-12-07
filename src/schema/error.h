#pragma once

#include "util/common_types/result/result.h"

#include <string>
#include <variant>
#include <vector>

namespace schema {

struct GenericTypeTrace {};

struct OptionalTrace {};

struct ArrayTrace {
    std::size_t m_index;
};

struct DictTrace {
    std::string m_key;
};

struct ObjectTrace {
    std::string m_name;
    std::string m_key;
};

// clang-format off
using Trace = std::variant<
    GenericTypeTrace,
    OptionalTrace,
    ArrayTrace,
    DictTrace,
    ObjectTrace
>;
// clang-format on

struct ErrorInfo {
    std::string m_msg;
    std::vector<Trace> m_bt;
};

using SchemaError = Error<ErrorInfo>;

template <typename T = None> using SchemaResult = Result<T, SchemaError>;

template <typename T>
extern constexpr auto
err(T&& value, Trace trace,
    std::source_location location = std::source_location::current())
    -> std::unexpected<SchemaError>;

template <typename T, typename U>
extern constexpr auto with_trace(Result<T, Error<U>>&& result, Trace trace)
    -> SchemaResult<T>;

template <typename T>
extern constexpr auto with_trace(SchemaResult<T>&& result, Trace trace)
    -> SchemaResult<T>;

} // namespace schema

// formatter for schema error
template <> struct std::formatter<schema::ErrorInfo> {
    static constexpr auto parse(std::format_parse_context& ctx);

    static constexpr auto format(const schema::ErrorInfo& error_info,
                                 std::format_context& ctx);
};

#include "error.tpp"