#include <type_traits>
#include <cstddef>
#include <tuple>
#include <iostream>
#include <string>
#include <vector>


// 1. rekurzivne konstantne funkcije racunaju faktorijel i potenciju i mogu odrediti velicinu polja

constexpr unsigned long long factorial(unsigned long long n){
    return (n == 0 || n == 1) ? 1 : n * factorial(n-1);
}

constexpr long long power(long long b, unsigned long long e){
    return (e == 0) ? 1 : b * power(b, e - 1);
}

static_assert(factorial(0) == 1, "");
static_assert(factorial(10) == 3628800, "");
static_assert(power(2, 10) == 1024, "");
static_assert(power(-3, 3) == -27, "");
int polje[factorial(4)];


// 2. rekurzija prolazi kroz znakove do nul znaka i racuna duljinu ili broj trazenih znakova

constexpr std::size_t str_length(const char* str){
    return *str == '\0' ? 0 : 1 + str_length(str + 1);
}

constexpr unsigned int count_char(const char* s, const char c){
    return *s == '\0' ? 0 : (*s == c) + count_char(s + 1, c);
}

static_assert(str_length("") == 0, "");
static_assert(str_length("metaprogramiranje") == 17, "");
static_assert(count_char("mississippi", 's') == 4, "");


// 3. znamenke tekstualnog binarnog zapisa pretvaraju se u broj pomocu konstantnih funkcija

constexpr long long binary(const char* br, std::size_t n = 0){
    return *br == '\0' ? 0 : power(2, str_length(br) - 1) * (*br - '0') + binary(br + 1, n + 1);
}

constexpr long long binaryH(const char* br, long long acc = 0){
    return *br == '\0' ? acc : binaryH(br + 1, 2* acc + (*br - '0'));
}

static_assert(binary("0") == 0, "");
static_assert(binary("1011") == 11, "");
static_assert(binaryH("0101") == 5, "");
static_assert(binary("11111111") == 255, "");


// 4. konstantni konstruktor i metode omogucuju racunanje povrsine i skaliranja pri kompilaciji

struct Rect{
    int w,h;
    constexpr Rect(int _w, int _h) : w(_w), h(_h) {}
    constexpr int area() const { return w * h; }
    constexpr Rect scaled(int k) const { return Rect(w*k, h*k); }
};

constexpr Rect r(2, 3);
static_assert(r.area() == 6, "");
static_assert(r.scaled(2).area() == 24, "");
int polje2[Rect(4, 5).area()];

template <int N> struct Tag { static const int value = N; };
static_assert(Tag<r.scaled(3).area()>::value == 54, "");


int main(int argc, char* argv[]){
    int a = argc > 1 ? std::stoi(argv[1]) : 5;
    int b = argc > 2 ? std::stoi(argv[2]) : 2;

    std::cout << factorial(a) << ' ' << power(b, a) << std::endl;

    return 0;
}
