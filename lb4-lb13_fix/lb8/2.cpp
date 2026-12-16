#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
class Part {
private:
    std::string n_, s_;
    double p_;
public:
    Part(std::string n, std::string s, double p)
        : n_(std::move(n)), s_(std::move(s)), p_(p) {
        if (n_.empty() || s_.empty() || !std::isfinite(p) || p < 0.0)
            throw std::invalid_argument("Bad part");
    }
    const std::string& name() const { return n_; }
    const std::string& info() const { return s_; }
    double price() const { return p_; }
    static std::string doc() { return "Part in Computer (композиція)."; }
};
class CPU : public Part {
public:
    using Part::Part;
    static std::string doc() { return "CPU in Computer (композиція)."; }
};
class RAM : public Part {
public:
    using Part::Part;
    static std::string doc() { return "RAM in Computer (композиція)."; }
};
class Disk : public Part {
public:
    using Part::Part;
    static std::string doc() { return "Disk in Computer (композиція)."; }
};
class Computer {
private:
    std::string m_;
    std::unique_ptr<CPU> c_;
    std::unique_ptr<RAM> r_;
    std::unique_ptr<Disk> d_;
    static void fmt(std::ostringstream& o, const char* t, const Part& p) {
        o << "  " << t << ": " << p.name() << " (" << p.info() << ") - $"
          << std::fixed << std::setprecision(2) << p.price() << "\n";
    }
public:
    Computer(std::string m, CPU c, RAM r, Disk d)
        : m_(std::move(m)), c_(std::make_unique<CPU>(std::move(c))),
          r_(std::make_unique<RAM>(std::move(r))),
          d_(std::make_unique<Disk>(std::move(d))) {
        if (m_.empty()) throw std::invalid_argument("Empty model");
    }
    double total_price() const { return c_->price() + r_->price() + d_->price(); }
    std::string spec() const {
        std::ostringstream o;
        o << m_ << ":\n";
        fmt(o, "CPU", *c_);
        fmt(o, "RAM", *r_);
        fmt(o, "Disk", *d_);
        o << "  Total: $" << std::fixed << std::setprecision(2) << total_price();
        return o.str();
    }
    static std::string doc() { return "Computer owns parts (композиція)."; }
};
static void test_comp() {
    assert(Computer::doc().find("композиція") != std::string::npos);
    assert(CPU::doc().find("композиція") != std::string::npos);
    Computer pc("WS", CPU("R7", "8C", 300.0), RAM("DDR5", "32G", 120.0),
                Disk("NVMe", "1T", 80.0));
    assert(std::abs(pc.total_price() - 500.0) < 1e-9);
}
static void test_spec() {
    Computer pc("DT", CPU("i5", "4C", 150.5), RAM("DDR4", "16G", 50.25),
                Disk("SSD", "512G", 45.25));
    const std::string exp =
        "DT:\n  CPU: i5 (4C) - $150.50\n  RAM: DDR4 (16G) - $50.25\n"
        "  Disk: SSD (512G) - $45.25\n  Total: $246.00";
    assert(pc.spec() == exp);
}
static void test_err() {
    bool bp = false, bm = false;
    try { (void)CPU("C", "S", -1.0); }
    catch (const std::invalid_argument&) { bp = true; }
    try {
        (void)Computer("", CPU("C", "S", 10.0), RAM("R", "S", 10.0),
                     Disk("D", "S", 10.0));
    } catch (const std::invalid_argument&) { bm = true; }
    assert(bp && bm);
}
int main() {
    test_comp();
    test_spec();
    test_err();
    Computer pc("Box", CPU("i3", "4C", 115.0), RAM("DDR4", "16G", 48.0),
                Disk("NVMe", "1T", 72.0));
    std::cout << pc.spec() << "\n";
    return 0;
}