#include <cstddef>
#include <type_traits>
#include <utility>
#include <tuple>
#include <concepts>
#include <string_view>
#include <cassert>
#include <iostream>
#include <meta>

// 1. refleksija tipa postaje vrijednosni template argument a splice vraca izvorni tip

template <std::meta::info R>
using reflected_type_t = [:R:];

static_assert(std::same_as<reflected_type_t<^^int>, int>);
static_assert(std::same_as<reflected_type_t<^^const int&>, const int&>);
static_assert(!std::same_as<reflected_type_t<^^double>, int>);


// 2. refleksija broji nestaticke clanove uz provjeru pristupa
template <typename T>
consteval std::size_t field_count(){
    auto mdata = std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::current());

    return mdata.size();
}

struct Empty26 {};
struct Pair26 { int left; double right; };
struct WithStatic26 { int value; static int shared; };

static_assert(field_count<Empty26>() == 0);
static_assert(field_count<Pair26>() == 2);
static_assert(field_count<WithStatic26>() == 1);


// 3. refleksija broji vrijednosti enuma samo za enum tipove
template <typename E> requires std::is_enum_v<E>
consteval std::size_t enumerator_count(){
    auto mdata = std::meta::enumerators_of(^^E);
    return mdata.size();
}


enum class Color26 { red, green, blue };
enum class EmptyEnum26 {};

static_assert(enumerator_count<Color26>() == 3);
static_assert(enumerator_count<EmptyEnum26>() == 0);

template<class T>
concept CanCountEnumerators = requires { enumerator_count<T>(); };

static_assert(CanCountEnumerators<Color26>);
static_assert(!CanCountEnumerators<int>);


// 4. refleksija provjerava tip svakog nestatickog clana
template <typename T>
consteval bool all_fields_integral(){
    auto mdata = std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::current());
    
    for(auto it = mdata.begin(); it != mdata.end(); ++it){
        auto clan = *it;
        auto type = std::meta::type_of(clan);

        if(!std::meta::is_integral_type(type)) return false;

    }

    return true;
}


struct OnlyInts26 { int x; unsigned y; bool ready; };
struct Mixed26 { int x; double y; };
struct NoFields26 {};

static_assert(all_fields_integral<OnlyInts26>());
static_assert(!all_fields_integral<Mixed26>());
static_assert(all_fields_integral<NoFields26>());

int main(){
    constexpr std::meta::info r = ^^Pair26;
    using T = [:r:];

    std::cout << std::meta::display_string_of(r) << std::endl;
    std::cout << std::boolalpha << std::same_as<T, Pair26> << std::endl;

    return 0;
}
