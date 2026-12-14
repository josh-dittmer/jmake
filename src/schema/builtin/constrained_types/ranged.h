#pragma once

#include "schema/generic_type.h"
#include "util/cmd/arg_parser.h"

#include <glaze/glaze.hpp>

#include <concepts>
#include <format>
#include <optional>

namespace schema {

template <std::totally_ordered T, T min, T max> struct Ranged {
  public:
    static auto create(T val) -> Result<Ranged>;

    Ranged() : m_val(min) {}

    T get() const { return m_val; }

  private:
    explicit Ranged(T val) : m_val(val) {}

    T m_val;
};

template <std::totally_ordered T, T min, T max>
struct Type<Ranged<T, min, max>> : GenericType<Ranged<T, min, max>> {};

} // namespace schema

// glz parser
template <std::totally_ordered T, T min, T max>
struct glz::from<glz::JSON, std::optional<::schema::Ranged<T, min, max>>> {
    template <auto Opts>
    static void op(std::optional<::schema::Ranged<T, min, max>>& value,
                   glz::is_context auto&& ctx, auto&& it, auto&& end);
};

// cmd arg parser
template <std::totally_ordered T, T min, T max>
struct util::cmd::arg_parser<schema::Ranged<T, min, max>> {
    static Result<schema::Ranged<T, min, max>> parse(const std::string& value);
};

// formatter
template <std::totally_ordered T, T min, T max>
struct std::formatter<schema::Ranged<T, min, max>> {
    constexpr auto parse(std::format_parse_context& ctx);

    auto format(const schema::Ranged<T, min, max>& value,
                std::format_context& ctx) const;
};

#include "ranged.tpp"
