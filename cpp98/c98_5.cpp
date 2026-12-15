#include "c98_0.h"

typedef char yes;
struct no {char d[2];};


// 1. lista tipova povezuje glavu i rep a makroi olaksavaju pisanje konacnog broja elemenata

struct null_type {};

template<typename Head, typename Tail>
struct typelist {
    typedef Head head;
    typedef Tail tail;
};

#define TYPELIST_1(T1)                      typelist<T1, null_type>
#define TYPELIST_2(T1, T2)                  typelist<T1, TYPELIST_1(T2) >
#define TYPELIST_3(T1, T2, T3)              typelist<T1, TYPELIST_2(T2, T3) >
#define TYPELIST_4(T1, T2, T3, T4)          typelist<T1, TYPELIST_3(T2, T3, T4) >
#define TYPELIST_5(T1, T2, T3, T4, T5)      typelist<T1, TYPELIST_4(T2, T3, T4, T5) >
#define TYPELIST_6(T1, T2, T3, T4, T5, T6)  typelist<T1, TYPELIST_5(T2, T3, T4, T5, T6) >

typedef TYPELIST_4(char, short, int, double) tl;


// 2. odabir pomocnog overloada ispituje postoji li implicitna pretvorba izmedju tipova

template <typename From, typename To>
struct is_convertible_impl {
    static yes test(To);
    static no test(...);

    static From make();

    static const bool value = (sizeof(test(make())) == sizeof(yes));
};


template <typename From, typename To>
struct is_convertible : integral_constant<bool, is_convertible_impl<From, To>::value> {};


// 3. odnos baze i izvedene klase ispituje se preko klasnog tipa i pretvorbe pokazivaca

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


// 4. rekurzija kroz repove broji elemente do prazne liste

template <typename TL>
struct length : integral_constant<std::size_t, 1 + length<typename TL::tail>::value>{};

template <>
struct length<null_type> : integral_constant<std::size_t, 0>{};

STATIC_ASSERT(length<tl>::value == 4);


// 5. rekurzija dolazi do trazenog indeksa dok indeks izvan granica nema implementaciju

template <typename TL, std::size_t I, bool Valid = (I >= 0 && I < length<TL>::value)>
struct type_at : type_at<typename TL::tail, I - 1> {};

template <typename TL>
struct type_at<TL, 0, true> : identity<typename TL::head>{};

template <typename TL, std::size_t I>
struct type_at<TL, I, false>;


STATIC_ASSERT((is_same<type_at<tl, 0>::type, char>::value));
STATIC_ASSERT((is_same<type_at<tl, 1>::type, short>::value));
STATIC_ASSERT((is_same<type_at<tl, 2>::type, int>::value));
STATIC_ASSERT((is_same<type_at<tl, 3>::type, double>::value));


// 6. pretraga vraca indeks prvog podudaranja ili negativnu jedinicu ako tipa nema

template<typename TL, typename T, int Pos>
struct index_of_helper : integral_constant<int, 
            if_<is_same<T, typename TL::head>::value, 
            integral_constant<int, Pos>,
            index_of_helper<typename TL::tail, T, Pos + 1> >::type::value>{};

template<typename T, int Pos>
struct index_of_helper<null_type, T, Pos> : integral_constant<int, -1>{};

template <typename TL, typename T>
struct index_of : index_of_helper<TL, T, 0>{};


STATIC_ASSERT((index_of<tl, char>::value == 0));
STATIC_ASSERT((index_of<tl, short>::value == 1));
STATIC_ASSERT((index_of<tl, int>::value == 2));
STATIC_ASSERT((index_of<tl, double>::value == 3));
STATIC_ASSERT((index_of<tl, bool>::value == -1));


// 7. rekurzivna provjera prepoznaje listu tipova koja zavrsava praznim oznacnim tipom

template <typename T>
struct is_typelist : false_type{};

template <>
struct is_typelist<null_type> : true_type{};

template <typename H, typename T>
struct is_typelist<typelist<H, T> > : is_typelist<T> {};


STATIC_ASSERT((is_typelist<tl>::value));
STATIC_ASSERT(!(is_typelist<int>::value));
STATIC_ASSERT(!(is_typelist<no>::value));
STATIC_ASSERT((is_typelist<null_type>::value));


// 8. rekurzija dodaje tip na kraj ili spaja dvije liste uz posebne slucajeve praznih lista

template <typename TL, typename T>
struct append;

template <typename T>
struct append<null_type, T> : identity<typelist<T, null_type> >{};

template <typename H, typename T, typename U>
struct append<typelist<H, T>, U> : identity<typelist<H, typename append<T, U>::type> > {};

template <typename H, typename T>
struct append<null_type, typelist<H, T> > : identity<typelist<H, T> >{};

template <>
struct append<null_type, null_type> : identity<null_type> {};


STATIC_ASSERT((is_same<append<null_type, int>::type, typelist<int, null_type> >::value));
STATIC_ASSERT((is_same<append<tl, bool>::type, TYPELIST_5(char, short, int, double, bool) >::value));
typedef TYPELIST_2(int, double) tl2;
typedef TYPELIST_3(bool, char, int) tl3;
typedef TYPELIST_5(int, double, bool, char, int) tl4;
STATIC_ASSERT((is_same<append<tl2, tl3>::type, tl4>::value));


// 9. uvjetni odabir izostavlja svako pojavljivanje trazenog tipa iz nove liste

template <typename TL, typename T>
struct erase_all;

template <typename T>
struct erase_all<null_type, T> : identity<null_type> {};

template <typename Head, typename Tail, typename T>
struct erase_all<typelist<Head, Tail>, T> : identity<
        typename if_< 
            is_same<T, Head>::value,
            typename erase_all<Tail, T>::type,
            typelist<Head, typename erase_all<Tail, T>::type> 
         >::type
         > {};


STATIC_ASSERT((is_same<erase_all<tl, null_type>::type, tl>::value));
STATIC_ASSERT((is_same<erase_all<null_type, int>::type, null_type>::value));
STATIC_ASSERT((is_same<erase_all<tl4, int>::type, TYPELIST_3(double, bool, char)>::value));
STATIC_ASSERT((is_same<erase_all<tl3, char>::type, TYPELIST_2(bool, int)>::value));


// 10. usporedba velicina bira najveci tip a pri jednakosti zadrzava raniji element

template <typename TL>
struct largest;

template <typename Head>
struct largest<typelist<Head, null_type> >: identity<Head>{};

template <typename Head, typename Tail>
struct largest<typelist<Head, Tail> > : identity<
    typename if_<sizeof(Head) >= sizeof(typename largest<Tail>::type),
    Head,
    typename largest<Tail>::type
    >::type
    >{};

struct no2 {char d[2];};
typedef TYPELIST_4(no, char, no2, bool ) tl5;

STATIC_ASSERT((is_same<largest<tl>::type, double>::value));
STATIC_ASSERT((is_same<largest<tl2>::type, double>::value));
STATIC_ASSERT((is_same<largest<TYPELIST_1(int)>::type, int>::value));
STATIC_ASSERT((is_same<largest<tl5>::type, no>::value));


// 11. pretraga hijerarhije nalazi tip izveden iz zadane baze i provjerava ga na vise lista

template <typename TL, typename T>
struct most_derived;

template<typename T>
struct most_derived<null_type, T>: identity<T>{};

template <typename Head, typename Tail, typename T>
struct most_derived<typelist<Head, Tail>, T > : identity<
    typename if_<is_base_of<T, Head>::value,
    typename most_derived<Tail, Head>::type,
    typename most_derived<Tail, T>::type
    >::type>{};

struct A{};
struct B:A{};
struct C:B{};
struct D:A{};
struct X{};
struct Y:X{};

typedef TYPELIST_3(A, B, C)          stl1;    
typedef TYPELIST_3(C, B, A)          stl2;    
typedef TYPELIST_3(X, Y, int)        stl3;    
typedef TYPELIST_6(A, B, C, D, X, Y) stl4;    
typedef TYPELIST_2(B, D)             stl5;    
typedef TYPELIST_2(D, B)             stl6;    


STATIC_ASSERT((is_same<most_derived<stl1, A>::type, C>::value));       
STATIC_ASSERT((is_same<most_derived<stl2, A>::type, C>::value));       
STATIC_ASSERT((is_same<most_derived<stl1, B>::type, C>::value));
STATIC_ASSERT((is_same<most_derived<stl1, C>::type, C>::value));       
STATIC_ASSERT((is_same<most_derived<stl3, A>::type, A>::value));       
STATIC_ASSERT((is_same<most_derived<null_type, A>::type, A>::value));  
STATIC_ASSERT((is_same<most_derived<stl3, X>::type, Y>::value));       
STATIC_ASSERT((is_same<most_derived<stl4, X>::type, Y>::value));       
STATIC_ASSERT((is_same<most_derived<stl4, B>::type, C>::value));       
STATIC_ASSERT((is_same<most_derived<stl4, D>::type, D>::value));


STATIC_ASSERT((is_same<most_derived<stl5, A>::type, B>::value ||
               is_same<most_derived<stl5, A>::type, D>::value));


// 12. rekurzivna zamjena mijenja samo prvo pojavljivanje trazenog tipa

template <typename TL, typename T, typename U>
struct replace;

template <typename T, typename U>
struct replace<null_type, T, U> : identity<null_type> {};

template <typename Tail, typename T, typename U>
struct replace<typelist<T, Tail>, T, U> : identity<typelist<U, Tail> > {};

template <typename Head, typename Tail, typename T, typename U>
struct replace<typelist<Head, Tail>, T, U>
    : identity<typelist<Head, typename replace<Tail, T, U>::type> > {};


// 13. zamjena prvog trazenog tipa i odgovarajuceg kasnijeg tipa podrzava preslagivanje liste

template<typename TL, typename T, typename U>
struct swap_first;

template <typename T, typename U>
struct swap_first<null_type, T, U>: identity<null_type> {};


template <typename Tail, typename T, typename U>
struct swap_first<typelist<T, Tail>, T, U> : identity<
    typelist<U, typename replace<Tail, U, T>::type> 
    >{};

template <typename Head, typename Tail, typename T, typename U>
struct swap_first<typelist<Head, Tail>, T, U> : identity<typelist<Head, typename swap_first<Tail, T, U>::type> >{};

typedef TYPELIST_4(A, B, A, B) stl7;    


STATIC_ASSERT((is_same<swap_first<stl1, A, C>::type, TYPELIST_3(C, B, A)>::value));    
STATIC_ASSERT((is_same<swap_first<stl1, A, B>::type, TYPELIST_3(B, A, C)>::value));    
STATIC_ASSERT((is_same<swap_first<stl1, B, C>::type, TYPELIST_3(A, C, B)>::value));    


STATIC_ASSERT((is_same<swap_first<stl4, A, D>::type, TYPELIST_6(D, B, C, A, X, Y)>::value));
STATIC_ASSERT((is_same<swap_first<stl4, X, Y>::type, TYPELIST_6(A, B, C, D, Y, X)>::value));


STATIC_ASSERT((is_same<swap_first<stl1, A, A>::type, stl1>::value));                  
STATIC_ASSERT((is_same<swap_first<TYPELIST_1(A), A, A>::type, TYPELIST_1(A)>::value));
STATIC_ASSERT((is_same<swap_first<stl1, D, A>::type, stl1>::value));                  
STATIC_ASSERT((is_same<swap_first<null_type, A, B>::type, null_type>::value));        


STATIC_ASSERT((is_same<swap_first<stl7, A, B>::type, TYPELIST_4(B, A, A, B)>::value));
STATIC_ASSERT((is_same<swap_first<stl7, B, A>::type, TYPELIST_4(A, A, B, B)>::value));


// 14. rekurzivno preslagivanje pomice izvedene klase ispred njihovih baza

template<typename TL>
struct derived_to_front;

template<>
struct derived_to_front<null_type> : identity<null_type>{};

template<typename Head, typename Tail>
struct derived_to_front<typelist<Head, Tail> > : identity<
    typelist<typename most_derived<Tail, Head>::type,
    typename derived_to_front<typename replace<Tail, typename most_derived<Tail, Head>::type, Head>::type>::type>
    > {};


typedef TYPELIST_3(X, int, char)       stl8;    
typedef TYPELIST_6(Y, A, X, D, int, C) stl9;    


#define BEFORE(TL, Der, Base) \
    (index_of<TL, Der>::value != -1 && index_of<TL, Base>::value != -1 && \
     index_of<TL, Der>::value < index_of<TL, Base>::value)


STATIC_ASSERT((is_same<derived_to_front<null_type>::type, null_type>::value));
STATIC_ASSERT((is_same<derived_to_front<TYPELIST_1(A)>::type, TYPELIST_1(A)>::value));
STATIC_ASSERT((is_same<derived_to_front<stl1>::type, TYPELIST_3(C, B, A)>::value));
STATIC_ASSERT((is_same<derived_to_front<stl2>::type, stl2>::value));            
STATIC_ASSERT((is_same<derived_to_front<stl7>::type, TYPELIST_4(B, B, A, A)>::value));


STATIC_ASSERT((is_same<derived_to_front<stl8>::type, stl8>::value));


typedef derived_to_front<stl3>::type r3;
STATIC_ASSERT(length<r3>::value == 3);
STATIC_ASSERT(BEFORE(r3, Y, X));
STATIC_ASSERT((index_of<r3, int>::value != -1));

typedef derived_to_front<stl4>::type r4;
STATIC_ASSERT(length<r4>::value == 6);
STATIC_ASSERT(BEFORE(r4, C, B));
STATIC_ASSERT(BEFORE(r4, B, A));
STATIC_ASSERT(BEFORE(r4, D, A));
STATIC_ASSERT(BEFORE(r4, Y, X));

typedef derived_to_front<stl9>::type r9;
STATIC_ASSERT(length<r9>::value == 6);
STATIC_ASSERT(BEFORE(r9, C, A));
STATIC_ASSERT(BEFORE(r9, D, A));
STATIC_ASSERT(BEFORE(r9, Y, X));
STATIC_ASSERT((index_of<r9, int>::value != -1));


// 15. unija sprema jednu vrijednost a oznaka tipa prati koji se element varijante smije dohvatiti

template <typename TL>
union storage;

template <>
union storage<null_type> {};

template <typename Head, typename Tail>
union storage<typelist<Head, Tail> >{
    Head head;
    storage<Tail> tail;
};


template<typename TL>
class small_variant {

    storage<TL> data;

    int tag;
public:
    small_variant() : tag(-1) {}

    template<typename T> void set(const T& value){
        STATIC_ASSERT(!(index_of<TL, T>::value == -1));
        *reinterpret_cast<T*>(&data) = value; 
        tag = index_of<TL, T>::value;
    }
    template<typename T> bool is() const{
        return tag == index_of<TL, T>::value;
    }
    template<typename T> T& get(){
        STATIC_ASSERT((index_of<TL, T>::value != -1));    
        assert(is<T>());                                  
        return *reinterpret_cast<T*>(&data);
    }
};


int main(){
    small_variant<TYPELIST_3(int, double, char)> v;
    assert(!v.is<int>());           
    v.set(3.14);
    assert(v.is<double>());
    assert(v.get<double>() == 3.14);
    v.set('x');
    assert(v.is<char>() && !v.is<double>());

}
