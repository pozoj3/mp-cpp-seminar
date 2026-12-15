#include <type_traits>


// 1. skidanje referenci i vrsnih kvalifikatora omogucuje usporedbu osnovnih tipova

template <typename T, typename U>
constexpr bool same_unqualified_v = std::is_same<std::remove_cv_t<std::remove_reference_t<T> >, std::remove_cv_t<std::remove_reference_t<U> > >::value;

static_assert(same_unqualified_v<const int&, volatile int&&>, "isti osnovni tip");
static_assert(same_unqualified_v<int* const, int*>, "const pokazivac");
static_assert(!same_unqualified_v<const int*, int*>, "const na tipu iza pokazivaca");


// 2. specijalizacije varijabilnog predloska broje tocna podudaranja tipa u paketu

template <typename T, typename ... Ts>
constexpr std::size_t count_type_v;

template <typename T, typename U, typename ... Ts>
constexpr std::size_t count_type_v<T, U, Ts...> = std::is_same<T, U>::value + count_type_v<T, Ts...>;

template <typename T>
constexpr std::size_t count_type_v<T> = 0;


static_assert(count_type_v<int> == 0, "prazan pack");
static_assert(count_type_v<int, int, double, int> == 2, "duplikati");
static_assert(count_type_v<int, const int, int&> == 0, "tocno podudaranje");


// 3. uvjeti nad prilagodjenim tipom ostavljaju jedan overload za integralne ili ostale tipove

template <typename T, typename  std::enable_if_t<std::is_integral<std::decay_t<T> >::value, int> = 0>
std::true_type type_kind(T&&){
    return {};
}

template <typename T,  std::enable_if_t<!std::is_integral<std::decay_t<T> >::value, int> = 0>
std::false_type type_kind(T&&){
    return {};
}

static_assert(decltype(type_kind(42))::value, "int");
static_assert(decltype(type_kind(std::declval<const int&>()))::value, "const int lvalue");
static_assert(!decltype(type_kind(3.14))::value, "double");
static_assert(!decltype(type_kind("abc"))::value, "string literal");


int main() {
    return 0;
}
