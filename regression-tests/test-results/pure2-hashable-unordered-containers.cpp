
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-hashable-unordered-containers.cpp2"

#line 9 "pure2-hashable-unordered-containers.cpp2"
namespace ns {
    class point;
        

#line 14 "pure2-hashable-unordered-containers.cpp2"
}


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-hashable-unordered-containers.cpp2"
//  Regression test: a '@hashable' type must be usable directly as a key
//  in std::unordered_set/std::unordered_map, not just have its own
//  '.hash()' member - this requires '@hashable' to also emit a real
//  'std::hash<T>' specialization (see 'hashable' in reflect.h2).
//
//  Also covers that the specialization is correctly namespace-qualified
//  for a type nested inside a namespace.

#line 9 "pure2-hashable-unordered-containers.cpp2"
namespace ns {
    class point {
        public: cpp2::i32 x; 
        public: cpp2::i32 y; 
        public: point(auto&& x_, auto&& y_)
CPP2_REQUIRES_ (std::is_convertible_v<CPP2_TYPEOF(x_), std::add_const_t<cpp2::i32>&> && std::is_convertible_v<CPP2_TYPEOF(y_), std::add_const_t<cpp2::i32>&>) ;
public: [[nodiscard]] auto operator<=>(point const& that) const& -> std::weak_ordering = default;
public: [[nodiscard]] auto hash() const& -> size_t;

#line 13 "pure2-hashable-unordered-containers.cpp2"
    };
}

namespace std { template<> struct hash<ns::point> {
    auto operator()(ns::point const& v) const noexcept -> std::size_t { return v.hash(); }
}; }

#line 16 "pure2-hashable-unordered-containers.cpp2"
[[nodiscard]] auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-hashable-unordered-containers.cpp2"

#line 9 "pure2-hashable-unordered-containers.cpp2"
namespace ns {

point::point(auto&& x_, auto&& y_)
requires (std::is_convertible_v<CPP2_TYPEOF(x_), std::add_const_t<cpp2::i32>&> && std::is_convertible_v<CPP2_TYPEOF(y_), std::add_const_t<cpp2::i32>&>) 
                                                                             : x{ CPP2_FORWARD(x_) }
                                                                             , y{ CPP2_FORWARD(y_) }{}

[[nodiscard]] auto point::hash() const& -> size_t{

size_t ret {0}; 
cpp2::hash_combine(ret, std::hash<cpp2::i32>()(x));
cpp2::hash_combine(ret, std::hash<cpp2::i32>()(y));
return ret; 
}

#line 14 "pure2-hashable-unordered-containers.cpp2"
}

#line 16 "pure2-hashable-unordered-containers.cpp2"
[[nodiscard]] auto main() -> int{
    std::unordered_set<ns::point> s {}; 
    static_cast<void>(CPP2_UFCS(insert)(s, ns::point(1, 2)));
    static_cast<void>(CPP2_UFCS(insert)(s, ns::point(1, 2)));// duplicate - should not increase size
    static_cast<void>(CPP2_UFCS(insert)(s, ns::point(3, 4)));
    std::cout << "set size: " + cpp2::to_string(CPP2_UFCS(size)(s)) + "\n";
    std::cout << "set contains (1,2): " + cpp2::to_string(CPP2_UFCS(contains)(s, ns::point(1, 2))) + "\n";
    std::cout << "set contains (9,9): " + cpp2::to_string(CPP2_UFCS(contains)(s, ns::point(9, 9))) + "\n";

    std::unordered_map<ns::point,std::string> m {}; 
    CPP2_ASSERT_IN_BOUNDS(m, ns::point(1, 2)) = "a";
    CPP2_ASSERT_IN_BOUNDS(m, ns::point(3, 4)) = "b";
    CPP2_ASSERT_IN_BOUNDS(m, ns::point(1, 2)) = "c";// overwrite - should not increase size
    std::cout << "map size: " + cpp2::to_string(CPP2_UFCS(size)(m)) + "\n";
    std::cout << "map[(1,2)]: " + cpp2::to_string(CPP2_ASSERT_IN_BOUNDS(m, ns::point(1, 2))) + "\n";
    std::cout << "map[(3,4)]: " + cpp2::to_string(CPP2_ASSERT_IN_BOUNDS(m, ns::point(3, 4))) + "\n";

    return CPP2_UFCS(size)(cpp2::move(s)) != 2 || CPP2_UFCS(size)(m) != 2 || CPP2_ASSERT_IN_BOUNDS(m, ns::point(1, 2)) != "c"; 
}

