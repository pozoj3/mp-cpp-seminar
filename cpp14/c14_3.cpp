#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cassert>


// 1. deducirani povrat po vrijednosti kopira argument dok povrat prema izrazu cuva referencu

auto get_copy(int& x){
    return x;
}

decltype(auto) get_ref(int &x){
    return x;
}


// 2. dva wrappera jednako prosljedjuju ulaze ali samo povrat prema izrazu cuva referencu rezultata

template <typename F, typename ... Args>
constexpr auto call_auto(F&& f, Args&& ...args){
    return std::forward<F>(f)(std::forward<Args>(args)...);
}

template <typename F, typename ... Args>
constexpr decltype(auto) call_exact(F&& f, Args&& ...args){
    return std::forward<F>(f)(std::forward<Args>(args)...);
}


int call_value(int n) { return n + 1; }
int& call_ref(int& n) { return n; }
int call_take(std::unique_ptr<int> p) { return *p; }

static_assert(std::is_same<decltype(call_auto(call_value, 2)), int>::value, "vrijednost");
static_assert(std::is_same<decltype(call_exact(call_value, 2)), int>::value, "vrijednost");
static_assert(std::is_same<decltype(call_auto(call_ref, std::declval<int&>())), int>::value,
              "auto skida referencu");
static_assert(std::is_same<decltype(call_exact(call_ref, std::declval<int&>())), int&>::value,
              "decltype(auto) cuva referencu");

void test_call() {
    int n = 1;
    call_exact(call_ref, n) = 7;
    assert(n == 7);
    assert(call_auto(call_take, std::make_unique<int>(42)) == 42);
    assert(call_exact(call_take, std::make_unique<int>(42)) == 42);
}


int main(){
    test_call();


    return 0;
}
