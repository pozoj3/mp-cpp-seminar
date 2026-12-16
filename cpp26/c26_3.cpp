#include <cstddef>
#include <type_traits>
#include <utility>
#include <tuple>
#include <concepts>
#include <string_view>
#include <cassert>


// 1. constexpr iznimka se baca i hvata unutar istog izracunavanja

constexpr int safe_divide(int a, int b){
    try{
        if(b == 0)
            throw b;
        return a / b;
    }
    catch (int){
        return -1;
    }
}

static_assert(safe_divide(12, 3) == 4);
static_assert(safe_divide(12, 0) == -1);
static_assert(safe_divide(-12, 3) == -4);


// 2. neuhvacena iznimka onemogucuje konstantno izracunavanje

constexpr int unhandled() {
    throw 0;
}


#if 0
static_assert(unhandled() == 0);
#endif


int main(){
    return 0;
}
