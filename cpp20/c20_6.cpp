#include <concepts>
#include <type_traits>
#include <utility>
#include <functional>
#include <tuple>
#include <memory>
#include <string>
#include <vector>
#include <array>
#include <cstddef>
#include <cassert>


// 1. strukturna klasa sprema znakove u javno polje pa tekst moze biti vrijednosni template argument

template <std::size_t N>
struct fixed_string{
    char data[N];

    constexpr fixed_string(const char (&text)[N]){
        for(std::size_t i = 0; i < N; ++i)
            data[i] = text[i];
    }
};

template <fixed_string Text>
struct TextTag{

    static constexpr char first = Text.data[0];

    static constexpr std::size_t size = sizeof(Text.data) - 1;
};


using Hello = TextTag<"hello">;
using Empty = TextTag<"">;

static_assert(Hello::size == 5);
static_assert(Hello::first == 'h');
static_assert(Empty::size == 0);
static_assert(Empty::first == '\0');
static_assert(std::same_as<TextTag<"abc">, TextTag<"abc">>);
static_assert(!std::same_as<TextTag<"abc">, TextTag<"abd">>);

int main(){
    return 0;
}
