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
private:
    std::string name_;
    double salary_;
    std::vector<std::weak_ptr<Team>> teams_;

    friend class Team;

    void attach_team(const std::shared_ptr<Team>& team) {
        const bool already = std::any_of(
            teams_.begin(),
            teams_.end(),
            [&team](const std::weak_ptr<Team>& wp) {
                const auto sp = wp.lock();
                return sp && sp.get() == team.get();
            }
        );
        if (!already) {
            teams_.push_back(team);
        }
    }

    void detach_team(const Team* team_ptr) {
        teams_.erase(
            std::remove_if(
                teams_.begin(),
                teams_.end(),
                [team_ptr](const std::weak_ptr<Team>& wp) {
                    const auto sp = wp.lock();
                    return !sp || sp.get() == team_ptr;
                }
            ),
            teams_.end()
        );
    }

public:
    Employee(std::string name, double salary)
        : name_(std::move(name)), salary_(salary) {
        if (name_.empty() || !std::isfinite(salary_) || salary_ < 0.0) {
            throw std::invalid_argument("Invalid Employee name or salary");
        }
    }

    const std::string& name() const {
        return name_;
    }

    double salary() const {
        return salary_;
    }

    std::vector<std::string> team_names() const;

    static std::string doc() {
        return "Independent Employee entity participating in multiple Teams via агрегація (many-to-many).";
    }
};

class Team : public std::enable_shared_from_this<Team> {
private:
    std::string name_;
    std::vector<std::shared_ptr<Employee>> members_;

public:
    explicit Team(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Team name cannot be empty");
        }
    }

    ~Team() {
        for (const auto& member : members_) {
            if (member) {
                member->detach_team(this);
            }
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t member_count() const {
        return members_.size();
    }

    bool has_member(const std::shared_ptr<Employee>& employee) const {
        if (!employee) {
            return false;
        }
        return std::any_of(
            members_.begin(),
            members_.end(),
            [&employee](const std::shared_ptr<Employee>& m) {
                return m.get() == employee.get();
            }
        );
    }

    void add_member(const std::shared_ptr<Employee>& employee) {
        if (!employee) {
            throw std::invalid_argument("Cannot add null Employee to Team");
        }
        if (has_member(employee)) {
            throw std::invalid_argument("Employee is already a member of this team");
        }
        members_.push_back(employee);
        employee->attach_team(shared_from_this());
    }

    void remove_member(const std::shared_ptr<Employee>& employee) {
        if (!employee) {
            throw std::invalid_argument("Cannot remove null Employee from Team");
        }
        const auto it = std::find_if(
            members_.begin(),
            members_.end(),
            [&employee](const std::shared_ptr<Employee>& m) {
                return m.get() == employee.get();
            }
        );
        if (it == members_.end()) {
            throw std::out_of_range("Employee is not a member of this team");
        }
        members_.erase(it);
        employee->detach_team(this);
    }

    double total_salary() const {
        double sum = 0.0;
        for (const auto& member : members_) {
            sum += member->salary();
        }
        return sum;
    }

    static std::string doc() {
        return "Team aggregates independent Employee instances via агрегація (many-to-many) and computes total_salary().";
    }
};

inline std::vector<std::string> Employee::team_names() const {
    std::vector<std::string> result;
    for (const auto& wp : teams_) {
        if (const auto sp = wp.lock()) {
            result.push_back(sp->name());
        }
    }
    return result;
}

static void test_many_to_many_and_docstrings() {
    assert(Employee::doc().find("агрегація") != std::string::npos);
    assert(Team::doc().find("агрегація") != std::string::npos);

    auto alice = std::make_shared<Employee>("Alice", 2000.0);
    auto bob = std::make_shared<Employee>("Bob", 2500.0);
    auto core_team = std::make_shared<Team>("Core");
    auto infra_team = std::make_shared<Team>("Infra");

    core_team->add_member(alice);
    core_team->add_member(bob);
    infra_team->add_member(alice);

    assert(core_team->member_count() == 2);
    assert(infra_team->member_count() == 1);
    assert(alice->team_names().size() == 2);
    assert(bob->team_names().size() == 1);
    assert(std::abs(core_team->total_salary() - 4500.0) < 1e-9);
    assert(std::abs(infra_team->total_salary() - 2000.0) < 1e-9);
}

static void test_remove_member_updates_both_sides() {
    auto alice = std::make_shared<Employee>("Alice", 1800.0);
    auto team_a = std::make_shared<Team>("Alpha");
    auto team_b = std::make_shared<Team>("Beta");

    team_a->add_member(alice);
    team_b->add_member(alice);
    assert(alice->team_names().size() == 2);

    team_a->remove_member(alice);
    assert(!team_a->has_member(alice));
    assert(std::abs(team_a->total_salary() - 0.0) < 1e-9);
    assert(team_b->has_member(alice));
    assert(alice->team_names().size() == 1);
    assert(alice->team_names()[0] == "Beta");
}

static void test_duplicate_and_missing_member_errors() {
    auto charlie = std::make_shared<Employee>("Charlie", 1500.0);
    auto team = std::make_shared<Team>("QA");

    team->add_member(charlie);

    bool duplicate_threw = false;
    try {
        team->add_member(charlie);
    } catch (const std::invalid_argument&) {
        duplicate_threw = true;
    }
    assert(duplicate_threw);

    team->remove_member(charlie);

    bool missing_remove_threw = false;
    try {
        team->remove_member(charlie);
    } catch (const std::out_of_range&) {
        missing_remove_threw = true;
    }
    assert(missing_remove_threw);
}

int main() {
    test_many_to_many_and_docstrings();
    test_remove_member_updates_both_sides();
    test_duplicate_and_missing_member_errors();

    auto dev1 = std::make_shared<Employee>("Dmytro", 3000.0);
    auto dev2 = std::make_shared<Employee>("Kateryna", 3200.0);
    auto dev3 = std::make_shared<Employee>("Maksym", 2400.0);

    auto backend = std::make_shared<Team>("Backend");
    auto ml = std::make_shared<Team>("ML");

    backend->add_member(dev1);
    backend->add_member(dev2);
    ml->add_member(dev2);
    ml->add_member(dev3);

    std::cout << backend->name() << " total salary: " << backend->total_salary() << "\n";
    std::cout << ml->name() << " total salary: " << ml->total_salary() << "\n";
    std::cout << dev2->name() << " teams count: " << dev2->team_names().size() << "\n";

    backend->remove_member(dev2);
    std::cout << backend->name() << " total salary after removal: " << backend->total_salary() << "\n";
    std::cout << dev2->name() << " teams count after removal: " << dev2->team_names().size() << "\n";

    return 0;
}