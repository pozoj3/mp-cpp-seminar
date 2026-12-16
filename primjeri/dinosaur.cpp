// primjer koji pokazuje razvoj c++ kroz povijest
// konkretno kako se mijenjalo dohvacanje clanova klase
// svi clanovi su javni i nestaticki

#include <iostream>
#include <string>

#if __cplusplus >= 201103L
#include <tuple>
#include <utility>
#endif

#if __cplusplus > 202302L
#include <meta>
#endif

struct Dinosaur {
    std::string ime;
    int masa;         // u kilogramima
    double duzina;    // u metrima
    char razdoblje;   // t = trijas, j = jura, k = kreda
};

// C++98: svako polje treba rucno navesti
void ispisi98(const Dinosaur& d, std::ostream& izlaz) {
    izlaz << "ime = " << d.ime << '\n';
    izlaz << "masa = " << d.masa << '\n';
    izlaz << "duzina = " << d.duzina << '\n';
    izlaz << "razdoblje = " << d.razdoblje << '\n';
}

#if __cplusplus >= 201103L
// C++11: polja se predaju kao paket, pomocna funkcija prolazi paket rekurzijom
template <typename T>
struct Polje {
    const char* ime;
    const T& vrijednost;
};

template <typename T>
Polje<T> polje(const char* ime, const T& vrijednost) {
    return Polje<T>{ime, vrijednost};
}

inline void ispisi_paket11(std::ostream&) {}

template <typename Prvo, typename... Ostala>
void ispisi_paket11(std::ostream& izlaz, const Prvo& prvo,
                   const Ostala&... ostala) {
    izlaz << prvo.ime << " = " << prvo.vrijednost << '\n';
    ispisi_paket11(izlaz, ostala...);
}

void ispisi11(const Dinosaur& d, std::ostream& izlaz) {
    ispisi_paket11(izlaz,
        polje("ime", d.ime), polje("masa", d.masa),
        polje("duzina", d.duzina),
        polje("razdoblje", d.razdoblje));
}
#endif

#if __cplusplus >= 201402L
// C++14: index_sequence omogucuje prolaz kroz elemente tuplea
template <typename Tuple, std::size_t... Is>
void ispisi_tuple14(const Tuple& t, const char* const* imena,
                   std::ostream& izlaz, std::index_sequence<Is...>) {
    int redoslijed[] = {
        0, ((izlaz << imena[Is] << " = " << std::get<Is>(t) << '\n'), 0)...
    };
    (void)redoslijed;
}

void ispisi14(const Dinosaur& d, std::ostream& izlaz) {
    const auto vrijednosti = std::tie(d.ime, d.masa, d.duzina, d.razdoblje);
    const char* const imena[] = {"ime", "masa", "duzina", "razdoblje"};
    ispisi_tuple14(vrijednosti, imena, izlaz, std::make_index_sequence<4>{});
}
#endif

#if __cplusplus >= 201703L
// C++17: std::apply raspakira tuple, a fold zamjenjuje rekurziju
void ispisi17(const Dinosaur& d, std::ostream& izlaz) {
    const auto polja = std::make_tuple(
        polje("ime", d.ime), polje("masa", d.masa),
        polje("duzina", d.duzina),
        polje("razdoblje", d.razdoblje));

    std::apply([&izlaz](const auto&... p) {
        ((izlaz << p.ime << " = " << p.vrijednost << '\n'), ...);
    }, polja);
}
#endif

#if __cplusplus >= 202002L
// C++20: concept unaprijed trazi da se tip vrijednosti moze ispisati
template <typename T>
concept Ispisivo = requires(std::ostream& izlaz, const T& vrijednost) {
    izlaz << vrijednost;
};

template <Ispisivo... Ts>
void ispisi_paket20(std::ostream& izlaz, const Polje<Ts>&... polja) {
    ((izlaz << polja.ime << " = " << polja.vrijednost << '\n'), ...);
}

void ispisi20(const Dinosaur& d, std::ostream& izlaz) {
    ispisi_paket20(izlaz,
        polje("ime", d.ime), polje("masa", d.masa),
        polje("duzina", d.duzina),
        polje("razdoblje", d.razdoblje));
}
#endif

#if __cplusplus > 202302L
// C++26: refleksija sama pronalazi polja i njihova imena
template <typename T>
void ispisi26(const T& objekt, std::ostream& izlaz) {
    template for (constexpr auto clan : std::define_static_array(
        std::meta::nonstatic_data_members_of(
            ^^T, std::meta::access_context::current()))) {
        izlaz << std::meta::identifier_of(clan)
              << " = " << objekt.[:clan:] << '\n';
    }
}
#endif

int main() {
    const Dinosaur d = {"Borealopelta", 1300, 5.5, 'k'};

    std::cout << "C++98\n";
    ispisi98(d, std::cout);
#if __cplusplus >= 201103L
    std::cout << "C++11\n";
    ispisi11(d, std::cout);
#endif
#if __cplusplus >= 201402L
    std::cout << "C++14\n";
    ispisi14(d, std::cout);
#endif
#if __cplusplus >= 201703L
    std::cout << "C++17\n";
    ispisi17(d, std::cout);
#endif
#if __cplusplus >= 202002L
    std::cout << "C++20\n";
    ispisi20(d, std::cout);
#endif
#if __cplusplus > 202302L
    std::cout << "C++26\n";
    ispisi26(d, std::cout);
#endif
}
