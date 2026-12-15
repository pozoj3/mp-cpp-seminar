#ifndef CPP_SEMINAR_CPP98_C98_0_H
#define CPP_SEMINAR_CPP98_C98_0_H

#include <cstddef>
#include <cassert>


// 1. makroi spajaju imena i prijavljuju gresku pri kompilaciji ako uvjet nije ispunjen

#define SPOJI(a,b) a##b
#define CONCAT(a,b) SPOJI(a,b)

#define STATIC_ASSERT(c) void CONCAT(ime_polja_za_ovo, __LINE__)\
    (char (*)[(c) ? 1 : -1])


// 2. integralna konstanta sprema vrijednost i pripadni tip za uporabu pri kompilaciji

template <typename T, T v>
struct integral_constant{
    static const T value = v;
    typedef T value_type;
    typedef integral_constant<T, v> type;
};

template<typename T, T v>
const T integral_constant<T, v>::value;

typedef integral_constant<bool, true> true_type;
typedef integral_constant<bool, false> false_type;


// 3. pomocni predlozak iznosi zadani tip kroz ugnijezdeni alias

template <typename T>
struct identity{
    typedef T type;
};


// 4. specijalizacija prepoznaje jesu li dva tipa jednaka

template<typename T, typename U>
struct is_same : false_type {};

template<typename T>
struct is_same<T, T> : true_type {};


// 5. uvjetni predlozak odabire jedan od dva tipa prema logickoj konstanti
// a neistinita grana se ne mora stvoriti

template <bool Cond, typename A, typename B>
struct if_ : identity<A>{};

template <typename A, typename B>
struct if_<false, A, B> : identity<B>{};


#endif
