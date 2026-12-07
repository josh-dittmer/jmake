#pragma once

#include "optional.h"

namespace schema {

template <typename T> void Type<std::optional<T>>::consume(Type type) {
    // data available?
    if (!type.m_data.has_value()) {
        return;
    }

    // am I empty? overwrite if yes
    if (!m_data.has_value()) {
        m_data = std::move(type.m_data);
        return;
    }

    // otherwise recursively consume
    m_data->consume(std::move(type.m_data).value());
}

template <typename T>
template <std::meta::info R, typename... Ctx>
auto Type<std::optional<T>>::to_out(out_type& ref,
                                    const std::tuple<Ctx...>& ctx)
    -> SchemaResult<> {
    // am I empty? it's fine, I'm optional
    if (!m_data.has_value()) {
        return ok();
    }

    auto& tr = m_data.value();

    // temp container for converted data
    typename out_type::value_type out{};

    // if data present, recursively convert to out
    HUH(with_trace(tr.template to_out<R>(out, ctx), OptionalTrace{}));

    // move in data
    ref = std::move(out);

    return ok();
}

} // namespace schema