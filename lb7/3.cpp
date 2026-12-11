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

class KeyError : public std::out_of_range {
public:
    explicit KeyError(const std::string& key)
        : std::out_of_range("Key not found: " + key) {}

    static std::string doc() {
        return "Exception raised when a requested key is missing from storage.";
    }
};

class Storage {
protected:
    Storage() = default;

public:
    virtual ~Storage() = default;

    virtual void save(const std::string& key, const std::string& value) = 0;

    virtual std::string load(const std::string& key) const = 0;

    virtual void delete_key(const std::string& key) = 0;

    virtual std::vector<std::string> keys() const = 0;

    static std::string doc() {
        return "Abstract interface for key-value storages supporting save, load, delete_key, and keys.";
    }
};

class MemoryStorage : public Storage {
private:
    std::unordered_map<std::string, std::string> data_;
    std::vector<std::string> order_;

public:
    MemoryStorage() = default;

    explicit MemoryStorage(const std::vector<std::pair<std::string, std::string>>& initial) {
        for (const auto& [k, v] : initial) {
            save(k, v);
        }
    }

    void save(const std::string& key, const std::string& value) override {
        if (key.empty()) {
            throw std::invalid_argument("Key cannot be empty");
        }
        if (data_.find(key) == data_.end()) {
            order_.push_back(key);
        }
        data_[key] = value;
    }

    std::string load(const std::string& key) const override {
        const auto it = data_.find(key);
        if (it == data_.end()) {
            throw KeyError(key);
        }
        return it->second;
    }

    void delete_key(const std::string& key) override {
        const auto it = data_.find(key);
        if (it == data_.end()) {
            throw KeyError(key);
        }
        data_.erase(it);
        for (auto vec_it = order_.begin(); vec_it != order_.end(); ++vec_it) {
            if (*vec_it == key) {
                order_.erase(vec_it);
                break;
            }
        }
    }

    std::vector<std::string> keys() const override {
        return order_;
    }

    static std::string doc() {
        return "In-memory key-value storage throwing KeyError on missing keys.";
    }
};

class CountingStorage : public Storage {
private:
    std::shared_ptr<Storage> inner_;
    mutable std::size_t save_count_ = 0;
    mutable std::size_t load_count_ = 0;
    mutable std::size_t delete_count_ = 0;
    mutable std::size_t keys_count_ = 0;

public:
    explicit CountingStorage(std::shared_ptr<Storage> inner)
        : inner_(std::move(inner)) {
        if (!inner_) {
            throw std::invalid_argument("Underlying storage cannot be null");
        }
    }

    void save(const std::string& key, const std::string& value) override {
        ++save_count_;
        inner_->save(key, value);
    }

    std::string load(const std::string& key) const override {
        ++load_count_;
        return inner_->load(key);
    }

    void delete_key(const std::string& key) override {
        ++delete_count_;
        inner_->delete_key(key);
    }

    std::vector<std::string> keys() const override {
        ++keys_count_;
        return inner_->keys();
    }

    std::size_t save_count() const {
        return save_count_;
    }

    std::size_t load_count() const {
        return load_count_;
    }

    std::size_t delete_count() const {
        return delete_count_;
    }

    std::size_t keys_count() const {
        return keys_count_;
    }

    std::size_t total_operations() const {
        return save_count_ + load_count_ + delete_count_ + keys_count_;
    }

    static std::string doc() {
        return "Storage wrapper that counts save, load, delete_key, and keys operations.";
    }
};

static std::string backup_doc() {
    return "Copies all entries from src Storage to dst Storage and returns the number of transferred items.";
}

static std::size_t backup(const Storage& src, Storage& dst) {
    std::size_t copied = 0;
    const std::vector<std::string> src_keys = src.keys();
    for (const std::string& k : src_keys) {
        dst.save(k, src.load(k));
        ++copied;
    }
    return copied;
}

static void test_storage_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Storage>);
    static_assert(!std::is_constructible_v<Storage>);
    assert(!Storage::doc().empty());
    assert(!MemoryStorage::doc().empty());
    assert(!CountingStorage::doc().empty());
    assert(!KeyError::doc().empty());
    assert(!backup_doc().empty());
}

static void test_memory_storage_and_key_error() {
    MemoryStorage mem;
    mem.save("host", "localhost");
    mem.save("port", "5432");

    assert(mem.keys().size() == 2);
    assert(mem.load("host") == "localhost");
    assert(mem.load("port") == "5432");

    mem.delete_key("port");
    assert(mem.keys().size() == 1);
    assert(mem.keys()[0] == "host");

    bool load_missing_threw = false;
    try {
        (void)mem.load("missing");
    } catch (const KeyError&) {
        load_missing_threw = true;
    }
    assert(load_missing_threw);

    bool delete_missing_threw = false;
    try {
        mem.delete_key("missing");
    } catch (const KeyError&) {
        delete_missing_threw = true;
    }
    assert(delete_missing_threw);
}

static void test_counting_storage_and_backup() {
    auto raw_src = std::make_shared<MemoryStorage>(
        std::vector<std::pair<std::string, std::string>>{
            {"user", "admin"},
            {"retries", "3"},
            {"mode", "strict"}
        }
    );
    auto counted_src = std::make_shared<CountingStorage>(raw_src);

    auto raw_dst = std::make_shared<MemoryStorage>();
    auto counted_dst = std::make_shared<CountingStorage>(raw_dst);

    const std::size_t transferred = backup(*counted_src, *counted_dst);
    assert(transferred == 3);
    assert(raw_dst->load("user") == "admin");
    assert(raw_dst->load("retries") == "3");
    assert(raw_dst->load("mode") == "strict");

    assert(counted_src->keys_count() == 1);
    assert(counted_src->load_count() == 3);
    assert(counted_dst->save_count() == 3);
    assert(counted_src->total_operations() == 4);
    assert(counted_dst->total_operations() == 3);
}

int main() {
    test_storage_abstract_and_docstrings();
    test_memory_storage_and_key_error();
    test_counting_storage_and_backup();

    auto primary = std::make_shared<CountingStorage>(std::make_shared<MemoryStorage>());
    primary->save("service", "auth");
    primary->save("version", "2.1");

    auto replica = std::make_shared<CountingStorage>(std::make_shared<MemoryStorage>());
    const std::size_t count = backup(*primary, *replica);

    std::cout << "Backed up keys: " << count << "\n";
    std::cout << "Replica 'service': " << replica->load("service") << "\n";
    std::cout << "Primary ops: " << primary->total_operations() << "\n";
    std::cout << "Replica ops: " << replica->total_operations() << "\n";

    return 0;
}