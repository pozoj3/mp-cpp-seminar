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


// 1. remove cvref skida referencu i vrsne kvalifikatore a decay dodatno pretvara polje u pokazivac

static_assert(std::same_as<std::remove_cvref_t<const int&>, int>);
static_assert(std::same_as<std::remove_cvref_t<volatile int&&>, int>);
static_assert(std::same_as<std::remove_cvref_t<const int* const&>, const int*>);
static_assert(std::same_as<std::remove_cvref_t<const char(&)[4]>,  char[4]>);
static_assert(std::same_as<std::decay_t<const char(&)[4]>, const char*>);


// 2. concept prihvaca cjelobrojne tipove osim bool i ogranicava funkciju twice

template <typename T>
concept IntegerNotBool = std::integral<std::remove_cvref_t<T>> && !std::same_as<std::remove_cvref_t<T>, bool>;

template <IntegerNotBool T>
constexpr auto twice(T x){
    return x + x;
}

static_assert(IntegerNotBool<int>);
static_assert(IntegerNotBool<const unsigned&>);
static_assert(!IntegerNotBool<bool>);
static_assert(!IntegerNotBool<const bool&>);
static_assert(!IntegerNotBool<double>);
static_assert(twice(7) == 14);
static_assert(twice(3u) == 6u);


int main(){


    return 0;
}
