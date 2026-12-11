#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

template <typename T, typename = void>
struct is_drawable : std::false_type {};

template <typename T>
struct is_drawable<
    T,
    std::void_t<decltype(std::declval<const T&>().draw())>
> : std::is_same<std::decay_t<decltype(std::declval<const T&>().draw())>, std::string> {};

template <typename T>
inline constexpr bool is_drawable_v = is_drawable<T>::value;

class Drawable {
protected:
    Drawable() = default;

public:
    virtual ~Drawable() = default;

    virtual std::string draw() const = 0;

    static std::string doc() {
        return "Abstract protocol interface requiring a const draw() method returning std::string.";
    }
};

class Circle {
private:
    double radius_;

public:
    explicit Circle(double radius) : radius_(radius) {
        if (radius_ <= 0.0) {
            throw std::invalid_argument("Circle radius must be positive");
        }
    }

    double radius() const {
        return radius_;
    }

    std::string draw() const {
        return "Drawing Circle(r=" + std::to_string(radius_) + ")";
    }

    static std::string doc() {
        return "Standalone Circle class implementing draw() without inheriting Drawable.";
    }
};

class Label {
private:
    std::string text_;

public:
    explicit Label(std::string text) : text_(std::move(text)) {
        if (text_.empty()) {
            throw std::invalid_argument("Label text cannot be empty");
        }
    }

    const std::string& text() const {
        return text_;
    }

    std::string draw() const {
        return "Drawing Label(\"" + text_ + "\")";
    }

    static std::string doc() {
        return "Standalone Label class implementing draw() without inheriting Drawable.";
    }
};

class NonDrawableBox {
private:
    int id_;

public:
    explicit NonDrawableBox(int id) : id_(id) {}

    int id() const {
        return id_;
    }

    static std::string doc() {
        return "Non-drawable struct that does not satisfy the Drawable protocol.";
    }
};

static std::string render_all_doc() {
    return "Renders only items satisfying the Drawable protocol and returns their drawn strings.";
}

template <typename... Ts>
static std::vector<std::string> render_all(const std::vector<std::variant<Ts...>>& items) {
    std::vector<std::string> output;
    for (const auto& item : items) {
        std::visit([&output](const auto& value) {
            using ValueType = std::decay_t<decltype(value)>;
            if constexpr (is_drawable_v<ValueType>) {
                output.push_back(value.draw());
            }
        }, item);
    }
    return output;
}

static void test_drawable_protocol_and_non_instantiable() {
    static_assert(std::is_abstract_v<Drawable>);
    static_assert(!std::is_constructible_v<Drawable>);
    static_assert(!std::is_base_of_v<Drawable, Circle>);
    static_assert(!std::is_base_of_v<Drawable, Label>);
    static_assert(is_drawable_v<Circle>);
    static_assert(is_drawable_v<Label>);
    static_assert(!is_drawable_v<NonDrawableBox>);

    assert(!Drawable::doc().empty());
    assert(!Circle::doc().empty());
    assert(!Label::doc().empty());
    assert(!NonDrawableBox::doc().empty());
    assert(!render_all_doc().empty());
}

static void test_render_all_filters_conforming_items() {
    using SceneItem = std::variant<Circle, Label, NonDrawableBox, int>;
    const std::vector<SceneItem> scene{
        Circle(5.0),
        NonDrawableBox(1),
        Label("HUD"),
        42,
        Label("Score")
    };

    const std::vector<std::string> rendered = render_all(scene);
    assert(rendered.size() == 3);
    assert(rendered[0] == Circle(5.0).draw());
    assert(rendered[1] == "Drawing Label(\"HUD\")");
    assert(rendered[2] == "Drawing Label(\"Score\")");
}

static void test_empty_and_non_drawable_only() {
    using Item = std::variant<NonDrawableBox, double>;
    const std::vector<Item> only_non_drawable{
        NonDrawableBox(10),
        3.14
    };

    const std::vector<std::string> rendered = render_all(only_non_drawable);
    assert(rendered.empty());
}

int main() {
    test_drawable_protocol_and_non_instantiable();
    test_render_all_filters_conforming_items();
    test_empty_and_non_drawable_only();

    using CanvasItem = std::variant<Circle, Label, NonDrawableBox>;
    const std::vector<CanvasItem> canvas{
        Circle(2.5),
        NonDrawableBox(7),
        Label("FPS: 60")
    };

    for (const std::string& line : render_all(canvas)) {
        std::cout << line << "\n";
    }

    return 0;
}