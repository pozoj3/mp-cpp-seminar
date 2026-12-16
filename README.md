# Metaprogramiranje u C++-u i drugdje

**Petar Grubić, 2026., PMF Matematika, Zagreb**

Ovaj repozitorij sadrži mnoge male primjere i zadatke vezane uz metaprogramiranje u C++-u kroz razne standarde. Ovo nije jedan veliki program ili neka smislena aplikacija, nego samo primjeri kroz koje sam vježbao ovo gradivo. Gotovo svi zadatci imaju i testove te neko kratko objašnjenje, koje nije baš dovoljno da se shvati o čemu se točno radi. Zato [ovdje](https://mp-seminar.fly.dev) i na početnoj stranici repozitorija možete naći poveznicu na web stranicu ovog seminara koja detaljno prolazi kroz većinu tipova zadataka koji se nalaze ovdje, a površno prolazi kroz neke manje bitne primjere i kroz druge programske jezike. Također, ovdje se nalazi i [prezentacija](prezentacija.pdf) koja prati primarno web stranicu, ali i ovaj kod.

Dalje slijede informacije o strukturi ovog repozitorija i upute za kompiliranje i pokretanje koda.

---

## Struktura repozitorija

- [`cpp98`](cpp98) — osnovni *traitovi* (`integral_constant`, `identity`, `remove_pointer`, `is_convertible`), rekurzivni izračuni, pretprocesorski makroi (`STATIC_ASSERT`, X-makroi) i C++98 lista tipova (`typelist`).
- [`cpp11`](cpp11) — varijadički predlošci i paketi tipova, `decltype` / `std::declval`, SFINAE (`std::enable_if`), osnovne `constexpr` funkcije, savršeno prosljeđivanje (`std::forward`) i varijadički `typelist`.
- [`cpp14`](cpp14) — proširene `constexpr` funkcije (petlje i lokalne varijable), varijabilni predlošci (`_v`), `decltype(auto)`, generičke lambde s *init*-hvatanjem i `std::index_sequence`.
- [`cpp17`](cpp17) — `if constexpr`, *fold* izrazi, `std::invoke` i `std::apply`, detekcija izraza preko `std::void_t`, `template <auto N>`, CTAD i `constexpr` lambde.
- [`cpp20`](cpp20) — koncepti (`concept`, `requires`, supsumcija ograničenja), predložne lambde, `consteval`, `constinit`, `constexpr std::vector` i strukturni vrijednosni parametri predložaka (`fixed_string`).
- [`cpp26`](cpp26) — indeksiranje paketa (`Ts...[I]`), *structured binding pack*, `constexpr` iznimke (`try` / `throw` / `catch`) i statičke refleksije (`^^`, `[: :]`, `<meta>`).
- [`primjeri`](primjeri) — cjeloviti usporedni primjeri koji u jednoj datoteci prate evoluciju istog zadatka kroz više standarda (pomoću `#if __cplusplus` direktiva):
  - [`primjeri/dinosaur.cpp`](primjeri/dinosaur.cpp) — ispis članova klase `Dinosaur` od C++98 do C++26 (prikazano u glavnom tekstu seminara).
  - [`primjeri/apply.cpp`](primjeri/apply.cpp) — raspakiravanje `std::tuple` i poziv funkcije (`apply`) od C++11 do C++26 (prikazano na stranici *Kod*).

---

## Kompiliranje i pokretanje

Sve datoteke su samostalni C++ programi — iz korijena repozitorija dovoljno je kompilirati odabranu datoteku odgovarajućom opcijom standarda i pokrenuti nastali binarni program.

### 1. GCC (`g++`) — Linux / macOS / WSL

Za zadatke iz mapa `cpp98` do `cpp20` postavi `-std=c++XX` prema nazivu mape:

```bash
# Primjeri za pojedine standarde
g++ -std=c++98 -Wall -Wextra -pedantic cpp98/c98_5.cpp -o /tmp/c98_5 && /tmp/c98_5
g++ -std=c++11 -Wall -Wextra -pedantic cpp11/c11_3.cpp -o /tmp/c11_3 && /tmp/c11_3
g++ -std=c++14 -Wall -Wextra -pedantic cpp14/c14_1.cpp -o /tmp/c14_1 && /tmp/c14_1
g++ -std=c++17 -Wall -Wextra -pedantic cpp17/c17_4.cpp -o /tmp/c17_4 && /tmp/c17_4
g++ -std=c++20 -Wall -Wextra -pedantic cpp20/c20_5.cpp -o /tmp/c20_5 && /tmp/c20_5
```

Za usporedne datoteke u mapi `primjeri/` kod automatski uključuje sve verzije do odabranog standarda:

```bash
# apply.cpp (radi od C++11 do C++26)
g++ -std=c++20 -Wall -Wextra -pedantic primjeri/apply.cpp -o /tmp/apply && /tmp/apply

# dinosaur.cpp (radi od C++98 do C++20 na svakom standardnom prevoditelju)
g++ -std=c++20 -Wall -Wextra -pedantic primjeri/dinosaur.cpp -o /tmp/dinosaur && /tmp/dinosaur
```

### 2. Clang (`clang++`)

Naredbe su praktički iste kao za GCC:

```bash
clang++ -std=c++20 -Wall -Wextra -pedantic cpp20/c20_2.cpp -o /tmp/c20_2 && /tmp/c20_2
clang++ -std=c++20 -Wall -Wextra -pedantic primjeri/apply.cpp -o /tmp/apply && /tmp/apply
```

### 3. Microsoft Visual C++ (MSVC / `cl`) — Windows

Iz *Developer Command Prompt for VS* (ili PowerShella s učitanim VS okruženjem):

```bat
cl /EHsc /W4 /std:c++20 /Zc:__cplusplus cpp20\c20_2.cpp
c20_2.exe

cl /EHsc /W4 /std:c++20 /Zc:__cplusplus primjeri\apply.cpp
apply.exe
```

> **Napomena za MSVC:** Zastavica `/Zc:__cplusplus` je **važna** za `primjeri/apply.cpp` i `primjeri/dinosaur.cpp`, jer MSVC bez nje postavlja makro `__cplusplus` na stari `199711L` pa se `#if __cplusplus >= ...` blokovi za novije standarde ne bi uključili. Također, MSVC ne podržava čisti C++98 način rada (`/std:c++14` je najniža opcija).

---

### 4. Posebne napomene za C++26 i refleksije (`cpp26/`, `primjeri/`)

Budući da je **C++26** najnoviji standard, podrška za pojedine značajke još ovisi o vrlo novim verzijama prevoditelja:

- **Indeksiranje paketa (`c26_1.cpp`), *structured binding pack* (`c26_2.cpp`), `constexpr` iznimke (`c26_3.cpp`) i `primjeri/apply.cpp` pod C++26:**
  - **GCC 15+** ili **Clang 19+**:
    ```bash
    g++ -std=c++26 -Wall -Wextra cpp26/c26_1.cpp -o /tmp/c26_1 && /tmp/c26_1
    clang++ -std=c++26 -Wall -Wextra cpp26/c26_1.cpp -o /tmp/c26_1 && /tmp/c26_1
    ```
  - **MSVC** (novije verzije Visual Studija): `/std:c++latest /Zc:__cplusplus` (ovisno o tome koje su C++26 značajke implementirane u vašoj verziji).

- **Statičke refleksije (`<meta>`, `^^`, `[: :]`, `template for`) — `cpp26/c26_4.cpp` i C++26 dio u `primjeri/dinosaur.cpp`:**
  - Ove datoteke zahtijevaju prevoditelj s podrškom za P2996 (*Reflection for C++26*) i P1306 (*Expansion Statements*), npr. **GCC 16** (ili razvojnu verziju GCC-a / Clang P2996 granu) uz dodatnu zastavicu `-freflection`:
    ```bash
    g++ -std=c++26 -freflection cpp26/c26_4.cpp -o /tmp/c26_4 && /tmp/c26_4
    g++ -std=c++26 -freflection primjeri/dinosaur.cpp -o /tmp/dinosaur26 && /tmp/dinosaur26
    ```
  - Ako nemate lokalno instaliran prevoditelj s podrškom za C++26 refleksije, `cpp26/c26_4.cpp` i `primjeri/dinosaur.cpp` možete najlakše isprobati u pregledniku putem [Compiler Explorera (godbolt.org)](https://godbolt.org/) odabirom *GCC trunk* ili *Clang (P2996)* uz `-std=c++26 -freflection`.
