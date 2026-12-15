#include <iostream>
#include <cstring>
#include <map>
#include "c98_0.h"


// 1. makro provjerava konstantni uvjet preko valjanosti deklaracije i koristi se i unutar klase

STATIC_ASSERT(sizeof(int) >= 2);           

template<typename T>
struct Box {
    STATIC_ASSERT(sizeof(T) <= 16);        
    T value;
};


// 2. naziv polja u typedef deklaraciji nosi poruku dok negativna velicina prijavljuje gresku

#define STATIC_ASSERT_MSG(c, msg) typedef char CONCAT(msg, __LINE__)\
    [(c) ? 1 : -1]

STATIC_ASSERT_MSG(sizeof(long) >= 2, LONG_IS_TOO_SMALL);


// 3. ista lista makroa gradi enumeraciju i pretvorbu njezinih vrijednosti u tekst

#define COLOR_LIST(X) \
    X(Red)            \
    X(Green)          \
    X(Blue)

#define TO_STRING(c) \
    #c

#define ZA_STRING(c) \
    case c: return TO_STRING(c);


#define ZA_ENUM(c) \
    c,


enum Color {COLOR_LIST(ZA_ENUM) color_count};

const char* to_string(Color c){
    switch (c){
        COLOR_LIST(ZA_STRING)
    };
    return "?";
}


// 4. zagrade i pomocni funkcijski tip omogucuju prosljedjivanje tipa sa zarezima u makro

#define DECLARE_MEMBER(TYPE, NAME) TYPE NAME;


template <typename T>
struct arg_type;

template <typename R, typename A>
struct arg_type<R(A)> { typedef A type;};

#define DECLARE_MEMBER2(TYPE, NAME) \
    arg_type<void TYPE>::type NAME;

struct S {
    DECLARE_MEMBER2((std::map<int, int>), m)
    DECLARE_MEMBER2((int), x)
};


// 5. makroi generiraju specijalizacije za povratni tip i najvise pet argumenata funkcije

#define PARAMS_0 typename R
#define PARAMS_1 PARAMS_0, typename T1
#define PARAMS_2 PARAMS_1, typename T2
#define PARAMS_3 PARAMS_2, typename T3
#define PARAMS_4 PARAMS_3, typename T4
#define PARAMS_5 PARAMS_4, typename T5

#define ARGS_0H 
#define ARGS_1H T1
#define ARGS_2H ARGS_1H, T2
#define ARGS_3H ARGS_2H, T3
#define ARGS_4H ARGS_3H, T4
#define ARGS_5H ARGS_4H, T5

#define ARGS_N(N) R(ARGS_##N##H)


#define TYPEDEFS_0 typedef R result_type;
#define TYPEDEFS_1 TYPEDEFS_0 typedef T1 arg1_type;
#define TYPEDEFS_2 TYPEDEFS_1 typedef T2 arg2_type;
#define TYPEDEFS_3 TYPEDEFS_2 typedef T3 arg3_type;
#define TYPEDEFS_4 TYPEDEFS_3 typedef T4 arg4_type;
#define TYPEDEFS_5 TYPEDEFS_4 typedef T5 arg5_type;

#define DEFINE_FTO \
    template <typename F> \
    struct function_traits; \
    template <typename F> struct function_traits<F*> : function_traits<F> {}; \
    template <typename F> struct function_traits<F&> : function_traits<F> {};


#define DEFINE_FUNCTION_TRAITS(N) \
    template <PARAMS_##N> \
    struct function_traits<ARGS_N(N)>{ \
        static const int arity = N; \
        TYPEDEFS_##N \
    }; 

DEFINE_FTO
DEFINE_FUNCTION_TRAITS(0)
DEFINE_FUNCTION_TRAITS(1)
DEFINE_FUNCTION_TRAITS(2)
DEFINE_FUNCTION_TRAITS(3)
DEFINE_FUNCTION_TRAITS(4)
DEFINE_FUNCTION_TRAITS(5)

typedef void (*f5)(int, char, double, float, long);
STATIC_ASSERT(function_traits<f5>::arity == 5);
STATIC_ASSERT((is_same<function_traits<f5>::arg4_type, float>::value));


int main() {
    STATIC_ASSERT(sizeof(char) == 1);      
    STATIC_ASSERT(sizeof(char) == 1);      
    Box<int> b;
    (void)b;


    std::cout << to_string(Red) << std::endl;

    std::cout << "color_count: " << color_count << std::endl;


}
