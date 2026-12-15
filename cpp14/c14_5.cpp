#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cassert>


// 1. paket brojeva raspakira se u polje s pocetnom nulom pa petlja po elementima racuna zbroj

template <int ...Ns>
constexpr int sum_sequence(std::integer_sequence<int, Ns...>){
    int value[] = {0, Ns...};
    int sum = 0;
    for(int n : value)
        sum += n;
    return sum;
}


static_assert(sum_sequence(std::integer_sequence<int>{}) == 0, "prazna sekvenca");
static_assert(sum_sequence(std::integer_sequence<int, -2, 4, 7>{}) == 9, "zadane vrijednosti");
static_assert(sum_sequence(std::make_integer_sequence<int, 5>{}) == 10, "od 0 do 4");


// 2. sekvenca indeksa raspakira tuple uz cuvanje kategorija ulaza i povratne reference

template <typename F, typename Tuple, std::size_t ...Ns>
constexpr decltype(auto) apply_impl(F &&f, Tuple&& t, std::index_sequence<Ns...>){
    return std::forward<F>(f)(std::get<Ns>(std::forward<Tuple>(t))...);
}

template <typename F, typename Tuple>
constexpr decltype(auto) apply14(F &&f, Tuple&& t){
    constexpr std::size_t N = std::tuple_size<std::remove_reference_t<Tuple>>::value;

    return apply_impl(std::forward<F>(f), std::forward<Tuple>(t), std::make_index_sequence<N>{});
}


int apply_zero() { return 7; }
double apply_sum(int a, double b) { return a + b; }
int& apply_ref(int& n) { return n; }
int apply_take(std::unique_ptr<int> p) { return *p; }

static_assert(std::is_same<decltype(apply14(apply_zero, std::tuple<>{})), int>::value,
              "prazan tuple");
static_assert(std::is_same<decltype(apply14(apply_sum, std::make_tuple(1, 2.5))),
                           double>::value, "mijesani tipovi");
static_assert(std::is_same<decltype(apply14(apply_ref, std::declval<std::tuple<int>&>())),
                           int&>::value, "povrat reference");

void test_apply() {
    auto tuple = std::make_tuple(1);
    apply14(apply_ref, tuple) = 5;
    assert(std::get<0>(tuple) == 5);
    assert(apply14(apply_zero, std::tuple<>{}) == 7);
    assert(apply14(apply_sum, std::make_tuple(1, 2.5)) == 3.5);
    assert(apply14(apply_take, std::make_tuple(std::make_unique<int>(42))) == 42);
}


int main(){
    test_apply();

    return 0;
}
