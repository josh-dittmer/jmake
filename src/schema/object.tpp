#pragma once

#include <meta>
#include <print>

#include "object.h"

#include "loader.h"

#include "util/meta/nsdm.h" // IWYU pragma: keep
#include "util/meta/template_of.h"

namespace schema {

namespace detail {

template <std::meta::info R, typename T>
consteval auto define_in_object_data() {
    std::vector<std::meta::info> mem_specs;

    template for (constexpr auto mem : util::meta::nsdm_arr(^^T)) {
        std::vector<std::meta::info> args;
        args.push_back(^^mem); // reflection of a reflection

        // clang-format off
        mem_specs.push_back(std::meta::data_member_spec(
            std::meta::substitute(^^Property, args),
            {.name = std::meta::identifier_of(mem)})
        );
        // clang-format on
    }

    return std::meta::define_aggregate(R, mem_specs);
}

} // namespace detail

template <std::meta::info R> constexpr auto to_out_member() {
    using property_type = typename[:std::meta::type_of(R):];
    return property_type::member;
}

template <typename T>
    requires std::is_class_v<T>
template <typename U>
auto Type<T>::from(const U& source) -> Result<Type> {
    return Loader<U>::template load<T>(source);
}

template <typename T>
    requires std::is_class_v<T>
void Type<T>::consume(Type type) {
    constexpr auto data_info = std::meta::dealias(^^in_type);

    template for (constexpr auto mem : util::meta::nsdm_arr(data_info)) {
        auto& self_ref = m_data.[:mem:].m_data;
        auto& take_ref = type.m_data.[:mem:].m_data;

        self_ref.consume(std::move(take_ref));
    }
}

template <typename T>
    requires std::is_class_v<T>
template <std::meta::info, typename... Ctx>
auto Type<T>::to_out(out_type& ref, const std::tuple<Ctx...>& ctx)
    -> SchemaResult<> {
    constexpr auto data_info = std::meta::dealias(^^in_type);

    template for (constexpr auto mem : util::meta::nsdm_arr(data_info)) {
        constexpr auto out_mem = m_data.[:mem:].member;

        auto& tr = m_data.[:mem:].m_data;

        // prepare trace in case of error
        auto trc = schema::ObjectTrace{
            .m_name = std::string{std::meta::identifier_of(^^T)},
            .m_key = std::string{std::meta::identifier_of(mem)}};

        // recursively convert to output type
        HUH(with_trace(tr.template to_out<out_mem>(ref.[:out_mem:], ctx), trc));
    }

    return ok();
}

template <typename T>
    requires std::is_class_v<T>
template <std::meta::info... Path, typename F>
constexpr void Type<T>::for_each_leaf(F&& visit) {
    constexpr auto data_info = std::meta::dealias(^^in_type);

    template for (constexpr auto mem : util::meta::nsdm_arr(data_info)) {
        using property_type = typename[:std::meta::type_of(mem):] ::type;

        if constexpr (property_type::is_object_v) {
            property_type::template for_each_leaf<Path..., mem>(
                std::forward<F>(visit));
        }

        visit.template operator()<Path..., mem>();
    }
}

template <typename T>
    requires std::is_class_v<T>
template <std::meta::info First, std::meta::info... Rest>
auto& Type<T>::walk() {
    if constexpr (sizeof...(Rest) <= 0) {
        return m_data.[:First:].m_data;
    } else {
        return m_data.[:First:].m_data.template walk<Rest...>();
    }
}

} // namespace schema