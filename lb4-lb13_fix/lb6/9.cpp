#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static void chk_ne(const string& v,const char* m){
if(v.empty())throw invalid_argument(m);
}
static string join_b(const vector<string>& it,const string& p){
string o;for(size_t i=0;i<it.size();++i){o+=p+it[i];if(i+1<it.size())o+="\n";}
return o;
}
class DocElement{
public:virtual ~DocElement()=default;static string doc(){return"Base.";}
};
class Heading:public DocElement{
string t_;int l_;public:
Heading(string t,int l=1):t_(move(t)),l_(l){
chk_ne(t_,"Empty h");if(l_<1||l_>6)throw invalid_argument("Bad lvl");
}
const string& text()const{return t_;}int level()const{return l_;}
static string doc(){return"Heading.";}
};
class Paragraph:public DocElement{
string t_;public:
explicit Paragraph(string t):t_(move(t)){chk_ne(t_,"Empty p");}
const string& text()const{return t_;}static string doc(){return"Para.";}
};
class BulletList:public DocElement{
vector<string> it_;public:
explicit BulletList(vector<string> it):it_(move(it)){
if(it_.empty())throw invalid_argument("Empty list");
for(const auto& s:it_)chk_ne(s,"Empty item");
}
const vector<string>& items()const{return it_;}
static string doc(){return"List.";}
};
class Renderer{
public:virtual ~Renderer()=default;
virtual string render_heading(const Heading& h)const=0;
virtual string render_paragraph(const Paragraph& p)const=0;
virtual string render_list(const BulletList& l)const=0;
static string doc(){return"Renderer.";}
};
class PlainText:public Renderer{
public:
string render_heading(const Heading& h)const override{return h.text();}
string render_paragraph(const Paragraph& p)const override{return p.text();}
string render_list(const BulletList& l)const override{return join_b(l.items(),"* ");}
static string doc(){return"Plain.";}
};
class Markdown:public Renderer{
public:
string render_heading(const Heading& h)const override{
return string(static_cast<size_t>(h.level()),'#')+" "+h.text();
}
string render_paragraph(const Paragraph& p)const override{return p.text();}
string render_list(const BulletList& l)const override{return join_b(l.items(),"- ");}
static string doc(){return"MD.";}
};
class Html:public Renderer{
public:
string render_heading(const Heading& h)const override{
const string g="h"+to_string(h.level());return"<"+g+">"+h.text()+"</"+g+">";
}
string render_paragraph(const Paragraph& p)const override{return"<p>"+p.text()+"</p>";}
string render_list(const BulletList& l)const override{
string o="<ul>\n";for(const auto& s:l.items())o+="  <li>"+s+"</li>\n";
return o+"</ul>";
}
static string doc(){return"HTML.";}
};
class Document{
vector<const DocElement*> e_;public:
Document()=default;explicit Document(vector<const DocElement*> e):e_(move(e)){}
void add(const DocElement* e){if(!e)throw invalid_argument("Null");e_.push_back(e);}
string render(const Renderer& r)const{
string o;for(size_t i=0;i<e_.size();++i){const DocElement* x=e_[i];
if(const auto* h=dynamic_cast<const Heading*>(x))o+=r.render_heading(*h);
else if(const auto* p=dynamic_cast<const Paragraph*>(x))o+=r.render_paragraph(*p);
else if(const auto* l=dynamic_cast<const BulletList*>(x))o+=r.render_list(*l);
if(i+1<e_.size())o+="\n\n";}return o;
}
static string doc(){return"Doc.";}
};
static void test_doc_all(){
const Heading h("Overview",2);const Paragraph p("First paragraph.");
const BulletList l({"Alpha","Beta"});Document d;d.add(&h);d.add(&p);d.add(&l);
const PlainText pt;const Markdown md;const Html html;
assert(d.render(pt)=="Overview\n\nFirst paragraph.\n\n* Alpha\n* Beta");
assert(d.render(md)=="## Overview\n\nFirst paragraph.\n\n- Alpha\n- Beta");
const string exp="<h2>Overview</h2>\n\n<p>First paragraph.</p>\n\n";
assert(d.render(html)==exp+"<ul>\n  <li>Alpha</li>\n  <li>Beta</li>\n</ul>");
vector<unique_ptr<DocElement>> own;
own.push_back(make_unique<Heading>("Title",1));
own.push_back(make_unique<Paragraph>("Body text."));
own.push_back(make_unique<BulletList>(vector<string>{"One","Two"}));
Document d2;for(const auto& it:own)d2.add(it.get());
assert(d2.render(md)=="# Title\n\nBody text.\n\n- One\n- Two");
}
static void test_doc_err(){
bool e1=false,e2=false;
try{Heading b("Bad",7);(void)b;}catch(...){e1=true;}
try{BulletList b({});(void)b;}catch(...){e2=true;}
assert(e1&&e2&&!DocElement::doc().empty()&&!Heading::doc().empty());
assert(!Paragraph::doc().empty()&&!BulletList::doc().empty());
assert(!Renderer::doc().empty()&&!PlainText::doc().empty());
assert(!Markdown::doc().empty()&&!Html::doc().empty()&&!Document::doc().empty());
}
int main(){
test_doc_all();test_doc_err();
const Heading t("Architecture Notes",1);
const Paragraph i("Polymorphic document rendering demo.");
const BulletList b({"Decoupled formatters","Single e tree","Ext"});
const Document r({&t,&i,&b});const PlainText pt;const Markdown md;const Html html;
cout<<r.render(pt)<<"\n---\n"<<r.render(md)<<"\n---\n"<<r.render(html)<<"\n";
return 0;}