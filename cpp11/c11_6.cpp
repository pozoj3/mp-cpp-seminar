#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cassert>


// 1. prazna klasa predstavlja paket tipova a duljina se dobiva bez rekurzije

template <typename ... Ts>
struct typelist{};

template<typename TL>
struct length;

template <typename ... Ts>
struct length<typelist<Ts...> >: std::integral_constant<std::size_t, sizeof...(Ts)>{};

typedef typelist<char, short, int, double> tl;

static_assert(length<tl>::value == 4, "");
static_assert(length<typelist<> >::value == 0, "");


// 2. rekurzivni odabir izdvaja tip na indeksu i prijavljuje indeks izvan granica

template<typename TL, std::size_t I>
struct type_at{};

template<typename T, typename ... Ts>
struct type_at<typelist<T, Ts...>, 0>{
    typedef T type;
};

template<typename T, std::size_t I, typename ... Ts>
struct type_at<typelist<T, Ts...>, I>{
    typedef typename type_at<typelist<Ts...>, I - 1>::type type;
};

template<std::size_t I>
struct type_at<typelist<>, I>{
    static_assert( I != I, "type_at: index out of range");

};

static_assert(std::is_same<type_at<tl, 0>::type, char>::value, "");
static_assert(std::is_same<type_at<tl, 3>::type, double>::value, "");


// 3. pretraga vraca prvo podudaranje tipa ili negativnu jedinicu ako podudaranja nema

template <typename TL, typename U, int I = 0>
struct index_of;

template <typename U, typename ...Ts, int I>
struct index_of<typelist<U, Ts...>, U, I> : std::integral_constant<int, I>{};

template <typename T, typename U, typename ...Ts, int I>
struct index_of<typelist<T, Ts...>, U, I> : index_of<typelist<Ts...>, U, I + 1 >{};

template<typename U, int I>
struct index_of<typelist<>, U, I> : std::integral_constant<int, -1>{};


static_assert(index_of<tl, char>::value == 0, "");
static_assert(index_of<tl, int>::value == 2, "");
static_assert(index_of<tl, float>::value == -1, "");
static_assert(index_of<typelist<>, int>::value == -1, "");


// 4. raspakiravanje paketa dodaje jedan tip ili spaja dvije liste tipova

template<typename TL, typename U>
struct append;

template <typename U, typename ...Ts>
struct append<typelist<Ts...>, U>{
    typedef typelist<Ts..., U> type;
};

template <typename ...Us, typename ...Ts>
struct append<typelist<Ts...>, typelist<Us...> >{
    typedef typelist<Ts..., Us...> type;
};

static_assert(std::is_same<append<tl, float>::type, typelist<char, short, int, double, float> >::value, "");
static_assert(std::is_same<append<typelist<>, int>::type, typelist<int> >::value, "");
static_assert(std::is_same<append<typelist<int, double>, typelist<bool, char> >::type,
                           typelist<int, double, bool, char> >::value, "");
static_assert(std::is_same<append<tl, typelist<> >::type, tl>::value, "");


// 5. detekcija const metode provjerava moze li se njezin rezultat pretvoriti u tip za velicinu

template <typename T>
struct has_size_method_impl{
    template <typename U>
    static auto test(int) -> typename std::is_convertible<decltype(std::declval<const U>().size()), std::size_t>::type;
    template <typename U>
    static auto test(...) -> std::false_type;

    static const bool value = decltype(test<T>(0))::value;
};

template <typename T>
struct has_size_method : std::integral_constant<bool, has_size_method_impl<T>::value>{};

struct S1 { std::size_t size() const { return 0; } };
struct S2 { int size; };                               
struct S3 { std::size_t size() { return 0; } };        
struct S4 { int size() const { return 0; } };          
struct S5 { std::string size() const { return ""; } }; 

static_assert(has_size_method<S1>::value, "");
static_assert(!has_size_method<S2>::value, "");
static_assert(!has_size_method<S3>::value, "");
static_assert(has_size_method<S4>::value, "");
static_assert(!has_size_method<S5>::value, "");
static_assert(!has_size_method<int>::value, "");
static_assert(has_size_method<std::vector<int> >::value, "");    
static_assert(has_size_method<std::string>::value, "");


// 6. nekvalificirani poziv zamjene dopusta standardni overload i pronalazak korisnickog overloada

using std::swap;
template <typename T>
struct is_swappable{
    template <typename U>
    static auto test(int) -> decltype(swap(std::declval<U&>(), std::declval<U&>()), std::true_type());
    template <typename U>
    static std::false_type test(...);

    static const bool value = decltype(test<T>(0))::value;
};


// 7. rekurzivni euklidov algoritam racuna najveci zajednicki djelitelj

constexpr long long to_postive(long long n){
    return n >=0 ? n : -n;
}

constexpr long long gcd(long long n, long long m){
    return m != 0 ? gcd(m, n % m) : to_postive(n);
}

static_assert(gcd(12, 18) == 6, "");
static_assert(gcd(-12, 18) == 6, "");
static_assert(gcd(0, 5) == 5, "");
static_assert(gcd(0, 0) == 0, "");


// 8. najmanji zajednicki visekratnik racuna se preko djelitelja uz obradu nultog ulaza

constexpr long long lcm(long long n, long long m){
    return n && m ? to_postive(n) / gcd(n, m) * to_postive(m)  : 0;
}

static_assert(lcm(4, 6) == 12, "");
static_assert(lcm(0, 5) == 0, "");


// 9. rekurzivna provjera djelitelja odredjuje prostost i moze se koristiti kao konstantni izraz

constexpr bool is_prime_from(long long n, long long d) {
    return d * d > n   ? true
         : n % d == 0  ? false
         : is_prime_from(n, d + 1);
}

constexpr bool is_prime(long long n) {
    return n >= 2 && is_prime_from(n, 2);
}

static_assert(!is_prime(0), "");
static_assert(!is_prime(1), "");
static_assert(is_prime(2), "");
static_assert(is_prime(97), "");
static_assert(!is_prime(91), "");
static_assert(is_prime(9973), "");
static_assert(!is_prime(-7), "");

template <int N> struct Tag { static const int value = N; };
static_assert(Tag<gcd(84, 36)>::value == 12, "");


int main(){


    return 0;
}
