#pragma once

#include "glaze.h"

#include "util/file/io.h"

namespace schema {

namespace glz::detail {

template <auto... Args>
consteval decltype(::glz::object(Args...)) object_pack() {
    return ::glz::object(Args...);
}

template <std::meta::info R> consteval std::string key_from_member() {
    auto anns = std::meta::annotations_of_with_type(R, ^^Rename);
    if (anns.empty()) {
        return std::string{std::meta::identifier_of(R)};
    }

    auto ann = std::meta::extract<Rename>(anns[0]);
    return ann.m_str;
}

template <std::meta::info First, std::meta::info... Rest>
consteval std::string get_full_key() {
    std::string fk{key_from_member<to_out_member<First>()>()};
    ((fk += "." + key_from_member<to_out_member<Rest>()>()), ...);

    return fk;
}

} // namespace glz::detail

template <typename T>
auto Loader<glz::File>::load(const glz::File& file) -> Result<Type<T>> {
    const auto& data = HUH(util::file::read<std::string>(file.m_path.string()));

    auto json_res = ::glz::read_json<schema::Type<T>>(data);
    if (!json_res) {
        return ::err(::glz::format_error(json_res.error()));
    }

    return *json_res;
}

} // namespace schema

template <typename T>
    requires schema::Type<T>::is_object_v
template <std::meta::info... Path>
auto& glz::meta<::schema::Type<T>>::field_getter(::schema::Type<T>& self) {
    return self.template walk<Path...>();
}

template <typename T>
    requires schema::Type<T>::is_object_v
consteval auto glz::meta<::schema::Type<T>>::create_args() {
    std::vector<std::meta::info> args;

    ::schema::Type<T>::for_each_leaf([&]<auto First, auto... Rest>() {
        // pair arg 1: dot-separated key
        std::string fk = ::schema::glz::detail::get_full_key<First, Rest...>();

        // pair arg 2: getter function pointer
        constexpr auto g_fn = &field_getter<First, Rest...>;

        args.push_back(std::meta::reflect_constant_string(fk));
        args.push_back(^^g_fn);
    });

    return args;
}

template <typename T>
    requires schema::Type<T>::is_object_v
consteval auto glz::meta<::schema::Type<T>>::create_object() {
    using namespace ::schema::glz::detail;

    constexpr auto pack_fn =
        std::meta::substitute(^^object_pack, create_args());

    return [:pack_fn:]();
}