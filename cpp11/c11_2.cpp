#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>


// 1. provjere razlikuju deklarirani tip imena od tipa izraza i cuvaju reference gdje je potrebno

int x = 0; const int cx = 0; int& rx = x; int arr[3]; int f(); int& g();

static_assert(std::is_same<decltype(x),    int   >::value, "");
static_assert(std::is_same<decltype((x)),  int&   >::value, "");
static_assert(std::is_same<decltype(cx),   const int   >::value, "");
static_assert(std::is_same<decltype(rx),  int&    >::value, "");
static_assert(std::is_same<decltype(arr[0]), int& >::value, "");
static_assert(std::is_same<decltype(f()), int    >::value, "");
static_assert(std::is_same<decltype(g()),   int&  >::value, "");
static_assert(std::is_same<decltype(x + 1), int  >::value, "");
static_assert(std::is_same<decltype(arr),   int[3]  >::value, "");


// 2. valjanost zbrajanja odredjuje izbor pomocnog overloada bez stvarnog izracunavanja izraza

template <typename T, typename U>
struct can_add_helper{
    template<typename A, typename B>
    static auto test(int) -> decltype(std::declval<A>() + std::declval<B>(), std::true_type());
    template <typename A, typename B>
    static std::false_type test(...);


    static const bool value = (decltype(test<T,U>(0))::value);
};

template <typename T, typename U>
struct can_add : std::integral_constant<bool, can_add_helper<T, U>::value>{};

static_assert(can_add<int, double>::value, "");
static_assert(can_add<std::string, const char*>::value, "");
static_assert(!can_add<std::string, int>::value, "");
static_assert(!can_add<int*, int*>::value, "");
static_assert(can_add<int*, int>::value, "");


// 3. uvjeti ukljucuju samo overload prikladan za integralni pomican ili ostali tip

template <typename T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
std::string describe(T){ return "integral";};

template <typename T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
std::string describe(T){ return "floating";};

template <typename T, typename std::enable_if<!std::is_arithmetic<T>::value, int>::type = 0>
std::string describe(T){ return "other";};


// 4. detekcija izraza umetanja u izlazni tok provjerava podrzava li tip ispis

template <typename T>
struct is_streamable_helper{
    template <typename U>
    static auto test(int)
        -> decltype(std::declval<std::ostream&>() << std::declval<const U&>(), std::true_type());

    template <typename U>
    static std::false_type test(...);

    static const bool value = (decltype(test<T>(0))::value);

};

template <typename T>
struct is_streamable : std::integral_constant<bool, is_streamable_helper<T>::value> {};


struct NoStream {};
struct WithStream {};
std::ostream& operator<<(std::ostream& o, const WithStream&) { return o; }

static_assert(is_streamable<int>::value, "");
static_assert(is_streamable<std::string>::value, "");
static_assert(is_streamable<WithStream>::value, "");
static_assert(!is_streamable<NoStream>::value, "");
static_assert(!is_streamable<std::vector<int> >::value, "");


int main(){

    std::cout<< describe(5) << " " << describe(2.5) << " " << describe(std::string("x")) << std::endl;


    return 0;
}
