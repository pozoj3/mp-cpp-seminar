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


// 1. ograniceni overloadovi biraju specificniji concept za cjelobrojne tipove

template <typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

template <typename T>
concept IntegralArithmetic = std::integral<T> && Arithmetic<T>;

constexpr int number_kind(Arithmetic auto n){
    return 1;
}

constexpr int number_kind(IntegralArithmetic auto n){
    return 2;
}

static_assert(number_kind(2.5) == 1);
static_assert(number_kind(42) == 2);
static_assert(number_kind(true) == 2);


// 2. invocable ogranicava wrapper a forward invoke i decltype auto cuvaju poziv i rezultat

template <typename F, typename ...Args>
    requires std::invocable<F, Args...>
decltype(auto) call20(F&& f, Args&& ...args) noexcept(std::is_nothrow_invocable_v<F, Args...>){
    return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
}

int& ref20(int& x) noexcept { return x; }
int take20(std::unique_ptr<int> p) { return *p; }

static_assert(std::same_as<decltype(call20(ref20, std::declval<int&>())), int&>);
static_assert(noexcept(call20(ref20, std::declval<int&>())));

template<class F, class... Args>
concept CanCall20 = requires(F&& f, Args&&... args) {
    call20(std::forward<F>(f), std::forward<Args>(args)...);
};

static_assert(CanCall20<decltype(ref20), int&>);
static_assert(!CanCall20<decltype(ref20), int>);
static_assert(!CanCall20<int, int>);

void test_call20() {
    int n = 1;
    call20(ref20, n) = 9;
    assert(n == 9);
    assert(call20(take20, std::make_unique<int>(42)) == 42);
}

int main(){
    test_call20();
    return 0;
}
