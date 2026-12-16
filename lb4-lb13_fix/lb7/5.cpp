#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
using namespace std;

template<typename T,typename=void>struct is_drawable:false_type{};
template<typename T>
struct is_drawable<T,void_t<decltype(declval<const T&>().draw())>>
:is_same<decay_t<decltype(declval<const T&>().draw())>,string>{};
template<typename T>
inline constexpr bool is_drawable_v=is_drawable<T>::value;

class Drawable{
protected:Drawable()=default;
public:virtual ~Drawable()=default;
virtual string draw()const=0;
static string doc(){return"Drawable interface.";}
};
class Circle{
double r_;
public:explicit Circle(double r):r_(r){
if(r_<=0.0)throw invalid_argument("Bad radius");
}
double radius()const{return r_;}
string draw()const{return"Drawing Circle(r="+to_string(r_)+")";}
static string doc(){return"Circle with draw().";}
};
class Label{
string t_;
public:explicit Label(string t):t_(move(t)){
if(t_.empty())throw invalid_argument("Empty label");
}
const string& text()const{return t_;}
string draw()const{return"Drawing Label(\""+t_+"\")";}
static string doc(){return"Label with draw().";}
};
class NonDrawableBox{
int id_;
public:explicit NonDrawableBox(int id):id_(id){}
int id()const{return id_;}
static string doc(){return"Non-drawable box.";}
};
static string render_all_doc(){return"Draw items matching Drawable.";}
template<typename... Ts>
static vector<string> render_all(const vector<variant<Ts...>>& items){
vector<string> out;
for(const auto& it:items){
visit([&out](const auto& v){
if constexpr(is_drawable_v<decay_t<decltype(v)>>)out.push_back(v.draw());
},it);
}
return out;
}
static void test_draw_all(){
static_assert(is_abstract_v<Drawable>&&!is_constructible_v<Drawable>);
static_assert(!is_base_of_v<Drawable,Circle>&&!is_base_of_v<Drawable,Label>);
static_assert(is_drawable_v<Circle>&&is_drawable_v<Label>);
static_assert(!is_drawable_v<NonDrawableBox>);
using S=variant<Circle,Label,NonDrawableBox,int>;
const vector<S> sc{Circle(5.0),NonDrawableBox(1),Label("HUD"),42,Label("Score")};
const auto r=render_all(sc);
assert(r.size()==3&&r[0]==Circle(5.0).draw());
assert(r[1]=="Drawing Label(\"HUD\")"&&r[2]=="Drawing Label(\"Score\")");
using N=variant<NonDrawableBox,double>;
assert(render_all(vector<N>{NonDrawableBox(10),3.14}).empty());
}
static void test_draw_err(){
bool err=false;try{Circle b(0.0);(void)b;}catch(...){err=true;}
assert(err&&!Drawable::doc().empty()&&!Circle::doc().empty());
assert(!Label::doc().empty()&&!NonDrawableBox::doc().empty());
assert(!render_all_doc().empty());
}
int main(){
test_draw_all();test_draw_err();
using C=variant<Circle,Label,NonDrawableBox>;
const vector<C> cv{Circle(2.5),NonDrawableBox(7),Label("FPS: 60")};
for(const string& l:render_all(cv))cout<<l<<"\n";
return 0;
}