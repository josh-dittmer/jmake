#include "schema/builtin_loaders/cmd_args.h"
#include "schema/builtin_loaders/glaze.h"
#include "schema/generic_type.h"
#include "schema/object.h"
#include "schema/optional.h"

#include "util/str/formatters/optional.h" // IWYU pragma: keep
#include "util/str/formatters/universal.h"

#include <meta>
#include <print>

namespace {

struct Test {
    int m_field1;
    std::string m_field2 = "test";

    struct Nested {
        int m_field3;
        std::optional<std::string> m_field4;
        std::string m_field5 = "init";
        std::string m_field6;
        std::string m_field7;
    } m_nested;

    std::optional<Nested> m_nested_opt;

    std::optional<std::string> m_field8;
};

/*Result<int> test1() { return err("Failed!"); }

schema::SchemaResult<Test> test2() {
    auto trc = schema::ArrayTrace{2};
    auto test = HUH(with_trace(test1(), trc));

    return Test{.m_field1 = test, .m_field2 = "1234"};
}

schema::SchemaResult<Test> test3() {
    auto trc = schema::ObjectTrace{.m_name = "obj", .m_key = "key"};
    auto test = HUH(with_trace(test2(), trc));

    return test;
}

schema::SchemaResult<Test> test4() {
    auto trc = schema::ArrayTrace{2};
    return schema::err("failed 123", trc);
}*/

} // namespace

template <typename T>
    requires std::is_aggregate_v<T>
struct std::formatter<T> : universal_formatter<T> {};

int main(int argc, char* argv[]) {
    /*auto res = test3();
    if (!res) {
        std::println("Error: {:t}", res.error());
    } else {
        std::println("Test: {}", res.value().m_field1);
    }

    auto res2 = test4();
    if (!res2) {
        std::println("Error: {:t}", res2.error());
    } else {
        std::println("Test: {}", res.value().m_field1);
    }*/

    // auto test_obj = schema::Type<Test>{};
    // test_obj.m_data.m_field1.m_data = {123};
    // test_obj.m_data.m_field2.m_data = {"456"};
    // test_obj.m_data.m_nested.m_data = schema::Type<Test::Nested>{};
    // test_obj.m_data.m_nested.m_data->m_data.m_field3.m_data = {789};
    // test_obj.m_data.m_nested.m_data->m_data.m_field4.m_data = {"6969"};

    // schema::Type<Test>::for_each_leaf([&]<auto... Path>() {
    //     auto& mem_opt = test_obj.walk<Path...>();
    //     using mem_data_t =
    //         std::remove_cvref_t<decltype(mem_opt)>::value_type::in_type;

    //     constexpr std::string_view fk = get_full_key<Path...>();

    //     if constexpr (std::formattable<mem_data_t, char>) {
    //         if (mem_opt) {
    //             std::println("{}: {}", fk, (*mem_opt).m_data);
    //         } else {
    //             std::println("{}: ()", fk);
    //         }
    //     } else {
    //         std::println("{}: ?", fk);
    //     }
    // });

    auto test1 =
        schema::Type<Test>::from(schema::glz::File{"./resources/test1.json"});
    if (!test1) {
        std::println("1 failed: {}", test1.error());
        return -1;
    }

    auto test2 = schema::Type<Test>::from(
        util::cmd::Args::from_space_delimited(argc, argv));
    if (!test2) {
        std::println("2 failed: {}", test2.error());
        return -1;
    }

    // combine
    test1->consume(std::move(*test2));

    Test out{};

    // convert to out
    auto out_res = test1->to_out<std::meta::info{}>(out, {});
    if (!out_res) {
        std::println("out failed: {}", out_res.error());
        return -1;
    }

    std::println("{:n}", out);

    return 0;
}
