#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

class File {
private:
    std::string name_;
    std::size_t size_;

public:
    File(std::string name, std::size_t size)
        : name_(std::move(name)), size_(size) {
        if (name_.empty()) {
            throw std::invalid_argument("File name cannot be empty");
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t size() const {
        return size_;
    }

    std::size_t total_size() const {
        return size_;
    }

    std::size_t count_files() const {
        return 1;
    }

    std::optional<std::string> find(const std::string& target_name) const {
        if (name_ == target_name) {
            return name_;
        }
        return std::nullopt;
    }

    static std::string doc() {
        return "Leaf File node owned via рекурсивна композиція by Folder; stores name and byte size.";
    }
};

class Folder {
public:
    using Entry = std::variant<std::unique_ptr<File>, std::unique_ptr<Folder>>;

private:
    std::string name_;
    std::vector<Entry> entries_;

public:
    explicit Folder(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Folder name cannot be empty");
        }
    }

    Folder(const Folder&) = delete;
    Folder& operator=(const Folder&) = delete;
    Folder(Folder&&) noexcept = default;
    Folder& operator=(Folder&&) noexcept = default;
    ~Folder() = default;

    const std::string& name() const {
        return name_;
    }

    File& add_file(std::string file_name, std::size_t file_size) {
        auto file_ptr = std::make_unique<File>(std::move(file_name), file_size);
        File& ref = *file_ptr;
        entries_.push_back(std::move(file_ptr));
        return ref;
    }

    Folder& add_folder(std::string folder_name) {
        auto folder_ptr = std::make_unique<Folder>(std::move(folder_name));
        Folder& ref = *folder_ptr;
        entries_.push_back(std::move(folder_ptr));
        return ref;
    }

    std::size_t entry_count() const {
        return entries_.size();
    }

    std::size_t total_size() const {
        std::size_t sum = 0;
        for (const auto& entry : entries_) {
            sum += std::visit([](const auto& ptr) -> std::size_t {
                return ptr->total_size();
            }, entry);
        }
        return sum;
    }

    std::size_t count_files() const {
        std::size_t count = 0;
        for (const auto& entry : entries_) {
            count += std::visit([](const auto& ptr) -> std::size_t {
                return ptr->count_files();
            }, entry);
        }
        return count;
    }

    std::optional<std::string> find(const std::string& target_name) const {
        if (name_ == target_name) {
            return name_;
        }
        for (const auto& entry : entries_) {
            std::optional<std::string> found = std::visit(
                [&target_name, this](const auto& ptr) -> std::optional<std::string> {
                    const auto child_match = ptr->find(target_name);
                    if (!child_match.has_value()) {
                        return std::nullopt;
                    }
                    return name_ + "/" + *child_match;
                },
                entry
            );
            if (found.has_value()) {
                return found;
            }
        }
        return std::nullopt;
    }

    static std::string doc() {
        return "Composite Folder node owning child File and Folder instances via рекурсивна композиція.";
    }
};

static void test_recursive_composition_and_docstrings() {
    assert(File::doc().find("рекурсивна композиція") != std::string::npos);
    assert(Folder::doc().find("рекурсивна композиція") != std::string::npos);

    Folder root("root");
    root.add_file("notes.txt", 120);
    Folder& src = root.add_folder("src");
    src.add_file("main.cpp", 880);
    Folder& sub = src.add_folder("utils");
    sub.add_file("math.hpp", 500);

    assert(root.total_size() == 1500);
    assert(root.count_files() == 3);
    assert(src.total_size() == 1380);
    assert(src.count_files() == 2);
}

static void test_find_paths_and_missing_entries() {
    Folder root("root");
    root.add_file("readme.md", 100);
    Folder& dir = root.add_folder("dir");
    dir.add_file("file", 250);
    Folder& nested = dir.add_folder("nested");
    nested.add_file("config.json", 50);

    const auto found_file = root.find("file");
    assert(found_file.has_value());
    assert(*found_file == "root/dir/file");

    const auto found_nested = root.find("config.json");
    assert(found_nested.has_value());
    assert(*found_nested == "root/dir/nested/config.json");

    const auto found_folder = root.find("nested");
    assert(found_folder.has_value());
    assert(*found_folder == "root/dir/nested");

    const auto missing = root.find("does_not_exist.txt");
    assert(!missing.has_value());
}

static void test_validation_and_empty_folder() {
    Folder empty_folder("empty");
    assert(empty_folder.total_size() == 0);
    assert(empty_folder.count_files() == 0);
    assert(!empty_folder.find("anything").has_value());

    bool empty_file_name_threw = false;
    try {
        File bad("", 10);
        (void)bad;
    } catch (const std::invalid_argument&) {
        empty_file_name_threw = true;
    }
    assert(empty_file_name_threw);

    bool empty_folder_name_threw = false;
    try {
        Folder bad("");
        (void)bad;
    } catch (const std::invalid_argument&) {
        empty_folder_name_threw = true;
    }
    assert(empty_folder_name_threw);
}

int main() {
    test_recursive_composition_and_docstrings();
    test_find_paths_and_missing_entries();
    test_validation_and_empty_folder();

    Folder root("root");
    root.add_file("todo.txt", 64);
    Folder& dir = root.add_folder("dir");
    dir.add_file("file", 256);
    Folder& logs = dir.add_folder("logs");
    logs.add_file("app.log", 512);

    std::cout << "Total size: " << root.total_size() << " bytes\n";
    std::cout << "Total files: " << root.count_files() << "\n";
    const auto path = root.find("file");
    std::cout << "Find 'file': " << (path.has_value() ? *path : "None") << "\n";
    const auto absent = root.find("missing.bin");
    std::cout << "Find 'missing.bin': " << (absent.has_value() ? *absent : "None") << "\n";

    return 0;
}