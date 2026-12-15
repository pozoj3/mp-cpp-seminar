#include "c98_0.h"


// 1. dva zapisa rekurzivno racunaju potenciju a negativni eksponent ostaje nepodrzan

template <int Base, int Exp, bool Negative = (Exp < 0)>
struct power : integral_constant<int, Base * power<Base, Exp - 1>::value>{};

template <int Base>
struct power<Base, 0, false> : integral_constant<int, 1> {};

template <int Base, int Exp>
struct power<Base, Exp, true>;

template <int Base, int Exp, bool Negative = (Exp < 0)>
struct power2{
    enum {value = Base * power2<Base, Exp -1>::value};
};

template <int Base>
struct power2<Base, 0, false>{
    enum {value = 1};
};

template <int Base, int Exp>
struct power2<Base, Exp, true>;

int f(const int& x) { return x;}


// 2. rekurzija zbraja prethodna dva clana uz dvije pocetne specijalizacije

template <int N>
struct fibonacci : integral_constant<int, fibonacci<N-1>::value + fibonacci<N-2>::value>{};

template <>
struct fibonacci<0> : integral_constant<int, 0>{};

template <>
struct fibonacci<1> : integral_constant<int, 1>{};


// 3. cjelobrojno dijeljenje s dva broji eksponent najvece potencije dvojke koja ne prelazi broj

template<int N, bool Valid = (N>=1)>
struct log2 : integral_constant<int, 1 + log2<N/2>::value>{};

template<int N>
struct log2<N, false>;

template<>
struct log2<1, true> : integral_constant<int, 0>{};


// 4. euklidov algoritam racuna najveci zajednicki djelitelj nakon normalizacije predznaka

template <int N>
struct is_negative : integral_constant<bool, (N < 0)>{};

template <int N>
struct to_positive : integral_constant<int, is_negative<N>::value ? -N : N>{};


template <int A, int B>
struct gcd_impl : gcd_impl<B, A % B>{};


template <int A>
struct gcd_impl<A, 0> : integral_constant<int, A>{};

template <int A, int B>
struct gcd : gcd_impl<to_positive<A>::value, to_positive<B>::value>{};


// 5. najmanji zajednicki visekratnik racuna se preko djelitelja uz poseban slucaj dviju nula

template<int A, int B>
struct lcm : integral_constant<int, to_positive<A>::value / gcd<A, B>::value * to_positive<B>::value >{};

template <>
struct lcm<0, 0> : integral_constant<int, 0>{};


// 6. odabir tipa i bazne specijalizacije zaustavljaju rekurzivno racunanje faktorijela

template <int N>
struct fact_step : integral_constant<int, N * fact_step<N-1>::value >{};
template <>
struct fact_step<1> : integral_constant<int, 1>{};
template <>
struct fact_step<0> : integral_constant<int, 1>{};

template <int N>
struct fact{
    static const int value = if_<(N<=1), integral_constant<int, 1>, fact_step<N> >::type::value;       
};
int x = fact<5>::value;


// 7. decimalne znamenke binarnog zapisa pretvaraju se u broj a nevaljana znamenka nema implementaciju

template <int N>
struct num_digits : integral_constant<int, 1 + num_digits<N/10>::value>{};

template <>
struct num_digits<0> : integral_constant<int, 0>{};

template <int N, bool Valid = ((N%10) <= 1)>
struct binary : integral_constant<int, (N%10) + 2 * binary<N/10>::value>{};

template <>
struct binary<0> : integral_constant<int, 0>{};

template <int N>
struct binary<N, false>;


// 8. rekurzivne provjere djelitelja odredjuju prostost uz posebne slucajeve nule i jedinice

template <int N, int D>
struct divides : integral_constant<bool, ((N%D) == 0)>{};

template <int N, int D, bool Valid = (D*D <= N)>
struct is_prime_impl : if_<(divides<N,D>::value), false_type, is_prime_impl<N, D+1> >::type{};

template <int N, int D>
struct is_prime_impl<N, D, false> : true_type {};


template <int N, bool Valid = (N>1)>
struct is_prime : is_prime_impl<N, 2>{}; 

template <int N>
struct is_prime<N, false>;

template <>
struct is_prime<0, false> : false_type{};

template <>
struct is_prime<1, false> : false_type{};


int main(){

    STATIC_ASSERT((power<2, 10>::value == 1024));
    STATIC_ASSERT((power<7, 0>::value == 1));
    int polje[power<3, 2>::value];    
    (void)polje;
    STATIC_ASSERT((power2<2, 10>::value == 1024));
    STATIC_ASSERT((power2<7, 0>::value == 1));
    int polje2[power2<3, 2>::value];    
    (void)polje2;

    STATIC_ASSERT(fibonacci<10>::value == 55);
    STATIC_ASSERT(fibonacci<30>::value == 832040);

    STATIC_ASSERT(log2<1>::value == 0);
    STATIC_ASSERT(log2<8>::value == 3);
    STATIC_ASSERT(log2<1023>::value == 9);

    STATIC_ASSERT((gcd<12, 18>::value == 6));
    STATIC_ASSERT((gcd<-12, 18>::value == 6));
    STATIC_ASSERT((lcm<4, 6>::value == 12));

    STATIC_ASSERT(binary<0>::value == 0);
    STATIC_ASSERT(binary<1011>::value == 11);
    STATIC_ASSERT(binary<11111111>::value == 255);


    STATIC_ASSERT(!is_prime<0>::value);
    STATIC_ASSERT(!is_prime<1>::value);
    STATIC_ASSERT(is_prime<2>::value);
    STATIC_ASSERT(is_prime<9973>::value);
    STATIC_ASSERT(!is_prime<91>::value);    


    assert(f(power2<2,3>::value) == 8);
    return 0;
}
