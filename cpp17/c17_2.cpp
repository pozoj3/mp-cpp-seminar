#include <type_traits>
#include <utility>
#include <tuple>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
#include <cassert>


// 1. fold izraz zbraja paket brojeva s pocetnom nulom koja podrzava i prazan paket

template <int ... Ns>
constexpr int sum_sequence(std::integer_sequence<int, Ns...>){
    return (0 + ... + Ns);
}

static_assert(sum_sequence(std::integer_sequence<int>{}) == 0);
static_assert(sum_sequence(std::integer_sequence<int, -2, 4, 7>{}) == 9);
static_assert(sum_sequence(std::make_integer_sequence<int, 5>{}) == 10);


// 2. fold zbraja logicke rezultate tocnih usporedbi tipova i daje broj podudaranja

template <typename T, typename ... Ts>
constexpr std::size_t count_type_v = 
    (std::size_t{0} + ... + std::is_same_v<T, Ts>);

static_assert(count_type_v<int> == 0);
static_assert(count_type_v<int, int, double, int> == 2);
static_assert(count_type_v<int, const int, int&> == 0);


// 3. fold sa zarezom poziva isti funkcijski objekt redom i prosljedjuje svaki argument bez kopiranja

template <typename F, typename ...Ts>
void for_each_arg(F&& f, Ts&& ... args){
    (static_cast<void>(f(std::forward<Ts>(args))), ...);
}


void test_for_each_arg() {
    std::string order;
    for_each_arg([&](int n) { order += std::to_string(n); }, 3, 1, 2);
    assert(order == "312");
    for_each_arg([&](int) { assert(false); });  

    int total = 0;
    auto consume = [&](std::unique_ptr<int> p) { total += *p; };
    for_each_arg(consume, std::make_unique<int>(4), std::make_unique<int>(5));
    assert(total == 9);
}


int main(){
    test_for_each_arg();
    return 0;
}
