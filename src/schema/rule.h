#pragma once

#include "util/common_types/result/result.h"

#include <meta>

namespace schema {

template <std::meta::info R, typename T, typename... Context>
extern Result<> rules_satisfied(const T& data,
                                const std::tuple<Context...>& ctx);

}

#include "rule.tpp"