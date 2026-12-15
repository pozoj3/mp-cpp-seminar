#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cassert>


// 1. genericka lambda deducira oba argumenta zasebno i vraca rezultat njihova zbrajanja

auto add = [](auto a, auto b){ return a + b; };

static_assert(std::is_same<decltype(add(1, 2)), int>::value, "int + int");
static_assert(std::is_same<decltype(add(1, 2.5)), double>::value, "int + double");
static_assert(std::is_same<decltype(add(std::string{}, std::string{})), std::string>::value,
              "string + string");

struct Dummy{
    int a;
    bool b;
};

void test_add() {
    assert(add(1, 2) == 3);
    assert(add(1, 2.5) == 3.5);
    assert(add(std::string("ab"), std::string("cd")) == "abcd");
}


// 2. inicijalizacijsko hvatanje premjesta vlasnistvo u lambdu koja zbraja spremljenu vrijednost s argumentom

auto make_reader(std::unique_ptr<int> p){
    return [ptr = std::move(p)](auto x){ return *ptr + x; };
}


using Reader = decltype(make_reader(std::declval<std::unique_ptr<int>>()));
static_assert(std::is_move_constructible<Reader>::value, "premjestiva lambda");
static_assert(!std::is_copy_constructible<Reader>::value, "unique_ptr se ne kopira");
static_assert(std::is_same<decltype(std::declval<Reader&>()(0.5)), double>::value,
              "genericki argument");

void test_reader() {
    auto p = std::make_unique<int>(7);
    auto reader = make_reader(std::move(p));
    assert(!p);
    assert(reader(2) == 9);
    assert(reader(0.5) == 7.5);
}


int main(){
    test_reader();

    test_add();


    return 0;
}
