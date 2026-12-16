#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

class KeyError:public out_of_range{
public:explicit KeyError(const string& k):out_of_range("Key not found: "+k){}
static string doc(){return"Missing key exception.";}
};
class Storage{
protected:Storage()=default;
public:virtual ~Storage()=default;
virtual void save(const string& k,const string& v)=0;
virtual string load(const string& k)const=0;
virtual void delete_key(const string& k)=0;
virtual vector<string> keys()const=0;
static string doc(){return"KV storage interface.";}
};
class MemoryStorage:public Storage{
unordered_map<string,string> d_;vector<string> ord_;
public:MemoryStorage()=default;
explicit MemoryStorage(const vector<pair<string,string>>& init){
for(const auto& [k,v]:init)save(k,v);
}
void save(const string& k,const string& v)override{
if(k.empty())throw invalid_argument("Empty key");
if(d_.find(k)==d_.end())ord_.push_back(k);
d_[k]=v;
}
string load(const string& k)const override{
const auto it=d_.find(k);if(it==d_.end())throw KeyError(k);return it->second;
}
void delete_key(const string& k)override{
const auto it=d_.find(k);if(it==d_.end())throw KeyError(k);
d_.erase(it);
const auto vit=find(ord_.begin(),ord_.end(),k);if(vit!=ord_.end())ord_.erase(vit);
}
vector<string> keys()const override{return ord_;}
static string doc(){return"In-memory storage.";}
};
class CountingStorage:public Storage{
shared_ptr<Storage> in_;
mutable size_t sc_=0,lc_=0,dc_=0,kc_=0;
public:explicit CountingStorage(shared_ptr<Storage> in):in_(move(in)){
if(!in_)throw invalid_argument("Null storage");
}
void save(const string& k,const string& v)override{++sc_;in_->save(k,v);}
string load(const string& k)const override{++lc_;return in_->load(k);}
void delete_key(const string& k)override{++dc_;in_->delete_key(k);}
vector<string> keys()const override{++kc_;return in_->keys();}
size_t save_count()const{return sc_;}size_t load_count()const{return lc_;}
size_t delete_count()const{return dc_;}size_t keys_count()const{return kc_;}
size_t total_operations()const{return sc_+lc_+dc_+kc_;}
static string doc(){return"Counting storage wrapper.";}
};
static string backup_doc(){return"Copy keys from src to dst.";}
static size_t backup(const Storage& src,Storage& dst){
size_t n=0;for(const string& k:src.keys()){dst.save(k,src.load(k));++n;}return n;
}
static void test_storage_all(){
static_assert(is_abstract_v<Storage>&&!is_constructible_v<Storage>);
MemoryStorage m;m.save("host","localhost");m.save("port","5432");
assert(m.keys().size()==2&&m.load("host")=="localhost");
m.delete_key("port");assert(m.keys().size()==1&&m.keys()[0]=="host");
auto rs=make_shared<MemoryStorage>(vector<pair<string,string>>{
{"user","admin"},{"retries","3"},{"mode","strict"}});
auto cs=make_shared<CountingStorage>(rs);
auto rd=make_shared<MemoryStorage>();auto cd=make_shared<CountingStorage>(rd);
assert(backup(*cs,*cd)==3&&rd->load("mode")=="strict");
assert(cs->keys_count()==1&&cs->load_count()==3&&cd->save_count()==3);
assert(cs->total_operations()==4&&cd->total_operations()==3);
}
static void test_storage_err(){
MemoryStorage m;bool e1=false,e2=false;
try{(void)m.load("miss");}catch(const KeyError&){e1=true;}
try{m.delete_key("miss");}catch(const KeyError&){e2=true;}
assert(e1&&e2&&!Storage::doc().empty()&&!MemoryStorage::doc().empty());
assert(!CountingStorage::doc().empty()&&!KeyError::doc().empty());
assert(!backup_doc().empty());
}
int main(){
test_storage_all();test_storage_err();
auto p=make_shared<CountingStorage>(make_shared<MemoryStorage>());
p->save("service","auth");p->save("version","2.1");
auto r=make_shared<CountingStorage>(make_shared<MemoryStorage>());
const size_t n=backup(*p,*r);
cout<<"Backed up keys: "<<n<<"\nReplica 'service': "<<r->load("service")<<"\n";
cout<<"Primary ops: "<<p->total_operations()<<"\n";
cout<<"Replica ops: "<<r->total_operations()<<"\n";
return 0;
}