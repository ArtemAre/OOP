#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class Team;
class Employee : public std::enable_shared_from_this<Employee> {
    std::string n_; double sal_;
    std::vector<std::weak_ptr<Team>> teams_;
    friend class Team;
    void link(const std::shared_ptr<Team>& t) {
        auto f = [&t](const auto& w) { auto s = w.lock();
            return s && s.get() == t.get();};
        if (!std::any_of(teams_.begin(), teams_.end(), f)) teams_.push_back(t);}
    void unlink(const Team* p) {
        auto rm = [p](const auto& w) { auto s = w.lock();
            return !s || s.get() == p; };
        teams_.erase(std::remove_if(teams_.begin(), teams_.end(), rm),
            teams_.end());}public:
    Employee(std::string n, double sal) : n_(std::move(n)), sal_(sal) {
        if (n_.empty() || !std::isfinite(sal_) || sal_ < 0.0)
            throw std::invalid_argument("Bad emp");
    }
    double salary() const { return sal_; }
    std::vector<std::string> teams() const;
    static std::string doc() { return "Employee in агрегація."; }
};
class Team : public std::enable_shared_from_this<Team> {
    std::string n_;
    std::vector<std::shared_ptr<Employee>> mem_;public:
    explicit Team(std::string n) : n_(std::move(n)) {
        if (n_.empty()) throw std::invalid_argument("Empty team");}
    ~Team() { for (auto& m : mem_) if (m) m->unlink(this); }
    const std::string& name() const { return n_; }
    std::size_t count() const { return mem_.size(); }
    bool has(const std::shared_ptr<Employee>& e) const {
        return e && std::any_of(mem_.begin(), mem_.end(),
            [&e](const auto& m) { return m.get() == e.get(); });}
    void add_member(const std::shared_ptr<Employee>& e) {
        if (!e || has(e)) throw std::invalid_argument("Bad add");
        mem_.push_back(e);
        e->link(shared_from_this());}
    void remove_member(const std::shared_ptr<Employee>& e) {
        if (!e) throw std::invalid_argument("Null emp");
        auto it = std::find_if(mem_.begin(), mem_.end(),
            [&e](const auto& m) { return m.get() == e.get(); });
        if (it == mem_.end()) throw std::out_of_range("Not member");
        mem_.erase(it);e->unlink(this);}
    double total_salary() const {
        double s = 0.0;
        for (const auto& m : mem_) s += m->salary();
        return s;}
    static std::string doc() { return "Team via агрегація."; }};
inline std::vector<std::string> Employee::teams() const {
    std::vector<std::string> r;
    for (const auto& w : teams_) if (auto s = w.lock()) r.push_back(s->name());
    return r;}
static void test_m2m() {
    assert(Employee::doc().find("агрегація") != std::string::npos);
    assert(Team::doc().find("агрегація") != std::string::npos);
    auto a = std::make_shared<Employee>("Alice", 2000.0);
    auto b = std::make_shared<Employee>("Bob", 2500.0);
    auto t1 = std::make_shared<Team>("Core"), t2 = std::make_shared<Team>("Ops");
    t1->add_member(a);t1->add_member(b);t2->add_member(a);
    assert(t1->count() == 2 && t2->count() == 1 && a->teams().size() == 2);
    assert(std::abs(t1->total_salary() - 4500.0) < 1e-9);
}
static void test_remove() {
    auto a = std::make_shared<Employee>("Alice", 1800.0);
    auto t1 = std::make_shared<Team>("Alpha"), t2 = std::make_shared<Team>("Beta");
    t1->add_member(a);
    t2->add_member(a);
    t1->remove_member(a);
    assert(!t1->has(a) && std::abs(t1->total_salary()) < 1e-9);
    assert(t2->has(a) && a->teams().size()==1 && a->teams()[0] == "Beta");}
static void test_err() {
    auto c = std::make_shared<Employee>("Charlie", 1500.0);
    auto t = std::make_shared<Team>("QA");
    t->add_member(c);
    bool d_err = false, m_err = false;
    try { t->add_member(c); } catch (const std::invalid_argument&) { d_err = true; }
    t->remove_member(c);
    try { t->remove_member(c); } catch (const std::out_of_range&) { m_err = true; }
    assert(d_err && m_err);}
int main() {
    test_m2m();
    test_remove();
    test_err();
    auto d1 = std::make_shared<Employee>("Dmytro", 3000.0);
    auto d2 = std::make_shared<Employee>("Kateryna", 3200.0);
    auto be = std::make_shared<Team>("Backend");
    be->add_member(d1);
    be->add_member(d2);
    std::cout << be->name() << " " << be->total_salary() << "\n";
    return 0;}