#pragma once

#include "dict.h"

namespace schema {

template <typename T> void Type<std::map<std::string, T>>::consume(Type type) {
    // move in keys this map does not have yet
    m_data.merge(type.m_data);

    // keys present on both sides stay in type; combine those values
    for (auto& [key, value] : type.m_data) {
        m_data.at(key).consume(std::move(value));
    }
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto Type<std::map<std::string, T>>::to_out(out_type& ref,
                                            const std::tuple<Ctx...>& ctx)
    -> SchemaResult<> {
    for (auto& [key, value] : m_data) {
        // temp container for converted data
        T out{};

        // recursively convert to out
        HUH(with_trace(value.template to_out<R>(out, ctx), DictTrace{key}));

        // move in data
        ref.insert_or_assign(key, std::move(out));
    }

    return ok();
}

} // namespace schema