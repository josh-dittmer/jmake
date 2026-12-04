#pragma once

#include "schema/loader.h"
#include "schema/object.h"

#include <glaze/glaze.hpp>

namespace schema {

namespace glz {

namespace detail {

template <auto... Args>
extern consteval decltype(::glz::object(Args...)) object_pack();

}

struct File {
    std::filesystem::path m_path;
};

} // namespace glz

template <> struct Loader<glz::File> {
    template <typename T>
    static auto load(const glz::File& file) -> Result<Type<T>>;
};

} // namespace schema

template <typename T>
    requires schema::Type<T>::is_object_v
struct glz::meta<::schema::Type<T>> {
  private:
    static consteval auto create_args();
    static consteval auto create_object();

    template <std::meta::info... Path>
    static auto& field_getter(::schema::Type<T>& self);

  public:
    static constexpr auto value = create_object();
};

template <typename T>
    requires(!::schema::Type<T>::is_object_v)
struct glz::meta<::schema::Type<T>> {
    static constexpr auto value = &::schema::Type<T>::m_data;
};

#include "glaze.tpp"