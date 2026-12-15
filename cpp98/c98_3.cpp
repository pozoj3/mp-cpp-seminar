#include "c98_0.h"
#include <vector>
#include <iterator>
#include <iostream>
#include <list>


// 1. pomocne definicije skidaju vrsne kvalifikatore i pripremaju tipove za provjere pretvorbe

template <typename T>
struct remove_cv : identity<T> {};

template <typename T>
struct remove_cv<const T> : identity<T> {};

template <typename T>
struct remove_cv<volatile T> : identity<T> {};

template <typename T>
struct remove_cv<const volatile T> : identity<T> {};

typedef char yes;
struct no { char dummy[2]; };

struct Base {};
struct Derived : Base {};
struct Unrelated {};


// 2. referenca na polje omogucuje izdvajanje duljine bez prihvacanja obicnog pokazivaca

template <typename T, std::size_t N>
char (&array_size_helper(T (&)[N]))[N];


#define ARRAY_SIZE(a) (sizeof(array_size_helper(a)))


// 3. odabir overloadova i njihove velicine provjeravaju implicitnu pretvorbu tipova

template <typename From, typename To>
struct is_convertible_impl {
    static yes test(To);
    static no test(...);

    static From make();

    static const bool value = (sizeof(test(make())) == sizeof(yes));
};


template <typename From, typename To>
struct is_convertible : integral_constant<bool, is_convertible_impl<From, To>::value> {};


// 4. provjera klasnog tipa i pretvorbe pokazivaca ispituje odnos baze i izvedene klase

template <typename B, typename D>
struct is_base_of_imp{
    template <typename U>
    static yes test(int U::*);

    template <typename U>
    static no test(...);

    static const bool value = (sizeof(test<B>(0)) == sizeof(yes)) &&
        is_convertible<const volatile D*, const volatile B*>::value;
};

template <typename B, typename D>
struct is_base_of : integral_constant<bool, is_base_of_imp<B,D>::value>{};


// 5. zamjena u potpisu pomocne funkcije otkriva postoji li ugnijezdeni tip elementa

template <typename T>
struct has_value_type_imp {
    template <typename U>
    static yes test(typename U::value_type*);
    template <typename U>
    static no test(...);


    static const bool value = (sizeof(test<T>(0)) == sizeof(yes));
};

template <typename T>
struct has_value_type : integral_constant<bool, has_value_type_imp<T>::value>{};


// 6. kategorija iteratora odabire linearno brojanje ili izravno oduzimanje iteratora

template <typename It>
typename std::iterator_traits<It>::difference_type my_distance_helper(It first, It last, std::input_iterator_tag){
    typename std::iterator_traits<It>::difference_type br = 0;
    while(first != last){
        ++br;
        ++first;
    }
    std::cout << "O(n)"<<std::endl;
    return br;
}

template <typename It>
typename std::iterator_traits<It>::difference_type my_distance_helper(It first, It last, std::random_access_iterator_tag){
    std::cout << "O(1)" << std::endl;
    return last - first;
}

template <typename It>
typename std::iterator_traits<It>::difference_type my_distance(It first, It last){
    return my_distance_helper(first, last, typename std::iterator_traits<It>::iterator_category());
}


int main(){

    int a[7];
    STATIC_ASSERT(ARRAY_SIZE(a) == 7);
    int b[ARRAY_SIZE(a) * 2];           
    int* p = a;
    (void)b;
    (void)p;


    STATIC_ASSERT((is_convertible<int, double>::value));
    STATIC_ASSERT((is_convertible<int*, void*>::value));
    STATIC_ASSERT((!is_convertible<void*, int*>::value));
    STATIC_ASSERT((is_convertible<Derived, Base>::value));
    STATIC_ASSERT((!is_convertible<Base*, Derived*>::value));
    STATIC_ASSERT((is_convertible<double, int>::value));

    STATIC_ASSERT((is_base_of<Base, Derived>::value));
    STATIC_ASSERT((is_base_of<Base, Base>::value));
    STATIC_ASSERT((!is_base_of<Derived, Base>::value));
    STATIC_ASSERT((!is_base_of<Base, Unrelated>::value));
    STATIC_ASSERT((!is_base_of<void, Derived>::value));

    STATIC_ASSERT(has_value_type<std::vector<int> >::value);
    STATIC_ASSERT(!has_value_type<int>::value);
    STATIC_ASSERT(!has_value_type<Base>::value);

    std::vector<int> v(10);
    std::list<int> l(5);
    std::cout << my_distance(v.begin(), v.end()) << "\n";    
    std::cout << my_distance(l.begin(), l.end()) << "\n";    

    return 0;
}
