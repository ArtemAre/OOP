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

template<typename Entity>class Repository{
protected:Repository()=default;
public:virtual ~Repository()=default;
virtual void add(const Entity& e)=0;virtual Entity get(int id)const=0;
virtual vector<Entity> all()const=0;virtual void remove(int id)=0;
static string doc(){return"Repository interface.";}
};
class Student{
int id_;string name_;
public:Student(int id,string n):id_(id),name_(move(n)){
if(id_<=0)throw invalid_argument("Bad id");
if(name_.empty())throw invalid_argument("Empty name");
}
int id()const{return id_;}const string& name()const{return name_;}
bool operator==(const Student& o)const{return id_==o.id_&&name_==o.name_;}
static string doc(){return"Student entity.";}
};
class InMemoryRepository:public Repository<Student>{
unordered_map<int,Student> items_;vector<int> ord_;
public:InMemoryRepository()=default;
void add(const Student& e)override{
if(items_.find(e.id())!=items_.end())
throw invalid_argument("Dup id: "+to_string(e.id()));
items_.emplace(e.id(),e);ord_.push_back(e.id());
}
Student get(int id)const override{
const auto it=items_.find(id);
if(it==items_.end())throw out_of_range("No id: "+to_string(id));
return it->second;
}
vector<Student> all()const override{
vector<Student> r;for(int id:ord_)r.push_back(items_.at(id));return r;
}
void remove(int id)override{
const auto it=items_.find(id);
if(it==items_.end())throw out_of_range("No id: "+to_string(id));
items_.erase(it);
const auto p=find(ord_.begin(),ord_.end(),id);if(p!=ord_.end())ord_.erase(p);
}
static string doc(){return"In-memory student repo.";}
};
static void test_repo_all(){
static_assert(is_abstract_v<Repository<Student>>);
static_assert(!is_constructible_v<Repository<Student>>);
InMemoryRepository r;
r.add(Student(1,"Anna"));r.add(Student(2,"Bohdan"));r.add(Student(3,"Olena"));
assert(r.get(2).name()=="Bohdan"&&r.all().size()==3&&r.all()[1].id()==2);
r.remove(2);assert(r.all().size()==2&&r.all()[0].id()==1&&r.all()[1].id()==3);
}
static void test_repo_err(){
InMemoryRepository r;r.add(Student(10,"Tarasa"));
bool e1=false,e2=false,e3=false;
try{r.add(Student(10,"Other"));}catch(const invalid_argument&){e1=true;}
try{(void)r.get(999);}catch(const out_of_range&){e2=true;}
try{r.remove(999);}catch(const out_of_range&){e3=true;}
assert(e1&&e2&&e3&&!Repository<Student>::doc().empty());
assert(!Student::doc().empty()&&!InMemoryRepository::doc().empty());
}
int main(){
test_repo_all();test_repo_err();
unique_ptr<Repository<Student>> repo=make_unique<InMemoryRepository>();
repo->add(Student(101,"Ivan"));repo->add(Student(102,"Maria"));
repo->add(Student(103,"Denys"));repo->remove(102);
cout<<"Fetched #103: "<<repo->get(103).name()<<"\n";
for(const Student& s:repo->all())
cout<<"Student("<<s.id()<<", "<<s.name()<<")\n";
return 0;
}