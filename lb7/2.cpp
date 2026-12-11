#include <cassert>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Report {
protected:
    Report() = default;

    virtual std::string header() const = 0;

    virtual std::vector<std::string> rows() const = 0;

    virtual std::string footer() const {
        return "Footer: end of report";
    }

public:
    virtual ~Report() = default;

    std::string build() const {
        std::ostringstream oss;
        oss << header() << "\n";
        for (const std::string& line : rows()) {
            oss << line << "\n";
        }
        oss << footer();
        return oss.str();
    }

    static std::string doc() {
        return "Abstract base class implementing the Template Method build() from header, rows, and footer.";
    }
};

class SalesReport : public Report {
private:
    std::string title_;
    std::map<std::string, double> sales_;

protected:
    std::string header() const override {
        return "=== " + title_ + " ===";
    }

    std::vector<std::string> rows() const override {
        std::vector<std::string> result;
        result.reserve(sales_.size());
        for (const auto& [item, amount] : sales_) {
            std::ostringstream line;
            line.setf(std::ios::fixed);
            line.precision(2);
            line << item << ": " << amount;
            result.push_back(line.str());
        }
        return result;
    }

    std::string footer() const override {
        double total = 0.0;
        for (const auto& [item, amount] : sales_) {
            (void)item;
            total += amount;
        }
        std::ostringstream oss;
        oss.setf(std::ios::fixed);
        oss.precision(2);
        oss << "Total: " << total;
        return oss.str();
    }

public:
    SalesReport(std::string title, std::map<std::string, double> sales)
        : title_(std::move(title)), sales_(std::move(sales)) {
        if (title_.empty()) {
            throw std::invalid_argument("SalesReport title cannot be empty");
        }
        for (const auto& [item, amount] : sales_) {
            if (item.empty() || !std::isfinite(amount) || amount < 0.0) {
                throw std::invalid_argument("Invalid item or amount in SalesReport");
            }
        }
    }

    static std::string doc() {
        return "Sales report formatting item-to-amount entries and computing total sum in footer.";
    }
};

class InventoryReport : public Report {
private:
    std::string warehouse_;
    std::vector<std::pair<std::string, int>> stock_;

protected:
    std::string header() const override {
        return "[Inventory: " + warehouse_ + "]";
    }

    std::vector<std::string> rows() const override {
        std::vector<std::string> result;
        result.reserve(stock_.size());
        for (const auto& [name, count] : stock_) {
            result.push_back("- " + name + " x" + std::to_string(count));
        }
        return result;
    }

public:
    InventoryReport(std::string warehouse, std::vector<std::pair<std::string, int>> stock)
        : warehouse_(std::move(warehouse)), stock_(std::move(stock)) {
        if (warehouse_.empty()) {
            throw std::invalid_argument("InventoryReport warehouse cannot be empty");
        }
        for (const auto& [name, count] : stock_) {
            if (name.empty() || count < 0) {
                throw std::invalid_argument("Invalid item name or count in InventoryReport");
            }
        }
    }

    static std::string doc() {
        return "Inventory report listing stock items and inheriting the default footer.";
    }
};

static void test_report_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Report>);
    static_assert(!std::is_constructible_v<Report>);
    assert(!Report::doc().empty());
    assert(!SalesReport::doc().empty());
    assert(!InventoryReport::doc().empty());
}

static void test_sales_report_build() {
    SalesReport report("Q4 Sales", {{"Book", 120.0}, {"Pen", 30.5}});
    const std::string output = report.build();
    const std::string expected =
        "=== Q4 Sales ===\n"
        "Book: 120.00\n"
        "Pen: 30.50\n"
        "Total: 150.50";
    assert(output == expected);
}

static void test_inventory_report_and_validation() {
    InventoryReport inv("Main Storage", {{"Sensor", 12}, {"Cable", 45}});
    const std::string output = inv.build();
    const std::string expected =
        "[Inventory: Main Storage]\n"
        "- Sensor x12\n"
        "- Cable x45\n"
        "Footer: end of report";
    assert(output == expected);

    bool threw = false;
    try {
        SalesReport bad("", {{"Item", 10.0}});
        (void)bad;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_report_abstract_and_docstrings();
    test_sales_report_build();
    test_inventory_report_and_validation();

    std::vector<std::unique_ptr<Report>> reports;
    reports.push_back(std::make_unique<SalesReport>(
        "Daily Revenue",
        std::map<std::string, double>{{"Coffee", 85.0}, {"Tea", 40.0}}
    ));
    reports.push_back(std::make_unique<InventoryReport>(
        "Depot A",
        std::vector<std::pair<std::string, int>>{{"Resistor", 200}, {"Capacitor", 150}}
    ));

    for (const auto& r : reports) {
        std::cout << r->build() << "\n\n";
    }

    return 0;
}