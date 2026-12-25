#include "include/templates.hpp"
#include <cstdio>
#include <string>

void test_funcion_template() {
    printf("\n");
    printf("1_test_funcion_template\n");

    printf("%d, %f\n", getMax(5, 10), getMax(5.0, 10.0));
}

void test_class_template() {
    printf("\n");
    printf("2_test_class_template\n");
    KeyValue<std::string> kv("k_1", 2.0);

    printf("%s, %f\n", kv.key.c_str(), kv.value);
}

void test_alias_template() {
    printf("\n");
    printf("3_test_alias_template\n");
    DescMap<int> scores;
    scores["Alice"] = 90;
    scores["Bob"] = 85;

    for (auto& p : scores)
        printf("%s: %d\n", p.first.c_str(), p.second);
}

void test_variable_template() {
    printf("\n");
    printf("4_test_variable_template\n");
    printf("%d, %f\n", pi<int>, pi<double>);

    // Made py to exactly int 3
    // But how this is useful? :D
    if (pi<int> == 3) printf("pi<int> = 3\n");
}

int main() {
    test_funcion_template();
    test_class_template();
    test_alias_template();
    test_variable_template();
    return 0;
}