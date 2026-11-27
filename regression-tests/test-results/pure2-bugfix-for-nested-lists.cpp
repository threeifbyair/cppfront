
#define CPP2_INCLUDE_STD         Yes

//=== Cpp2 type declarations ====================================================


#include "cpp2util.h"

#line 1 "pure2-bugfix-for-nested-lists.cpp2"
class point;
#line 2 "pure2-bugfix-for-nested-lists.cpp2"
    

#line 31 "pure2-bugfix-for-nested-lists.cpp2"
class MyFunctor;
  

//=== Cpp2 type definitions and function declarations ===========================

#line 1 "pure2-bugfix-for-nested-lists.cpp2"
class point {
#line 2 "pure2-bugfix-for-nested-lists.cpp2"
    public: int x {0}; 
    public: int y {0}; 
    public: point(cpp2::impl::in<int> x_, cpp2::impl::in<int> y_);
    public: [[nodiscard]] auto operator<=>(point const& that) const& -> std::strong_ordering = default;
public: point(point const& that);

public: auto operator=(point const& that) -> point& ;
public: point(point&& that) noexcept;
public: auto operator=(point&& that) noexcept -> point& ;
public: explicit point();

#line 8 "pure2-bugfix-for-nested-lists.cpp2"
};

[[nodiscard]] auto check(point p) -> point;

auto main() -> int;

#line 31 "pure2-bugfix-for-nested-lists.cpp2"
class MyFunctor {
  public: std::string val {""}; 
  public: MyFunctor(cpp2::impl::in<std::string> v);
#line 33 "pure2-bugfix-for-nested-lists.cpp2"
  public: auto operator=(cpp2::impl::in<std::string> v) -> MyFunctor& ;

#line 36 "pure2-bugfix-for-nested-lists.cpp2"
  public: [[nodiscard]] auto operator()() const& -> std::string;
  public: [[nodiscard]] auto operator<=>(MyFunctor const& that) const& -> std::strong_ordering = default;
public: MyFunctor(MyFunctor const& that);

public: auto operator=(MyFunctor const& that) -> MyFunctor& ;
public: MyFunctor(MyFunctor&& that) noexcept;
public: auto operator=(MyFunctor&& that) noexcept -> MyFunctor& ;
public: explicit MyFunctor();

#line 39 "pure2-bugfix-for-nested-lists.cpp2"
};

auto issue_1283() -> void;

//=== Cpp2 function definitions =================================================

#line 1 "pure2-bugfix-for-nested-lists.cpp2"

#line 4 "pure2-bugfix-for-nested-lists.cpp2"
    point::point(cpp2::impl::in<int> x_, cpp2::impl::in<int> y_)
        : x{ x_ }
        , y{ y_ }{

#line 7 "pure2-bugfix-for-nested-lists.cpp2"
    }


    point::point(point const& that)
                                : x{ that.x }
                                , y{ that.y }{}

auto point::operator=(point const& that) -> point& {
                                x = that.x;
                                y = that.y;
                                return *this;}
point::point(point&& that) noexcept
                                : x{ std::move(that).x }
                                , y{ std::move(that).y }{}
auto point::operator=(point&& that) noexcept -> point& {
                                x = std::move(that).x;
                                y = std::move(that).y;
                                return *this;}
point::point(){}
#line 10 "pure2-bugfix-for-nested-lists.cpp2"
[[nodiscard]] auto check(point p) -> point { return cpp2::move(p);  }

#line 12 "pure2-bugfix-for-nested-lists.cpp2"
auto main() -> int{
    if (cpp2::cpp2_default.is_active() && !(check({ 17, 29 }).x == 17) ) { cpp2::cpp2_default.report_violation(""); }
    if (cpp2::cpp2_default.is_active() && !(check({ 17, 29 }).y == 29) ) { cpp2::cpp2_default.report_violation(""); }

    std::array<std::array<cpp2::u8,3>,3> board {{ { 
                                            'O', 'X', 'O' }, { 
                                            ' ', { 'X' }, 'X' }, { 
                                            'X', 'O', 'O' } }}; 

    if (cpp2::cpp2_default.is_active() && !(CPP2_ASSERT_IN_BOUNDS_LITERAL(board, 0) == std::array<cpp2::u8,3>{'O', 'X', 'O'}) ) { cpp2::cpp2_default.report_violation(""); }
    if (cpp2::cpp2_default.is_active() && !(CPP2_ASSERT_IN_BOUNDS_LITERAL(board, 1) == std::array<cpp2::u8,3>{' ', 'X', 'X'}) ) { cpp2::cpp2_default.report_violation(""); }
    if (cpp2::cpp2_default.is_active() && !(CPP2_ASSERT_IN_BOUNDS_LITERAL(cpp2::move(board), 2) == std::array<cpp2::u8,3>{'X', 'O', 'O'}) ) { cpp2::cpp2_default.report_violation(""); }

    // Still parentheses (for now?)
    if (cpp2::cpp2_default.is_active() && !(CPP2_UFCS(size)((std::vector{17, 29})) == 2) ) { cpp2::cpp2_default.report_violation(""); }

    issue_1283();
}

#line 33 "pure2-bugfix-for-nested-lists.cpp2"
  MyFunctor::MyFunctor(cpp2::impl::in<std::string> v)
    : val{ v }{

#line 35 "pure2-bugfix-for-nested-lists.cpp2"
  }
#line 33 "pure2-bugfix-for-nested-lists.cpp2"
  auto MyFunctor::operator=(cpp2::impl::in<std::string> v) -> MyFunctor& {
    val = v;
    return *this;

#line 35 "pure2-bugfix-for-nested-lists.cpp2"
  }
#line 36 "pure2-bugfix-for-nested-lists.cpp2"
  [[nodiscard]] auto MyFunctor::operator()() const& -> std::string{
    return val; 
  }


  MyFunctor::MyFunctor(MyFunctor const& that)
                                : val{ that.val }{}

auto MyFunctor::operator=(MyFunctor const& that) -> MyFunctor& {
                                val = that.val;
                                return *this;}
MyFunctor::MyFunctor(MyFunctor&& that) noexcept
                                : val{ std::move(that).val }{}
auto MyFunctor::operator=(MyFunctor&& that) noexcept -> MyFunctor& {
                                val = std::move(that).val;
                                return *this;}
MyFunctor::MyFunctor(){}
#line 41 "pure2-bugfix-for-nested-lists.cpp2"
auto issue_1283() -> void{
  std::array<std::string,10> arr {}; 
  MyFunctor f {"Some initial value"}; 
  std::ranges::generate(arr, [_0 = (&f)]() mutable -> decltype(auto) { return (*cpp2::impl::assert_not_null(_0))();  });
  if (cpp2::cpp2_default.is_active() && !(CPP2_ASSERT_IN_BOUNDS_LITERAL(arr, 0) == "Some initial value") ) { cpp2::cpp2_default.report_violation(""); }
  if (cpp2::cpp2_default.is_active() && !(CPP2_ASSERT_IN_BOUNDS_LITERAL(cpp2::move(arr), 9) == "Some initial value") ) { cpp2::cpp2_default.report_violation(""); }
}

