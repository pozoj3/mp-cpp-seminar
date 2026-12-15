#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <cassert>


// 1. rekurzija i operator za velicinu paketa daju broj tipova ukljucujuci prazan paket

template <typename ... Ts>
struct count;

template <>
struct count<> : std::integral_constant<std::size_t, 0> {};

template <typename T, typename ... Ts>
struct count<T, Ts...> : std::integral_constant<std::size_t, 1 + count<Ts...>::value >{};

static_assert(count<>::value == 0, "");
static_assert(count<int, char, double>::value == 3, "");
static_assert(count<int, int, int, int>::value == 4, "");

template <typename... Ts>
struct pack_size : std::integral_constant<std::size_t, sizeof...(Ts)> {};

static_assert(count<int, bool>::value == pack_size<int, bool>::value, "");
static_assert(count<>::value == pack_size<>::value, "");


// 2. usporedba susjednih tipova provjerava jesu li svi tipovi u paketu jednaki

template <typename ... Ts>
struct all_same : std::true_type{};

template <typename ... Ts, typename T, typename U>
struct all_same<T, U, Ts...> : std::conditional<std::is_same<T, U>::value, std::integral_constant<bool, all_same<U, Ts...>::value > , std::false_type>::type {};

static_assert(all_same<>::value, "");
static_assert(all_same<int>::value, "");
static_assert(all_same<int, int, int>::value, "");
static_assert(!all_same<int, int, const int>::value, "");
static_assert(!all_same<int, char>::value, "");


// 3. rekurzivni logicki uvjet provjerava pojavljuje li se zadani tip u paketu

template <typename T, typename ... Ts>
struct contains : std::false_type{};

template <typename T, typename F, typename ... Ts>
struct contains<T, F, Ts...> : std::conditional<
    std::is_same<T, F>::value,
    std::true_type,
    contains<T, Ts...>
    >::type{};


static_assert(contains<int, char, int, double>::value, "");
static_assert(!contains<float, char, int, double>::value, "");
static_assert(!contains<int>::value, "");


// 4. rekurzivna usporedba velicina tipova odabire najvecu velicinu uz ispravan bazni slucaj

template <typename T, typename ... Ts>
struct max_sizeof : std::conditional<
    (sizeof(T) >= max_sizeof<Ts...>::value),
    std::integral_constant<std::size_t, sizeof(T)>,
    max_sizeof<Ts...> 
    >::type{};

template <typename T>
struct max_sizeof<T> : std::integral_constant<std::size_t, sizeof(T)>{};

static_assert(max_sizeof<char>::value == 1, "");
static_assert(max_sizeof<char, double, int>::value == sizeof(double), "");
static_assert(max_sizeof<char, char[100], int>::value == 100, "");


// 5. rekurzivni zbroj koristi zajednicki tip kako bi podrzao razlicite tipove argumenata

template <typename T>
T sum(T x){ return x; }

template <typename T, typename ...args>
typename std::common_type<T, args...>::type sum(T x, args... rest){
    return x + sum(rest...);
}


static_assert(std::is_same<decltype(sum(1, 2, 3)), int>::value, "");
static_assert(std::is_same<decltype(sum(1, 2.5)), double>::value, "");
static_assert(std::is_same<decltype(sum(1, 2L, 'a')), long>::value, "");


// 6. generirani paket indeksa raspakirava elemente tuplea u argumente funkcije

template <std::size_t ... Is>
struct indices {};

template <std::size_t N, std::size_t ... Is>
struct make_indices : make_indices<N - 1, N - 1, Is...>{};

template <std::size_t ... Is>
struct make_indices<0, Is...>{ typedef indices<Is...> type;};

static_assert(std::is_same<make_indices<0>::type, indices<> >::value, "");
static_assert(std::is_same<make_indices<3>::type, indices<0, 1, 2> >::value, "");

template<typename F, typename Tuple, std::size_t ... Is>
auto apply_impl(F f, Tuple& t, indices<Is...>) -> decltype(f(std::get<Is>(t)...)){
    return f(std::get<Is>(t)...);
}

template<typename F, typename ...Ts>
auto apply(F f, std::tuple<Ts...>& t) -> decltype(apply_impl(f, t, typename make_indices<sizeof...(Ts)>::type())){
    return  apply_impl(f, t, typename make_indices<sizeof...(Ts)>::type());
}


int add3(int a, int b, int c) { return a + b + c; }


int main(){
    std::cout << (sum(1, 2, 3) == 6) << ' ' << (sum(1, 2.5) == 3.5) << std::endl;
    std::tuple<int, int, int> t(1, 2, 3);
    assert(apply(add3, t) == 6);
    return 0;
}
