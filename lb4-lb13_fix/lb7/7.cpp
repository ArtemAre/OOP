#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace std;

class Logger{
protected:Logger()=default;
public:virtual ~Logger()=default;
virtual void log(const string& lv,const string& m)=0;
static string doc(){return"Logger interface.";}
};
class ListLogger:public Logger{
vector<string> ent_;
public:ListLogger()=default;
void log(const string& lv,const string& m)override{
if(lv.empty())throw invalid_argument("Empty level");
ent_.push_back("["+lv+"] "+m);
}
const vector<string>& entries()const{return ent_;}
size_t size()const{return ent_.size();}
static string doc(){return"In-memory list logger.";}
};
class StreamLogger:public Logger{
ostream& os_;
public:explicit StreamLogger(ostream& os):os_(os){}
void log(const string& lv,const string& m)override{
if(lv.empty())throw invalid_argument("Empty level");
os_<<"["<<lv<<"] "<<m<<"\n";
}
static string doc(){return"Stream logger.";}
};
class NullLogger:public Logger{
public:NullLogger()=default;
void log(const string&,const string&)override{}
static string doc(){return"Null logger.";}
};
class OrderService{
shared_ptr<Logger> log_;
public:explicit OrderService(shared_ptr<Logger> l):log_(move(l)){
if(!log_)throw invalid_argument("Null logger");
}
bool place_order(const string& id,int q){
if(id.empty()){log_->log("ERROR","empty id");return false;}
if(q<=0){log_->log("ERROR","bad qty "+to_string(q)+" for "+id);return false;}
log_->log("INFO","placed "+id+" qty="+to_string(q));
return true;
}
static string doc(){return"Order service.";}
};
static void test_loggers_all(){
static_assert(is_abstract_v<Logger>&&!is_constructible_v<Logger>);
auto ll=make_shared<ListLogger>();OrderService s(ll);
assert(s.place_order("ORD-101",3)&&!s.place_order("ORD-102",0));
assert(!s.place_order("",2)&&ll->size()==3);
assert(ll->entries()[0]=="[INFO] placed ORD-101 qty=3");
assert(ll->entries()[1]=="[ERROR] bad qty 0 for ORD-102");
assert(ll->entries()[2]=="[ERROR] empty id");
ostringstream o;auto sl=make_shared<StreamLogger>(o);OrderService ss(sl);
assert(ss.place_order("ORD-201",1)&&o.str()=="[INFO] placed ORD-201 qty=1\n");
auto nl=make_shared<NullLogger>();OrderService ns(nl);
assert(ns.place_order("ORD-301",5)&&!ns.place_order("ORD-302",-1));
}
static void test_loggers_err(){
assert(!Logger::doc().empty()&&!ListLogger::doc().empty());
assert(!StreamLogger::doc().empty()&&!NullLogger::doc().empty());
assert(!OrderService::doc().empty());
}
int main(){
test_loggers_all();test_loggers_err();
auto ml=make_shared<ListLogger>();auto cl=make_shared<StreamLogger>(cout);
auto sl=make_shared<NullLogger>();
OrderService s1(ml),s2(cl),s3(sl);
s1.place_order("A-1",2);s1.place_order("A-2",-4);
s2.place_order("B-1",10);s2.place_order("B-2",0);s3.place_order("C-1",7);
for(const string& l:ml->entries())cout<<"ListLogger entry -> "<<l<<"\n";
return 0;
}