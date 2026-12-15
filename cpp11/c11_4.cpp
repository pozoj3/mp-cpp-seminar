#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>


// 1. aliasi skracuju pristup ugnijezdenim tipovima i koriste se pri brojanju razina pokazivaca

template <typename T>
struct remove_cv { typedef T type; };
template <typename T>
struct remove_cv<volatile T> { typedef T type; };
template <typename T>
struct remove_cv <const T> { typedef T type; };
template <typename T>
struct remove_cv<const volatile T> { typedef T type; };

template <typename T>
using remove_cv_t = typename remove_cv<T>::type;

template <typename T>
struct pointer_depth : std::integral_constant<std::size_t, 0> {};

template <typename T>
struct pointer_depth<T*> : std::integral_constant<std::size_t, 1 + pointer_depth<remove_cv_t<T> >::value > {};

template<typename T>
using pointer_depth_of = typename pointer_depth<remove_cv_t<T> >::type;

static_assert(pointer_depth_of<int>::value == 0, "");
static_assert(pointer_depth_of<int***>::value == 3, "");
static_assert(pointer_depth_of<int* const*>::value == 2, "");
static_assert(pointer_depth_of<int** const>::value == 2, "");


// 2. pretvorba tipa skida referencu i vrsne kvalifikatore te pretvara polja i funkcije u pokazivace

static_assert(std::is_same<std::decay<int[3]>::type,     int*   >::value, "");
static_assert(std::is_same<std::decay<const int&>::type,   int    >::value, "");
static_assert(std::is_same<std::decay<void(int)>::type,   void(*)(int)     >::value, "");
static_assert(std::is_same<std::decay<const char(&)[6]>::type, const char*  >::value, "");


// 3. ugnijezdeni uvjeti biraju potpisani cjelobrojni tip prema zadanom broju bitova

template <std::size_t N>
struct smallest_int_impl : std::conditional<
    (N <= 8),
    signed char,
    typename std::conditional<
        (N <= 16),
        short,
        typename std::conditional<
            (N<=32),
            int,
            long long
            >::type
        >::type
    >{};

template <std::size_t Bits>
using smallest_int = typename smallest_int_impl<Bits>::type;

static_assert(std::is_same<smallest_int<7>, signed char>::value, "");
static_assert(std::is_same<smallest_int<8>, signed char>::value, "");
static_assert(std::is_same<smallest_int<12>, short>::value, "");
static_assert(std::is_same<smallest_int<32>, int>::value, "");
static_assert(std::is_same<smallest_int<33>, long long>::value, "");


// 4. pomocne klase uvjetno skidaju pokazivace rekurzijom koju sam alias ne moze specijalizirati

template <typename T>
struct remove_all_pointers{
    typedef typename std::conditional<
    std::is_pointer<remove_cv_t<T> >::value,
    remove_all_pointers<typename std::remove_pointer<remove_cv_t<T> >::type>,
    std::enable_if<true, T>
    >::type::type type;
};


int main(){


    return 0;
}
