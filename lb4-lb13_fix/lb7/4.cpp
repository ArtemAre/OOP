#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace std;
static double chk_spd(double v,const char* m){
if(!isfinite(v)||v<=0.0)throw invalid_argument(m);return v;
}
class Vehicle{
protected:Vehicle()=default;
public:virtual ~Vehicle()=default;
virtual double max_speed()const=0;
virtual double travel_time(double km)const{
if(!isfinite(km)||km<0.0)throw invalid_argument("Bad km");
const double sp=max_speed();
if(!isfinite(sp)||sp<=0.0)throw logic_error("Bad speed");
return km/sp;
}
static string doc(){return"Base vehicle.";}
};
class Car:public Vehicle{
double sp_;
public:explicit Car(double sp=120.0):sp_(chk_spd(sp,"Bad car speed")){}
double max_speed()const override{return sp_;}
static string doc(){return"Car vehicle.";}
};
class Bicycle:public Vehicle{
double sp_;
public:explicit Bicycle(double sp=25.0):sp_(chk_spd(sp,"Bad bike speed")){}
double max_speed()const override{return sp_;}
static string doc(){return"Bicycle vehicle.";}
};
class Plane:public Vehicle{
double sp_;
public:explicit Plane(double sp=850.0):sp_(chk_spd(sp,"Bad plane speed")){}
double max_speed()const override{return sp_;}
static string doc(){return"Plane vehicle.";}
};
static void test_veh_all(){
static_assert(is_abstract_v<Vehicle>&&!is_constructible_v<Vehicle>);
const Car c(100.0);const Bicycle b(20.0);const Plane p(800.0);
assert(abs(c.max_speed()-100.0)<1e-9&&abs(b.max_speed()-20.0)<1e-9);
assert(abs(p.max_speed()-800.0)<1e-9&&abs(c.travel_time(150.0)-1.5)<1e-9);
assert(abs(b.travel_time(50.0)-2.5)<1e-9&&abs(p.travel_time(400.0)-0.5)<1e-9);
assert(abs(c.travel_time(0.0))<1e-9);
}
static void test_veh_err(){
const Car c(120.0);bool e1=false,e2=false;
try{(void)c.travel_time(-10.0);}catch(const invalid_argument&){e1=true;}
try{Bicycle b(0.0);(void)b;}catch(const invalid_argument&){e2=true;}
assert(e1&&e2&&!Vehicle::doc().empty()&&!Car::doc().empty());
assert(!Bicycle::doc().empty()&&!Plane::doc().empty());
}
int main(){
test_veh_all();test_veh_err();
vector<unique_ptr<Vehicle>> fleet;
fleet.push_back(make_unique<Car>(130.0));
fleet.push_back(make_unique<Bicycle>(28.0));
fleet.push_back(make_unique<Plane>(900.0));
const double dist=360.0;
for(const auto& v:fleet){
cout<<"max_speed="<<v->max_speed()<<" km/h, time for "<<dist<<" km = "
<<v->travel_time(dist)<<" h\n";
}
return 0;
}