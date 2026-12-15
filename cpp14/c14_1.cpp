#include <cstddef>


// 1. lokalni brojac i petlja u konstantnoj funkciji broje pojavljivanja znaka

constexpr std::size_t count_char(const char* str, const char c){
    std::size_t br = 0;
    for(std::size_t i = 0; str[i] != '\0'; ++i)
        if(str[i] == c) ++br;
    return br;
}

static_assert(count_char("banana", 'a') == 3, "vise pojavljivanja");
static_assert(count_char("banana", 'x') == 0, "znaka nema");
static_assert(count_char("", 'a') == 0, "prazan string");
static_assert(count_char("a", '\0') == 0, "terminator se ne broji");


// 2. petlja pretvara binarni tekst u broj postupnim mnozenjem akumulatora s dva

constexpr unsigned long long binary(const char* bits){
    if(*bits == '\0') return 0;
    unsigned long long acc = 0;
    for(std::size_t i = 0; bits[i] != '\0'; ++i){
        acc = 2 * acc + (bits[i] - '0');
    }
    return acc;
}

static_assert(binary("") == 0, "prazan zapis");
static_assert(binary("0") == 0, "nula");
static_assert(binary("000101") == 5, "vodece nule");
static_assert(binary("101010") == 42, "vise bitova");


int main(){


    return 0;
}
