#include <type_traits>
#include <utility>
#include <tuple>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <cassert>


// 1. vrijednosni template argument sam odredjuje svoj tip i iznosi ga zajedno s konstantnom vrijednoscu

template <auto N>
struct constant{
    using value_type = decltype(N);

    static constexpr value_type value = N;
};

static_assert(constant<42>::value == 42);
static_assert(std::is_same_v<constant<42>::value_type, int>);
static_assert(std::is_same_v<constant<'x'>::value_type, char>);
static_assert(std::is_same_v<constant<true>::value_type, bool>);
static_assert(!std::is_same_v<constant<1>, constant<1u>>);


// 2. vodic odabire vrijednosni tip kutije a konstruktor premjesta primljeni argument u clan

template <typename T>
struct Box{
    T value;

    Box(T v) : value{std::move(v)} {}

};


template <typename U>
Box(U&&) -> Box<std::decay_t<U>>;

void test_box() {
    const int n = 3;
    Box b{n};
    Box text{"abc"};
    Box owner{std::make_unique<int>(7)};
    static_assert(std::is_same_v<decltype(b), Box<int>>);
    static_assert(std::is_same_v<decltype(text), Box<const char*>>);
    static_assert(std::is_same_v<decltype(owner), Box<std::unique_ptr<int>>>);
    assert(b.value == 3 && *owner.value == 7);
}


// 3. genericke i obicne lambde s prikladnim tijelom omogucuju racunanje pri kompilaciji

constexpr auto square = [](auto x) { return x * x; };

constexpr auto sum_to = [](int n){
    int sum = 0;
    for(int i = 0; i <= n; ++i)
        sum += i;
    return sum;
};

static_assert(square(4) == 16);
static_assert(square(2.5) == 6.25);
static_assert(std::is_same_v<decltype(square(2.5)), double>);
static_assert(sum_to(0) == 0);
static_assert(sum_to(5) == 15);


int main() {
    test_box();
    return 0;
}
