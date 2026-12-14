#pragma once

#include "schema/array.h"
#include "schema/dict.h"
#include "schema/object.h"
#include "schema/optional.h"
#include "schema/tag.h"

#include "util/cmd/arg_parser.h"
#include "util/cmd/cmd_args.h"

namespace schema {

namespace cmd {

// renames a cmd argument from its default
struct Rename : StringTag {
    using StringTag::StringTag;
}

} // namespace cmd

template <> struct Loader<util::cmd::Args> {
    template <typename T>
    static auto load(const util::cmd::Args& args) -> Result<Type<T>>;

  private:
    template <typename T> struct Helper {
        using setter_fn = Result<> (*)(Type<T>&, std::string_view);

        static auto create_flag_map();
        static consteval auto create_flag_array();

        template <std::meta::info... Path>
        static Result<> field_setter(Type<T>& type, std::string_view value);
    };
};

} // namespace schema

template <typename T>
    requires(!schema::Type<T>::is_object_v)
struct util::cmd::arg_parser<schema::Type<T>> {
    static Result<schema::Type<T>> parse(const std::string& value);
};

template <typename T>
struct util::cmd::arg_parser<schema::Type<std::optional<T>>> {
    static Result<schema::Type<std::optional<T>>>
    parse(const std::string& value);
};

template <typename T>
struct util::cmd::arg_parser<schema::Type<std::vector<T>>> {
    static Result<schema::Type<std::vector<T>>> parse(const std::string& value);
};

template <typename T>
struct util::cmd::arg_parser<schema::Type<std::map<std::string, T>>> {
    static Result<schema::Type<std::map<std::string, T>>>
    parse(const std::string& value);
};

#include "cmd_args.tpp"