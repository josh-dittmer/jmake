#pragma once

#include <meta>

namespace util::meta {

consteval auto nsdm_of(std::meta::info info) -> std::vector<std::meta::info> {
    return std::meta::nonstatic_data_members_of(
        info, std::meta::access_context::unchecked());
}

consteval auto num_nsdm(std::meta::info info) -> std::size_t {
    return nsdm_of(info).size();
}

consteval auto nsdm_arr(std::meta::info info) -> auto {
    return std::define_static_array(nsdm_of(info));
}

consteval auto all_nsdm_of(std::meta::info info)
    -> std::vector<std::meta::info> {
    std::vector<std::meta::info> members;
    info = std::meta::dealias(info);

    for (auto base :
         std::meta::bases_of(info, std::meta::access_context::unchecked())) {
        auto base_members =
            all_nsdm_of(std::meta::dealias(std::meta::type_of(base)));
        members.insert(members.end(), base_members.begin(), base_members.end());
    }

    auto own = nsdm_of(info);
    members.insert(members.end(), own.begin(), own.end());

    return members;
}

consteval auto num_all_nsdm(std::meta::info info) -> std::size_t {
    return all_nsdm_of(info).size();
}

consteval auto all_nsdm_arr(std::meta::info info) -> auto {
    return std::define_static_array(all_nsdm_of(info));
}

} // namespace util::meta