// primjer koji pokazuje kako od C++11 do C++26, mozemo na 
// sve bolje nacine pozvati neku funckiju za svaki element tuplea
// zapravo ovo je funkcije apply, do C++17
// za C++20 i C++26 dana su neke nenuzne modifikacije

#include <cassert>
#include <cstddef>
#include <memory>
#include <tuple>
#include <type_traits> 
#include <utility>

#if __cplusplus >= 201703L
#include <functional>
#endif

int zbroji(int a, int b) { return a + b; }
int& vrati_referencu(int& x) { return x; }
int preuzmi(std::unique_ptr<int> p) { return *p; }
int bez_argumenata() { return 7; }

// C++11: sami stvaramo paket indeksa 0, 1, ..., N-1.
namespace cpp11 {

template <std::size_t... Is>
struct indeksi {};

template <std::size_t N, std::size_t... Is>
struct napravi_indekse : napravi_indekse<N - 1, N - 1, Is...> {};

template <std::size_t... Is>
struct napravi_indekse<0, Is...> {
    typedef indeksi<Is...> type;
};

template <typename F, typename Tuple, std::size_t... Is>
auto primijeni_pomocno(F&& f, Tuple&& t, indeksi<Is...>)
    -> decltype(std::forward<F>(f)(std::get<Is>(std::forward<Tuple>(t))...)) {
    return std::forward<F>(f)(std::get<Is>(std::forward<Tuple>(t))...);
}

template <typename F, typename Tuple>
auto primijeni(F&& f, Tuple&& t)
    -> decltype(primijeni_pomocno(
        std::forward<F>(f), std::forward<Tuple>(t),
        typename napravi_indekse<
            std::tuple_size<typename std::remove_reference<Tuple>::type>::value
        >::type{})) {
    return primijeni_pomocno(
        std::forward<F>(f), std::forward<Tuple>(t),
        typename napravi_indekse<
            std::tuple_size<typename std::remove_reference<Tuple>::type>::value
        >::type{});
}

} // namespace cpp11

#if __cplusplus >= 201402L
// C++14: standardna sekvenca indeksa i decltype(auto) skracuju implementaciju
namespace cpp14 {

template <typename F, typename Tuple, std::size_t... Is>
constexpr decltype(auto) primijeni_pomocno(F&& f, Tuple&& t,
                                          std::index_sequence<Is...>) {
    return std::forward<F>(f)(std::get<Is>(std::forward<Tuple>(t))...);
}

template <typename F, typename Tuple>
constexpr decltype(auto) primijeni(F&& f, Tuple&& t) {
    constexpr std::size_t n =
        std::tuple_size<typename std::remove_reference<Tuple>::type>::value;
    return primijeni_pomocno(std::forward<F>(f), std::forward<Tuple>(t),
                            std::make_index_sequence<n>{});
}

} // namespace cpp14
#endif

#if __cplusplus >= 201703L
// C++17: std::apply vec obavlja raspakiravanje i poziv
namespace cpp17 {

template <typename F, typename Tuple>
constexpr decltype(auto) primijeni(F&& f, Tuple&& t) {
    return std::apply(std::forward<F>(f), std::forward<Tuple>(t));
}

} // namespace cpp17
#endif

#if __cplusplus >= 202002L
// C++20: requires ogranicava ulaz, a lambda drzi pomocni kod lokalno
namespace cpp20 {

template <typename T>
concept TupleSlicno = requires {
    std::tuple_size<std::remove_cvref_t<T>>::value;
};

template <typename F, TupleSlicno Tuple>
constexpr decltype(auto) primijeni(F&& f, Tuple&& t) {
    constexpr std::size_t n = std::tuple_size_v<std::remove_cvref_t<Tuple>>;

    return [&]<std::size_t... Is>(std::index_sequence<Is...>) -> decltype(auto) {
        return std::invoke(std::forward<F>(f),
                           std::get<Is>(std::forward<Tuple>(t))...);
    }(std::make_index_sequence<n>{});
}

} // namespace cpp20
#endif

#if __cplusplus > 202302L
// C++26: paket u strukturiranom vezanju daje kraci zapis kada ne treba
// premjestati elemente. Ovo nije zamjena za opci std::apply iz C++17
namespace cpp26 {

template <typename F, typename Tuple>
decltype(auto) primijeni_bez_premjestanja(F&& f, const Tuple& t) {
    const auto& [...elementi] = t;
    return std::invoke(std::forward<F>(f), elementi...);
}

} // namespace cpp26
#endif

// Svaka verzija prolazi iste slucajeve: obican poziv, referenca,
//prazan tuple i premjestanje jedinstvenog vlasnistva
int main() {
    {
        auto t = std::make_tuple(1);
        assert(cpp11::primijeni(zbroji, std::make_tuple(2, 3)) == 5);
        cpp11::primijeni(vrati_referencu, t) = 9;
        assert(std::get<0>(t) == 9);
        assert(cpp11::primijeni(bez_argumenata, std::tuple<>()) == 7);
        assert(cpp11::primijeni(preuzmi,
                               std::make_tuple(std::unique_ptr<int>(new int(42)))) == 42);
    }

#if __cplusplus >= 201402L
    {
        auto t = std::make_tuple(1);
        assert(cpp14::primijeni(zbroji, std::make_tuple(2, 3)) == 5);
        cpp14::primijeni(vrati_referencu, t) = 9;
        assert(std::get<0>(t) == 9);
        assert(cpp14::primijeni(bez_argumenata, std::tuple<>()) == 7);
        assert(cpp14::primijeni(preuzmi,
                               std::make_tuple(std::unique_ptr<int>(new int(42)))) == 42);
    }
#endif

#if __cplusplus >= 201703L
    {
        auto t = std::make_tuple(1);
        assert(cpp17::primijeni(zbroji, std::make_tuple(2, 3)) == 5);
        cpp17::primijeni(vrati_referencu, t) = 9;
        assert(std::get<0>(t) == 9);
        assert(cpp17::primijeni(bez_argumenata, std::tuple<>()) == 7);
        assert(cpp17::primijeni(preuzmi,
                               std::make_tuple(std::unique_ptr<int>(new int(42)))) == 42);
    }
#endif

#if __cplusplus >= 202002L
    {
        auto t = std::make_tuple(1);
        assert(cpp20::primijeni(zbroji, std::make_tuple(2, 3)) == 5);
        cpp20::primijeni(vrati_referencu, t) = 9;
        assert(std::get<0>(t) == 9);
        assert(cpp20::primijeni(bez_argumenata, std::tuple<>()) == 7);
        assert(cpp20::primijeni(preuzmi,
                               std::make_tuple(std::unique_ptr<int>(new int(42)))) == 42);
    }
#endif

#if __cplusplus > 202302L
    {
        assert(cpp26::primijeni_bez_premjestanja(
                   zbroji, std::make_tuple(2, 3)) == 5);
        assert(cpp26::primijeni_bez_premjestanja(
                   bez_argumenata, std::tuple<>()) == 7);
    }
#endif
}
