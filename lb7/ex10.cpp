#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

class TypeError : public std::logic_error {
public:
    explicit TypeError(const std::string& message)
        : std::logic_error(message) {}

    static std::string doc() {
        return "Exception thrown when an object does not satisfy required Readable or Writable interface.";
    }
};

class Readable {
protected:
    Readable() = default;

public:
    virtual ~Readable() = default;

    virtual std::string read() const = 0;

    static std::string doc() {
        return "Abstract interface for readable sources providing read().";
    }
};

class Writable {
protected:
    Writable() = default;

public:
    virtual ~Writable() = default;

    virtual void write(const std::string& text) = 0;

    static std::string doc() {
        return "Abstract interface for writable targets providing write(text).";
    }
};

class MemoryFile : public Readable, public Writable {
private:
    std::string content_;

public:
    MemoryFile() = default;

    explicit MemoryFile(std::string initial_content)
        : content_(std::move(initial_content)) {}

    std::string read() const override {
        return content_;
    }

    void write(const std::string& text) override {
        content_ = text;
    }

    static std::string doc() {
        return "In-memory file implementing both Readable and Writable.";
    }
};

class ReadOnlyFile : public Readable {
private:
    std::string content_;

public:
    explicit ReadOnlyFile(std::string content)
        : content_(std::move(content)) {}

    std::string read() const override {
        return content_;
    }

    static std::string doc() {
        return "Read-only file implementing only Readable.";
    }
};

static std::string copy_doc() {
    return "Copies content from a Readable source to a Writable destination or throws TypeError.";
}

template <typename Src, typename Dst>
static void copy(const Src& src, Dst& dst) {
    if constexpr (!std::is_base_of_v<Readable, std::decay_t<Src>>) {
        throw TypeError("Source does not implement Readable");
    } else if constexpr (!std::is_base_of_v<Writable, std::decay_t<Dst>>) {
        throw TypeError("Destination does not implement Writable");
    } else {
        dst.write(src.read());
    }
}

static void copy_polymorphic(const Readable* src, Writable* dst) {
    if (src == nullptr) {
        throw TypeError("Source is not Readable");
    }
    if (dst == nullptr) {
        throw TypeError("Destination is not Writable");
    }
    dst->write(src->read());
}

static void test_interfaces_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Readable>);
    static_assert(!std::is_constructible_v<Readable>);
    static_assert(std::is_abstract_v<Writable>);
    static_assert(!std::is_constructible_v<Writable>);
    static_assert(std::is_base_of_v<Readable, MemoryFile>);
    static_assert(std::is_base_of_v<Writable, MemoryFile>);
    static_assert(std::is_base_of_v<Readable, ReadOnlyFile>);
    static_assert(!std::is_base_of_v<Writable, ReadOnlyFile>);

    assert(!TypeError::doc().empty());
    assert(!Readable::doc().empty());
    assert(!Writable::doc().empty());
    assert(!MemoryFile::doc().empty());
    assert(!ReadOnlyFile::doc().empty());
    assert(!copy_doc().empty());
}

static void test_copy_between_readable_and_writable() {
    const ReadOnlyFile ro_src("Immutable config data");
    MemoryFile rw_dst;

    copy(ro_src, rw_dst);
    assert(rw_dst.read() == "Immutable config data");

    const MemoryFile rw_src("Updated buffer");
    MemoryFile rw_other;
    copy(rw_src, rw_other);
    assert(rw_other.read() == "Updated buffer");
}

static void test_copy_rejects_non_writable_and_non_readable() {
    const ReadOnlyFile ro_src("Read only");
    ReadOnlyFile ro_dst("Target");

    bool dst_not_writable_threw = false;
    try {
        copy(ro_src, ro_dst);
    } catch (const TypeError&) {
        dst_not_writable_threw = true;
    }
    assert(dst_not_writable_threw);

    const std::string plain_text = "Not readable";
    MemoryFile rw_dst;

    bool src_not_readable_threw = false;
    try {
        copy(plain_text, rw_dst);
    } catch (const TypeError&) {
        src_not_readable_threw = true;
    }
    assert(src_not_readable_threw);

    bool ptr_check_threw = false;
    try {
        copy_polymorphic(&ro_src, nullptr);
    } catch (const TypeError&) {
        ptr_check_threw = true;
    }
    assert(ptr_check_threw);
}

int main() {
    test_interfaces_abstract_and_docstrings();
    test_copy_between_readable_and_writable();
    test_copy_rejects_non_writable_and_non_readable();

    std::unique_ptr<Readable> source = std::make_unique<ReadOnlyFile>("Stream payload v1");
    std::shared_ptr<MemoryFile> target = std::make_shared<MemoryFile>();

    copy_polymorphic(source.get(), target.get());
    std::cout << "Copied via polymorphic interfaces: " << target->read() << "\n";

    target->write("Stream payload v2");
    

    return 0;
}