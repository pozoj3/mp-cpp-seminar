#include <type_traits>
#include <utility>
#include <tuple>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <cassert>


// 1. konstantno grananje dereferencira pokazivac ili vraca argument a rezultat je uvijek vrijednost

template <typename T>
constexpr auto value_or_deref(T x){
    if constexpr(std::is_pointer_v<T>){
        return *x;
    }
    else{
        return x;
    }
}

static_assert(value_or_deref(7) == 7);
static_assert(std::is_same_v<decltype(value_or_deref(2.5)), double>);
static_assert(std::is_same_v<decltype(value_or_deref(std::declval<const int*>())), int>);

void test_value_or_deref() {
    int n = 9;
    assert(value_or_deref(&n) == 9);
    auto copy = value_or_deref(&n);
    copy = 0;
    assert(n == 9 && copy == 0);
}

int a = 5;
const int& b = a;


// 2. grane prema tipu stvaraju tekst dok ovisni lazni uvjet prijavljuje nepodrzane tipove

template <typename T>
constexpr bool dependent_false_v = false;


template <typename T>
std::string to_text(const T& x){
    if constexpr(std::is_same_v<T, std::string>)
        return x;

    else if constexpr(std::is_same_v<T, bool>){
        return x ? "true" : "false";
    }
    else if constexpr(std::is_arithmetic_v<T>)
        return std::to_string(x);

    else
        static_assert(dependent_false_v<T>, "tip T nije dobar za funkciju");
}

void test_to_text() {
    assert(to_text(std::string("abc")) == "abc");
    assert(to_text(true) == "true");
    assert(to_text(false) == "false");
    assert(to_text(42) == "42");
    assert(to_text(2.5) == std::to_string(2.5));
}


int main(){
    test_value_or_deref();
    test_to_text();

    return 0;
}
