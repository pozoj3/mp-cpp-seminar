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


// 1. requires provjerava poziv size na const objektu i pretvorivost rezultata u size_t

template <typename T>
concept HasSize = requires(const std::remove_cvref_t<T>& x) {
    { x.size() } -> std::convertible_to<std::size_t>;
};


struct S1 { std::size_t size() const; };
struct S2 { int size; };
struct S3 { std::size_t size(); };
struct S4 { int size() const; };
struct S5 { std::string size() const; };

static_assert(HasSize<S1>);
static_assert(!HasSize<S2>);
static_assert(!HasSize<S3>);
static_assert(HasSize<S4>);
static_assert(!HasSize<S5>);
static_assert(!HasSize<int>);
static_assert(HasSize<const std::vector<int>&>);
static_assert(HasSize<std::string>);


// 2. slozeni zahtjev trazi reset koji ne baca iznimku i vraca tocno void

template <typename T>
concept NothrowResettable = requires(T& x){
    { x.reset() } noexcept -> std::same_as<void>;
};


struct ResetA { void reset() noexcept; };
struct ResetB { void reset(); };
struct ResetC { int reset() noexcept; };
struct ResetD {};

static_assert(NothrowResettable<ResetA>);
static_assert(!NothrowResettable<ResetB>);
static_assert(!NothrowResettable<ResetC>);
static_assert(!NothrowResettable<ResetD>);
static_assert(!NothrowResettable<const ResetA>);


// 3. if constexpr poziva reserve samo kada je izraz valjan za zadani tip

template <typename T>
constexpr void reserve_if_supported(T& container, std::size_t n){
    if constexpr (requires(T&x, std::size_t br){
        x.reserve(br);
    })
        container.reserve(n);
}


struct ReserveSpy {
    std::size_t requested = 0;
    void reserve(std::size_t n) { requested = n; }
};

void test_reserve() {
    ReserveSpy spy;
    reserve_if_supported(spy, 12);
    assert(spy.requested == 12);
    int x = 7;
    reserve_if_supported(x, 12);
    assert(x == 7);
    std::vector<int> v;
    reserve_if_supported(v, 12);
    assert(v.capacity() >= 12 && v.empty());
}


int main(){
    test_reserve();

    return 0;
}
