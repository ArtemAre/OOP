#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class CPU {
private:
    std::string name_;
    std::string spec_info_;
    double price_;

public:
    CPU(std::string name, std::string spec_info, double price)
        : name_(std::move(name)), spec_info_(std::move(spec_info)), price_(price) {
        if (name_.empty() || spec_info_.empty() || !std::isfinite(price_) || price_ < 0.0) {
            throw std::invalid_argument("Invalid CPU arguments");
        }
    }

    const std::string& name() const {
        return name_;
    }

    const std::string& spec_info() const {
        return spec_info_;
    }

    double price() const {
        return price_;
    }

    static std::string doc() {
        return "CPU part owned by Computer (композиція) with name, specification, and price.";
    }
};

class RAM {
private:
    std::string name_;
    std::string spec_info_;
    double price_;

public:
    RAM(std::string name, std::string spec_info, double price)
        : name_(std::move(name)), spec_info_(std::move(spec_info)), price_(price) {
        if (name_.empty() || spec_info_.empty() || !std::isfinite(price_) || price_ < 0.0) {
            throw std::invalid_argument("Invalid RAM arguments");
        }
    }

    const std::string& name() const {
        return name_;
    }

    const std::string& spec_info() const {
        return spec_info_;
    }

    double price() const {
        return price_;
    }

    static std::string doc() {
        return "RAM part owned by Computer (композиція) with name, specification, and price.";
    }
};

class Disk {
private:
    std::string name_;
    std::string spec_info_;
    double price_;

public:
    Disk(std::string name, std::string spec_info, double price)
        : name_(std::move(name)), spec_info_(std::move(spec_info)), price_(price) {
        if (name_.empty() || spec_info_.empty() || !std::isfinite(price_) || price_ < 0.0) {
            throw std::invalid_argument("Invalid Disk arguments");
        }
    }

    const std::string& name() const {
        return name_;
    }

    const std::string& spec_info() const {
        return spec_info_;
    }

    double price() const {
        return price_;
    }

    static std::string doc() {
        return "Disk part owned by Computer (композиція) with name, specification, and price.";
    }
};

class Computer {
private:
    std::string model_;
    std::unique_ptr<CPU> cpu_;
    std::unique_ptr<RAM> ram_;
    std::unique_ptr<Disk> disk_;

public:
    Computer(
        std::string model,
        std::string cpu_name,
        std::string cpu_spec,
        double cpu_price,
        std::string ram_name,
        std::string ram_spec,
        double ram_price,
        std::string disk_name,
        std::string disk_spec,
        double disk_price
    )
        : model_(std::move(model)),
          cpu_(std::make_unique<CPU>(std::move(cpu_name), std::move(cpu_spec), cpu_price)),
          ram_(std::make_unique<RAM>(std::move(ram_name), std::move(ram_spec), ram_price)),
          disk_(std::make_unique<Disk>(std::move(disk_name), std::move(disk_spec), disk_price)) {
        if (model_.empty()) {
            throw std::invalid_argument("Computer model cannot be empty");
        }
    }

    double total_price() const {
        return cpu_->price() + ram_->price() + disk_->price();
    }

    std::string spec() const {
        std::ostringstream oss;
        oss.setf(std::ios::fixed);
        oss.precision(2);
        oss << model_ << ":\n"
            << "  CPU: " << cpu_->name() << " (" << cpu_->spec_info() << ") - $" << cpu_->price() << "\n"
            << "  RAM: " << ram_->name() << " (" << ram_->spec_info() << ") - $" << ram_->price() << "\n"
            << "  Disk: " << disk_->name() << " (" << disk_->spec_info() << ") - $" << disk_->price() << "\n"
            << "  Total: $" << total_price();
        return oss.str();
    }

    static std::string doc() {
        return "Computer creates and owns CPU, RAM, and Disk via композиція and computes total_price() and spec().";
    }
};

static void test_computer_composition_and_docstrings() {
    assert(Computer::doc().find("композиція") != std::string::npos);
    assert(CPU::doc().find("композиція") != std::string::npos);
    assert(RAM::doc().find("композиція") != std::string::npos);
    assert(Disk::doc().find("композиція") != std::string::npos);

    Computer pc("Workstation", "Ryzen 7", "8C/16T", 300.0, "DDR5", "32GB 6000MHz", 120.0, "NVMe", "1TB PCIe4", 80.0);
    assert(std::abs(pc.total_price() - 500.0) < 1e-9);
}

static void test_computer_spec_formatting() {
    Computer pc("Desktop", "Core i5", "4C/4T", 150.5, "DDR4", "16GB", 50.25, "SSD", "512GB", 45.25);
    const std::string expected =
        "Desktop:\n"
        "  CPU: Core i5 (4C/4T) - $150.50\n"
        "  RAM: DDR4 (16GB) - $50.25\n"
        "  Disk: SSD (512GB) - $45.25\n"
        "  Total: $246.00";
    assert(pc.spec() == expected);
}

static void test_computer_validation() {
    bool negative_price_threw = false;
    try {
        Computer bad("PC", "CPU", "spec", -10.0, "RAM", "16GB", 50.0, "Disk", "1TB", 70.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        negative_price_threw = true;
    }
    assert(negative_price_threw);

    bool empty_model_threw = false;
    try {
        Computer bad("", "CPU", "spec", 100.0, "RAM", "16GB", 50.0, "Disk", "1TB", 70.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        empty_model_threw = true;
    }
    assert(empty_model_threw);
}

int main() {
    test_computer_composition_and_docstrings();
    test_computer_spec_formatting();
    test_computer_validation();

    Computer rig1(
        "Linux Dev Box",
        "Core i3-8100",
        "4 cores, 3.60 GHz",
        115.0,
        "Kingston Fury",
        "16GB DDR4",
        48.0,
        "Samsung 980",
        "1TB NVMe",
        72.0
    );
    Computer rig2(
        "Compact Node",
        "Ryzen 5",
        "6 cores, 4.4 GHz",
        160.0,
        "Crucial",
        "32GB DDR4",
        75.0,
        "WD Blue",
        "2TB SATA",
        95.0
    );

    std::cout << rig1.spec() << "\n\n";
    std::cout << rig2.spec() << "\n";

    return 0;
}