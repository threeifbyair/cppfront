
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bugfix-inspect-this-arrow.cpp2"
class myclass;
#line 2 "pure2-bugfix-inspect-this-arrow.cpp2"
    

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bugfix-inspect-this-arrow.cpp2"
class myclass {
#line 2 "pure2-bugfix-inspect-this-arrow.cpp2"
    private: int data {0}; 

    public: myclass(cpp2::impl::in<int> d);
#line 4 "pure2-bugfix-inspect-this-arrow.cpp2"
    public: auto operator=(cpp2::impl::in<int> d) -> myclass& ;

#line 8 "pure2-bugfix-inspect-this-arrow.cpp2"
    public: [[nodiscard]] auto classify() const& -> std::string;
    public: myclass(myclass const&) = delete; /* No 'that' constructor, suppress copy */
    public: auto operator=(myclass const&) -> void = delete;


#line 13 "pure2-bugfix-inspect-this-arrow.cpp2"
};

[[nodiscard]] auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-bugfix-inspect-this-arrow.cpp2"

#line 4 "pure2-bugfix-inspect-this-arrow.cpp2"
    myclass::myclass(cpp2::impl::in<int> d)
        : data{ d }{

#line 6 "pure2-bugfix-inspect-this-arrow.cpp2"
    }
#line 4 "pure2-bugfix-inspect-this-arrow.cpp2"
    auto myclass::operator=(cpp2::impl::in<int> d) -> myclass& {
        data = d;
        return *this;

#line 6 "pure2-bugfix-inspect-this-arrow.cpp2"
    }

#line 8 "pure2-bugfix-inspect-this-arrow.cpp2"
    [[nodiscard]] auto myclass::classify() const& -> std::string{
        return [&] () -> std::string { auto&& _expr = (*this);
            return "myclass(" + cpp2::to_string(data) + ")"; }
        (); 
    }

#line 15 "pure2-bugfix-inspect-this-arrow.cpp2"
[[nodiscard]] auto main() -> int{
    myclass x {0}; 
    std::cout << CPP2_UFCS(classify)(cpp2::move(x)) << "\n";

    myclass y {42}; 
    std::cout << CPP2_UFCS(classify)(cpp2::move(y)) << "\n";
}

