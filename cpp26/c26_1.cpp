#include <cstddef>
#include <type_traits>
#include <utility>
#include <tuple>
#include <concepts>
#include <string_view>
#include <cassert>
#include <memory>


// 1. pack indexing bira tip na zadanoj poziciji bez rekurzije

template <auto I, typename ...Ts>
using type_at26_t = Ts...[I];

static_assert(std::same_as<type_at26_t<0, char, int, double>, char>);
static_assert(std::same_as<type_at26_t<1, char, int, double>, int>);
static_assert(std::same_as<type_at26_t<2, char, int, double>, double>);
static_assert(std::same_as<type_at26_t<0, const int&>, const int&>);


// 2. pack indexing bira argument a forward cuva njegovu kategoriju vrijednosti
template <std::size_t I, typename ...Args>
decltype(auto) nth_arg(Args&& ...args){
    return std::forward<Args...[I]>(args...[I]);
}


static_assert(std::same_as<decltype(nth_arg<0>(std::declval<int&>())), int&>);
static_assert(std::same_as<decltype(nth_arg<0>(std::declval<const int&>())), const int&>);
static_assert(std::same_as<decltype(nth_arg<0>(std::declval<int&&>())), int&&>);

void test_nth_arg() {
    int a = 1, b = 2;
    nth_arg<1>(a, b) = 9;
    assert(b == 9);

    auto p = std::make_unique<int>(7);
    auto q = std::move(nth_arg<0>(std::move(p)));
    assert(!p && *q == 7);
}


int main(){
    test_nth_arg();
    return 0;
}
