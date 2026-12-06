
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bugfix-inspect-is-bool-literal.cpp2"


//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bugfix-inspect-is-bool-literal.cpp2"
[[nodiscard]] auto classify(cpp2::impl::in<bool> b) -> std::string;

#line 9 "pure2-bugfix-inspect-is-bool-literal.cpp2"
[[nodiscard]] auto main() -> int;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-bugfix-inspect-is-bool-literal.cpp2"
[[nodiscard]] auto classify(cpp2::impl::in<bool> b) -> std::string{
#line 2 "pure2-bugfix-inspect-is-bool-literal.cpp2"
    return [&] () -> std::string { auto&& _expr = b;
        if (cpp2::impl::is(_expr, true)) { if constexpr( requires{"yes";} ) if constexpr( std::is_convertible_v<CPP2_TYPEOF(("yes")),std::string> ) return "yes"; else return std::string{}; else return std::string{}; }
        else if (cpp2::impl::is(_expr, false)) { if constexpr( requires{"no";} ) if constexpr( std::is_convertible_v<CPP2_TYPEOF(("no")),std::string> ) return "no"; else return std::string{}; else return std::string{}; }
        else return "unreachable"; }
    (); 
}

#line 9 "pure2-bugfix-inspect-is-bool-literal.cpp2"
[[nodiscard]] auto main() -> int{
    std::cout << classify(true) << "\n";
    std::cout << classify(false) << "\n";
}

