#include <type_traits>
#include <utility>
#include <tuple>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <cassert>


// 1. univerzalni poziv podrzava i clanove klase uz cuvanje referenci i uvjetnu zabranu iznimaka

template <typename F, typename ...Args>
decltype(auto) call17(F&& f, Args&& ...args) noexcept(std::is_nothrow_invocable_v<F, Args...>){

    return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
}


struct Counter {
    int value;
    int add(int n) noexcept { return value += n; }
};
int& identity_ref(int& n) noexcept { return n; }
int may_throw(int n) { return n; }

static_assert(std::is_same_v<decltype(call17(identity_ref, std::declval<int&>())), int&>);
static_assert(noexcept(call17(identity_ref, std::declval<int&>())));
static_assert(!noexcept(call17(may_throw, 1)));

void test_call17() {
    Counter c{2};
    assert(call17(&Counter::add, c, 3) == 5);
    call17(&Counter::value, c) = 9;
    assert(c.value == 9);
    assert(call17(&Counter::value, &c) == 9);
    auto p = std::make_unique<Counter>(Counter{4});
    assert(call17(&Counter::add, p, 2) == 6);
}


// 2. standardni alat raspakira tuple u poziv uz cuvanje kategorija ulaza i povratnog tipa

template <typename F, typename Tuple>
constexpr decltype(auto) apply17(F&& f, Tuple&& t){
    return std::apply(std::forward<F>(f), std::forward<Tuple>(t));
}


int zero17() { return 7; }
int& first17(int& n) { return n; }
int take17(std::unique_ptr<int> p) { return *p; }

static_assert(std::is_same_v<
    decltype(apply17(first17, std::declval<std::tuple<int>&>())), int&>);

void test_apply17() {
    auto t = std::make_tuple(1);
    apply17(first17, t) = 8;
    assert(std::get<0>(t) == 8);
    assert(apply17(zero17, std::tuple<>{}) == 7);
    assert(apply17(take17, std::make_tuple(std::make_unique<int>(42))) == 42);
}


int main() {
    test_call17();
    test_apply17();
    return 0;
}
