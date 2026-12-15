#include <type_traits>
#include <utility>
#include <tuple>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <cassert>


// 1. valjan izraz rezervacije ukljucuje specijalizaciju dok nevaljan izraz ostavlja osnovni lazni slucaj

template <typename T, typename = void>
struct has_reserve : std::false_type{};

template <typename T>
struct has_reserve<T, std::void_t<
    decltype(std::declval<T&>().reserve(std::declval<std::size_t>()))>>
    : std::true_type{};

template <typename T>
constexpr bool has_reserve_v = has_reserve<T>::value;


struct R1 { void reserve(std::size_t); };
struct R2 { int reserve; };
struct R3 { void reserve(); };

static_assert(has_reserve_v<std::vector<int>>);
static_assert(has_reserve_v<std::string>);
static_assert(has_reserve_v<R1>);
static_assert(!has_reserve_v<R2>);
static_assert(!has_reserve_v<R3>);
static_assert(!has_reserve_v<int>);
static_assert(!has_reserve_v<const std::vector<int>>);


// 2. konstantno grananje poziva rezervaciju samo za tipove koji podrzavaju taj izraz

template <typename T>
constexpr void reserve_if_supported(T& container, std::size_t n){
    if constexpr (has_reserve_v<T>)
        container.reserve(n);
}

struct ReserveSpy {
    std::size_t requested = 0;
    void reserve(std::size_t n) { requested = n; }
};

void test_reserve_if_supported() {
    ReserveSpy spy;
    reserve_if_supported(spy, 20);
    assert(spy.requested == 20);
    std::vector<int> v;
    reserve_if_supported(v, 20);
    assert(v.capacity() >= 20 && v.empty());
    int x = 7;
    reserve_if_supported(x, 20);
    assert(x == 7);
}


int main() {
    test_reserve_if_supported();
    return 0;
}
