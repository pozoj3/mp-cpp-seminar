#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cassert>


// 1. kategorija izraza odredjuje hoce li rezultat provjere tipa biti vrijednost ili referenca

int x = 0;
int arr[3];

static_assert((std::is_same<decltype((x)), int&>::value), "");
static_assert((std::is_same<decltype((5)), int>::value), "");
static_assert((std::is_same<decltype((std::move(x))), int&&>::value), "");
static_assert((std::is_same<decltype((arr[1])), int&>::value), "");
static_assert((std::is_same<decltype((x+1)), int>::value), "");
static_assert((std::is_same<decltype((++x)), int&>::value), "");
static_assert((std::is_same<decltype((x++)), int>::value), "");
static_assert((std::is_same<decltype(("abc")), const char(&)[4]>::value), "");

static_assert(!std::is_reference<decltype(5)>::value, "");


// 2. prosljedjujuca referenca deducira lvalue kao referentni tip a rvalue kao osnovni tip

template <typename T> struct id{};

const int cx = 0;
template <typename T> id<T> deduce(T&&);


static_assert(std::is_same<decltype(deduce(x)),      id<int&>    >::value, "");
static_assert(std::is_same<decltype(deduce(cx)),  id<const int &>     >::value, "");
static_assert(std::is_same<decltype(deduce(5)),      id<int>     >::value, "");
static_assert(std::is_same<decltype(deduce(std::move(x))),  id<int> >::value, "");


// 3. prosljedjivanje argumenata konstruktoru cuva mogucnost kopiranja i premjestanja

template<typename T, typename ... Ts>
std::unique_ptr<T> make_unique(Ts&&... args){
    return std::unique_ptr<T>(new T(std::forward<Ts>(args) ... ));
}

struct Tracker {
    static int copies, moves;
    Tracker() {}
    Tracker(const Tracker&) { ++copies; }
    Tracker(Tracker&&) { ++moves; }
};
int Tracker::copies = 0;
int Tracker::moves = 0;

struct Holder {
    Tracker a, b;
    Holder(const Tracker& x, Tracker&& y) : a(x), b(std::move(y)) {}
};


// 4. wrapper cuva kategorije funkcije i argumenata te tocan povratni tip poziva

template <typename F, typename ... Ts>
auto call(F &&f, Ts&&... args) -> decltype(std::forward<F>(f)(std::forward<Ts>(args)...)){
    return std::forward<F>(f)(std::forward<Ts>(args)...);
}

int& first(int& a, int&) { return a; }
int take_rvalue(std::string&& s) { return (int)s.size(); }


int main(){

    Tracker a, b;
    auto h = make_unique<Holder>(a, std::move(b));
    assert(Tracker::copies == 1 && Tracker::moves == 1);

    int p = 1, q = 2;
    static_assert(std::is_same<decltype(call(first, p, q)), int&>::value, "");
    call(first, p, q) = 10;               
    assert(call(take_rvalue, std::string("abc")) == 3);

    return 0;
}
