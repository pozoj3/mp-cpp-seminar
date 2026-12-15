#include <concepts>
#include <type_traits>
#include <utility>
#include <functional>
#include <tuple>
#include <memory>
#include <string>
#include <vector>
#include <array>
#include <cstddef>
#include <cassert>


// 1. lambda s eksplicitnim template parametrom trazi isti tip argumenata i valjan zbroj

auto add_same = []<typename T>(T a, T b)
        requires requires(T x, T y) {x + y;}
        { return a + b; };

static_assert(add_same(2, 3) == 5);
static_assert(std::same_as<decltype(add_same(1.0, 2.0)), double>);

template<class A, class B>
concept CanAddSame = requires(A a, B b) { add_same(a, b); };

static_assert(CanAddSame<int, int>);
static_assert(CanAddSame<std::string, std::string>);
static_assert(!CanAddSame<int, double>);
static_assert(!CanAddSame<std::vector<int>, std::vector<int>>);


// 2. lambda odmah prima sekvencu indeksa i raspakira tuple u poziv funkcije

template <typename F, typename Tuple>
decltype(auto) apply20(F &&f, Tuple &&t){
    constexpr std::size_t N = std::tuple_size_v<std::remove_cvref_t<Tuple>>;

    return [&]
        <std::size_t... Is>
        (std::index_sequence<Is...>) -> decltype(auto)
        {
            return std::invoke(std::forward<F>(f), std::get<Is>(std::forward<Tuple>(t))...);
        }(std::make_index_sequence<N>{});
}


int zero20() { return 7; }
int& first20(int& x) { return x; }

static_assert(std::same_as<
    decltype(apply20(first20, std::declval<std::tuple<int>&>())), int&>);

void test_apply20() {
    auto t = std::make_tuple(1);
    apply20(first20, t) = 5;
    assert(std::get<0>(t) == 5);
    assert(apply20(zero20, std::tuple<>{}) == 7);
}

int main(){
    test_apply20();
    return 0;
}
