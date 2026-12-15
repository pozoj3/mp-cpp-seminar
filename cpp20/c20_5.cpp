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
#include <iostream>


// 1. consteval trazi da se zbroj znamenki izracuna pri kompilaciji

consteval unsigned digit_sum(unsigned n){
    unsigned sum = 0;
    while(n){
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

static_assert(digit_sum(0) == 0);
static_assert(digit_sum(1234) == 10);
int result = digit_sum(99); 


// 2. constinit trazi konstantnu inicijalizaciju ali dopusta kasnije mijenjanje varijable

constexpr unsigned digit_sum2(unsigned n){
    unsigned sum = 0;
    while(n){
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

namespace MojProstor{
    constinit int counter = digit_sum(1234);

    constinit int counter2 = digit_sum2(1234);
};


// 3. constexpr vector i iteratori sluze kao privremeni radni prostor tijekom konstantnog izracuna

constexpr int sum_squares(int n){
    if(n <= 0) return 0;
    std::vector<int> veky;
    veky.reserve(n);

    for(int i = 1; i <= n; ++i)
        veky.push_back(i * i);

    int sum = 0;

    for(auto it = veky.begin(); it!= veky.end(); ++it)
        sum += *it;

    return sum;
}

static_assert(sum_squares(0) == 0);
static_assert(sum_squares(-3) == 0);
static_assert(sum_squares(3) == 14);
static_assert(sum_squares(5) == 55);

int main(){

    unsigned n;
    std::cin >> n;


    MojProstor::counter += 5;
    MojProstor::counter2 += 2;

    return 0;
}
