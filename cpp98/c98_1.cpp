#include "c98_0.h"


// 1. specijalizacije skidaju jednu razinu pokazivaca zajedno s kvalifikatorima samog pokazivaca

template <typename T>
struct remove_pointer : identity<T> {};

template <typename T>
struct remove_pointer<T*> : identity<T> {};

template <typename T>
struct remove_pointer<T* const> : identity<T> {};

template <typename T>
struct remove_pointer<T* volatile> : identity<T> {};

template <typename T>
struct remove_pointer<T* const volatile> : identity<T> {};


// 2. rekurzivne specijalizacije skidaju pokazivace dok ne dodju do osnovnog tipa

template <typename T>
struct remove_all_pointers : identity<T> {};

template <typename T>
struct remove_all_pointers<T*> : remove_all_pointers<T> {};

template <typename T>
struct remove_all_pointers<T* const> : remove_all_pointers<T> {};

template <typename T>
struct remove_all_pointers<T* volatile> : remove_all_pointers<T> {};

template <typename T>
struct remove_all_pointers<T* const volatile> : remove_all_pointers<T> {};


// 3. specijalizacije skidaju vrsne const i volatile kvalifikatore

template <typename T>
struct remove_cv : identity<T> {};

template <typename T>
struct remove_cv<const T> : identity<T> {};

template <typename T>
struct remove_cv<volatile T> : identity<T> {};

template <typename T>
struct remove_cv<const volatile T> : identity<T> {};


// 4. rekurzija broji razine pokazivaca uz skidanje vrsnih kvalifikatora

template <typename T>
struct pointer_depth_impl : integral_constant<int, 0> {};

template <typename T>
struct pointer_depth_impl<T*> : integral_constant<int, 1 + pointer_depth_impl<typename remove_cv<T>::type>::value> {};

template <typename T>
struct pointer_depth : pointer_depth_impl<typename remove_cv<T>::type> {};


// 5. specijalizacije prepoznaju polja poznate i nepoznate duljine

template <typename T>
struct is_array : false_type{};

template <typename T>
struct is_array<T[]> : true_type{};

template <typename T, std::size_t N>
struct is_array<T[N]> : true_type{};


// 6. specijalizacija izdvaja duljinu prve dimenzije polja ako je poznata

template <typename T>
struct extent : integral_constant<std::size_t, 0>{};

template <typename T, std::size_t N>
struct extent<T[N]> : integral_constant<std::size_t, N>{};


// 7. rekurzija skida sve dimenzije polja i ostavlja tip elementa

template <typename T>
struct remove_all_extents : identity<T>{};

template <typename T>
struct remove_all_extents<T[]> : remove_all_extents<T> {};

template <typename T, std::size_t N>
struct remove_all_extents<T[N]> : remove_all_extents<T> {};


// 8. specijalizacije izdvajaju povratni tip i argumente funkcija s najvise tri parametra

template <typename F>
struct function_traits{};

template<typename R>
struct function_traits<R ()>{
    typedef R result_type;
    static const std::size_t arity = 0;
};

template <typename R, typename A1>
struct function_traits<R (A1)>{
    typedef R result_type;
    static const std::size_t arity = 1;
    typedef A1 arg1_type;
};

template <typename R, typename A1, typename A2>
struct function_traits<R (A1, A2)>{
    typedef R result_type;
    static const std::size_t arity = 2;
    typedef A1 arg1_type;
    typedef A2 arg2_type;
};

template <typename R, typename A1, typename A2, typename A3>
struct function_traits<R (A1, A2, A3)>{
    typedef R result_type;
    static const std::size_t arity = 3;
    typedef A1 arg1_type;
    typedef A2 arg2_type;
    typedef A3 arg3_type;
};

template <typename F>
struct function_traits<F*> : function_traits<F>{};

template <typename F>
struct function_traits<F&> : function_traits<F>{};


int main(){
    STATIC_ASSERT((is_same<int, int>::value));
    STATIC_ASSERT((!is_same<int, const int>::value));
    STATIC_ASSERT((!is_same<int*, int>::value));

    STATIC_ASSERT((is_same<remove_pointer<int**>::type, int*>::value));
    STATIC_ASSERT((is_same<remove_pointer<int>::type, int>::value));
    STATIC_ASSERT((is_same<remove_all_pointers<int***>::type, int>::value));

    STATIC_ASSERT((is_same<remove_cv<const volatile int>::type, int>::value));
    STATIC_ASSERT((is_same<remove_cv<int* const>::type, int*>::value));
    STATIC_ASSERT((is_same<remove_cv<const int*>::type, const int*>::value));

    STATIC_ASSERT(pointer_depth<int>::value == 0);
    STATIC_ASSERT(pointer_depth<int***>::value == 3);
    STATIC_ASSERT(pointer_depth<int* const*>::value == 2);
    STATIC_ASSERT(pointer_depth<int** const>::value == 2);

    STATIC_ASSERT((is_same<if_<true, int, char>::type, int>::value));
    STATIC_ASSERT((is_same<if_<(sizeof(int) > 100), int, char>::type, char>::value));

    STATIC_ASSERT(is_array<int[3]>::value);
    STATIC_ASSERT(is_array<int[]>::value);
    STATIC_ASSERT(!is_array<int*>::value);
    STATIC_ASSERT(extent<int[3][5]>::value == 3);
    STATIC_ASSERT(extent<int[3]>::value == 3);
    STATIC_ASSERT(extent<int[]>::value == 0);
    STATIC_ASSERT((is_same<remove_all_extents<int[3][5][7]>::type, int>::value));

    typedef double (*fp)(int, char);
    STATIC_ASSERT(function_traits<fp>::arity == 2);
    STATIC_ASSERT((is_same<function_traits<fp>::result_type, double>::value));
    STATIC_ASSERT((is_same<function_traits<fp>::arg2_type, char>::value)); 

    return 0;
}
