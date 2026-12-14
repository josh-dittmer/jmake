#include "schema/array.h"
#include "schema/builtin/constrained_types/ranged.h"
#include "schema/builtin/loaders/cmd_args.h"
#include "schema/builtin/loaders/glaze.h"
#include "schema/dict.h"
#include "schema/generic_type.h"
#include "schema/object.h"
#include "schema/optional.h"
#include "schema/tag.h"

#include "util/str/formatters/optional.h" // IWYU pragma: keep
#include "util/str/formatters/universal.h"

#include <meta>
#include <print>

namespace {

struct Tag1 {};
struct Tag2 {
    int m_data;
};

struct Test {
    [[= Tag1{}]][[= schema::Rt([](int i) { //
        return Tag2{i};
    })]] int m_field1;
    std::string m_field2 = "test";

    struct Nested {
        int m_field3;
        std::optional<std::string> m_field4;
        std::string m_field5 = "init";
        std::string m_field6;
        [[= schema::glz::Rename{"field777"}]] std::string m_field7;
    } m_nested;

    std::optional<Nested> m_nested_opt;

    std::optional<std::string> m_field8;

    std::vector<Nested> m_nested_arr;
    std::map<std::string, Nested> m_nested_dict;

    [[= schema::glz::Rename{"range1"}]] schema::Ranged<int, 5, 10> m_range1 =
        *schema::Ranged<int, 5, 10>::create(6);

    [[= schema::glz::Rename{"range2"}]] schema::Ranged<int, 0, 100> m_range2;
};

} // namespace

template <typename T>
    requires std::is_aggregate_v<T>
struct std::formatter<T> : universal_formatter<T> {};

int main(int argc, char* argv[]) {
    auto test1 =
        schema::Type<Test>::from(schema::glz::File{"./resources/test1.json"});
    if (!test1) {
        std::println("1 failed: {}", test1.error());
        return -1;
    }

    auto test2 =
        schema::Type<Test>::from(schema::glz::File{"./resources/test2.json"});
    if (!test1) {
        std::println("2 failed: {}", test2.error());
        return -1;
    }

    auto test3 = schema::Type<Test>::from(
        util::cmd::Args::from_space_delimited(argc, argv));
    if (!test3) {
        std::println("3 failed: {}", test3.error());
        return -1;
    }

    // combine
    test1->consume(std::move(*test2));
    test1->consume(std::move(*test3));

    Test out{};

    // convert to out
    auto out_res = test1->to_out<std::meta::info{}>(out, {});
    if (!out_res) {
        std::println("out failed: {}", out_res.error());
        return -1;
    }

    std::println("{:n}", out);

    constexpr auto test_tag1 = schema::get_tag<^^Test::m_field1, Tag1>({});
    auto test_tag2 =
        schema::get_tag<^^Test::m_field1, Tag2>(std::make_tuple(1234));

    std::println("{}", test_tag1);
    std::println("{}", test_tag2);

    return 0;
}
