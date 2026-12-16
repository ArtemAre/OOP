#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace std;

static string fmt_fix2(const string& k,double v){
ostringstream o;o<<fixed<<setprecision(2)<<k<<": "<<v;return o.str();
}
class Report{
protected:Report()=default;
virtual string header()const=0;virtual vector<string> rows()const=0;
virtual string footer()const{return"Footer: end of report";}
public:virtual ~Report()=default;
string build()const{
ostringstream o;o<<header()<<"\n";
for(const string& l:rows())o<<l<<"\n";
o<<footer();return o.str();
}
static string doc(){return"Template method report.";}
};
class SalesReport:public Report{
string title_;map<string,double> sales_;
protected:string header()const override{return"=== "+title_+" ===";}
vector<string> rows()const override{
vector<string> r;
for(const auto& [k,v]:sales_)r.push_back(fmt_fix2(k,v));
return r;
}
string footer()const override{
double tot=0.0;for(const auto& [k,v]:sales_){(void)k;tot+=v;}
return fmt_fix2("Total",tot);
}
public:SalesReport(string t,map<string,double> s)
:title_(move(t)),sales_(move(s)){
if(title_.empty())throw invalid_argument("Empty title");
for(const auto& [k,v]:sales_)
if(k.empty()||!isfinite(v)||v<0.0)throw invalid_argument("Bad sale");
}
static string doc(){return"Sales report.";}
};
class InventoryReport:public Report{
string wh_;vector<pair<string,int>> st_;
protected:string header()const override{return"[Inventory: "+wh_+"]";}
vector<string> rows()const override{
vector<string> r;
for(const auto& [n,c]:st_)r.push_back("- "+n+" x"+to_string(c));
return r;
}
public:InventoryReport(string w,vector<pair<string,int>> s)
:wh_(move(w)),st_(move(s)){
if(wh_.empty())throw invalid_argument("Empty warehouse");
for(const auto& [n,c]:st_)
if(n.empty()||c<0)throw invalid_argument("Bad stock");
}
static string doc(){return"Inventory report.";}
};
static void test_reports_all(){
static_assert(is_abstract_v<Report>&&!is_constructible_v<Report>);
SalesReport sr("Q4 Sales",{{"Book",120.0},{"Pen",30.5}});
const string es="=== Q4 Sales ===\nBook: 120.00\nPen: 30.50\nTotal: 150.50";
assert(sr.build()==es);
InventoryReport ir("Main Storage",{{"Sensor",12},{"Cable",45}});
const string ei="[Inventory: Main Storage]\n- Sensor x12\n- Cable x45\n"
"Footer: end of report";
assert(ir.build()==ei);
}
static void test_reports_err(){
bool err=false;
try{SalesReport b("",{{"Item",10.0}});(void)b;}catch(...){err=true;}
assert(err&&!Report::doc().empty()&&!SalesReport::doc().empty());
assert(!InventoryReport::doc().empty());
}
int main(){
test_reports_all();test_reports_err();
vector<unique_ptr<Report>> reps;
reps.push_back(make_unique<SalesReport>(
"Daily Revenue",map<string,double>{{"Coffee",85.0},{"Tea",40.0}}));
reps.push_back(make_unique<InventoryReport>(
"Depot A",vector<pair<string,int>>{{"Resistor",200},{"Capacitor",150}}));
for(const auto& r:reps)cout<<r->build()<<"\n\n";
return 0;
}