#pragma once

#include "cmd_args.h"

#include "util/cmd/arg_parser.h"

namespace schema {

template <typename T>
auto Loader<util::cmd::Args>::load(const util::cmd::Args& args)
    -> Result<Type<T>> {
    static auto flag_map = Helper<T>::create_flag_map();

    Type<T> result{};

    for (const auto& a : args.get()) {
        const auto& arg = a.first;
        const auto& val = a.second;

        if (!val) {
            continue;
        }

        auto mit = flag_map.find(arg);
        if (mit == flag_map.end()) {
            continue;
        }

        HUH(mit->second(result, *val));
    }

    return result;
}

template <typename T>
auto Loader<util::cmd::Args>::Helper<T>::create_flag_map() {
    static constexpr auto arr = std::define_static_array(create_flag_array());

    std::map<std::string_view, setter_fn> flag_map;
    template for (constexpr auto p : arr) { flag_map.insert(p); }

    return flag_map;
}

template <typename T>
consteval auto Loader<util::cmd::Args>::Helper<T>::create_flag_array() {
    using pair_type = std::pair<const char*, setter_fn>;
    std::vector<pair_type> pairs;

    ::schema::Type<T>::for_each_leaf([&]<auto... Path>() {
        constexpr auto last_mem = Path...[sizeof...(Path) - 1];

        // pair arg 1: cmd flag string
        const char* flag = std::define_static_string(
            "--" + std::string{std::meta::identifier_of(last_mem)});

        // pair arg 2: setter fn pointer
        constexpr auto s_fn = &field_setter<Path...>;

        pairs.emplace_back(flag, s_fn);
    });

    return pairs;
}

template <typename T>
template <std::meta::info... Path>
Result<>
Loader<util::cmd::Args>::Helper<T>::field_setter(Type<T>& type,
                                                 std::string_view value) {
    auto& field = type.template walk<Path...>();
    using field_type = typename std::remove_cvref_t<decltype(field)>;

    field = HUH(util::cmd::arg_parser<field_type>::parse(std::string{value}));

    return ok();
}

} // namespace schema

template <typename T>
    requires(!schema::Type<T>::is_object_v)
inline Result<schema::Type<T>>
util::cmd::arg_parser<schema::Type<T>>::parse(const std::string& value) {
    return schema::Type<T>{HUH(arg_parser<T>::parse(value))};
}

template <typename T>
inline Result<schema::Type<std::optional<T>>>
util::cmd::arg_parser<schema::Type<std::optional<T>>>::parse(
    const std::string& value) {
    schema::Type<std::optional<T>> parsed;
    parsed.m_data = HUH(arg_parser<schema::Type<T>>::parse(value));
    return parsed;
}

template <typename T>
inline Result<schema::Type<std::vector<T>>>
util::cmd::arg_parser<schema::Type<std::vector<T>>>::parse(
    const std::string& value) {
    return err("cannot specify array via command line argument");
}

template <typename T>
inline Result<schema::Type<std::map<std::string, T>>>
util::cmd::arg_parser<schema::Type<std::map<std::string, T>>>::parse(
    const std::string& value) {
    return err("cannot specify dict via command line argument");
}