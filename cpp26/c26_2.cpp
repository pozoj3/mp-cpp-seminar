#include <cstddef>
#include <type_traits>
#include <utility>
#include <tuple>
#include <concepts>
#include <string_view>
#include <cassert>


// 1. structured binding pack raspakira polja a fold ih zbraja od nule

template <typename T>
constexpr auto sum_fields(const T& object){
    const auto& [...ts] = object;
    return (0 + ... + ts);
}


struct Point3 { int x, y, z; };

static_assert(sum_fields(Point3{2, -1, 4}) == 5);
static_assert(sum_fields(std::tuple{3, 5}) == 8);
static_assert(sum_fields(std::tuple<>{}) == 0);


// 2. srednji pack izostavlja prvi i zadnji element tuplea
template <typename Tuple>
constexpr auto sum_middle(Tuple tuple){
    auto [prvi, ...sredina, zadnji] = tuple;

    return (0 + ... + sredina);
}

static_assert(sum_middle(std::tuple{2, 9}) == 0);
static_assert(sum_middle(std::tuple{2, 3, 4, 9}) == 7);
static_assert(sum_middle(std::tuple{2, -3, 4, 9}) == 1);


int main(void){

    return 0;
}
