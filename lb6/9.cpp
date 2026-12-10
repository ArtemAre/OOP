#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class DocElement {
public:
    virtual ~DocElement() = default;

    static std::string doc() {
        return "Abstract base class for document elements.";
    }
};

class Heading : public DocElement {
private:
    std::string text_;
    int level_;

public:
    Heading(std::string text, int level = 1)
        : text_(std::move(text)), level_(level) {
        if (text_.empty()) {
            throw std::invalid_argument("Heading text cannot be empty");
        }
        if (level_ < 1 || level_ > 6) {
            throw std::invalid_argument("Heading level must be between 1 and 6");
        }
    }

    const std::string& text() const {
        return text_;
    }

    int level() const {
        return level_;
    }

    static std::string doc() {
        return "Heading element with title text and level (1..6).";
    }
};

class Paragraph : public DocElement {
private:
    std::string text_;

public:
    explicit Paragraph(std::string text) : text_(std::move(text)) {
        if (text_.empty()) {
            throw std::invalid_argument("Paragraph text cannot be empty");
        }
    }

    const std::string& text() const {
        return text_;
    }

    static std::string doc() {
        return "Paragraph element containing body text.";
    }
};

class BulletList : public DocElement {
private:
    std::vector<std::string> items_;

public:
    explicit BulletList(std::vector<std::string> items)
        : items_(std::move(items)) {
        if (items_.empty()) {
            throw std::invalid_argument("BulletList cannot be empty");
        }
        for (const auto& entry : items_) {
            if (entry.empty()) {
                throw std::invalid_argument("BulletList item cannot be empty");
            }
        }
    }

    const std::vector<std::string>& items() const {
        return items_;
    }

    static std::string doc() {
        return "BulletList element containing list items.";
    }
};

class Renderer {
public:
    virtual ~Renderer() = default;

    virtual std::string render_heading(const Heading& h) const = 0;
    virtual std::string render_paragraph(const Paragraph& p) const = 0;
    virtual std::string render_list(const BulletList& list) const = 0;

    static std::string doc() {
        return "Abstract renderer strategy for document elements.";
    }
};

class PlainText : public Renderer {
public:
    std::string render_heading(const Heading& h) const override {
        return h.text();
    }

    std::string render_paragraph(const Paragraph& p) const override {
        return p.text();
    }

    std::string render_list(const BulletList& list) const override {
        std::string out;
        const auto& items = list.items();
        for (std::size_t i = 0; i < items.size(); ++i) {
            out += "* " + items[i];
            if (i + 1 < items.size()) {
                out += "\n";
            }
        }
        return out;
    }

    static std::string doc() {
        return "Renders document elements as plain text.";
    }
};

class Markdown : public Renderer {
public:
    std::string render_heading(const Heading& h) const override {
        return std::string(static_cast<std::size_t>(h.level()), '#') + " " + h.text();
    }

    std::string render_paragraph(const Paragraph& p) const override {
        return p.text();
    }

    std::string render_list(const BulletList& list) const override {
        std::string out;
        const auto& items = list.items();
        for (std::size_t i = 0; i < items.size(); ++i) {
            out += "- " + items[i];
            if (i + 1 < items.size()) {
                out += "\n";
            }
        }
        return out;
    }

    static std::string doc() {
        return "Renders document elements in Markdown syntax.";
    }
};

class Html : public Renderer {
public:
    std::string render_heading(const Heading& h) const override {
        const std::string tag = "h" + std::to_string(h.level());
        return "<" + tag + ">" + h.text() + "</" + tag + ">";
    }

    std::string render_paragraph(const Paragraph& p) const override {
        return "<p>" + p.text() + "</p>";
    }

    std::string render_list(const BulletList& list) const override {
        std::string out = "<ul>\n";
        for (const auto& item : list.items()) {
            out += "  <li>" + item + "</li>\n";
        }
        out += "</ul>";
        return out;
    }

    static std::string doc() {
        return "Renders document elements as HTML markup.";
    }
};

class Document {
private:
    std::vector<const DocElement*> elements_;

public:
    Document() = default;

    explicit Document(std::vector<const DocElement*> elements)
        : elements_(std::move(elements)) {}

    void add(const DocElement* elem) {
        if (elem == nullptr) {
            throw std::invalid_argument("Cannot add null DocElement");
        }
        elements_.push_back(elem);
    }

    std::string render(const Renderer& renderer) const {
        std::string output;
        for (std::size_t i = 0; i < elements_.size(); ++i) {
            const DocElement* elem = elements_[i];
            if (const auto* h = dynamic_cast<const Heading*>(elem)) {
                output += renderer.render_heading(*h);
            } else if (const auto* p = dynamic_cast<const Paragraph*>(elem)) {
                output += renderer.render_paragraph(*p);
            } else if (const auto* l = dynamic_cast<const BulletList*>(elem)) {
                output += renderer.render_list(*l);
            }
            if (i + 1 < elements_.size()) {
                output += "\n\n";
            }
        }
        return output;
    }

    static std::string doc() {
        return "Document container rendering mixed elements via a chosen Renderer.";
    }
};

static void test_plain_markdown_and_html() {
    const Heading h("Overview", 2);
    const Paragraph p("First paragraph.");
    const BulletList list({"Alpha", "Beta"});

    Document doc;
    doc.add(&h);
    doc.add(&p);
    doc.add(&list);

    const PlainText plain;
    const Markdown md;
    const Html html;

    assert(doc.render(plain) == "Overview\n\nFirst paragraph.\n\n* Alpha\n* Beta");
    assert(doc.render(md) == "## Overview\n\nFirst paragraph.\n\n- Alpha\n- Beta");
    assert(doc.render(html) ==
           "<h2>Overview</h2>\n\n<p>First paragraph.</p>\n\n<ul>\n  <li>Alpha</li>\n  <li>Beta</li>\n</ul>");
}

static void test_owned_polymorphic_elements() {
    std::vector<std::unique_ptr<DocElement>> owned;
    owned.push_back(std::make_unique<Heading>("Title", 1));
    owned.push_back(std::make_unique<Paragraph>("Body text."));
    owned.push_back(std::make_unique<BulletList>(std::vector<std::string>{"One", "Two"}));

    Document doc;
    for (const auto& item : owned) {
        doc.add(item.get());
    }

    const Markdown md;
    assert(doc.render(md) == "# Title\n\nBody text.\n\n- One\n- Two");
}

static void test_validation_and_docstrings() {
    bool bad_level_threw = false;
    try {
        Heading bad("Bad", 7);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_level_threw = true;
    }
    assert(bad_level_threw);

    bool empty_list_threw = false;
    try {
        BulletList bad({});
        (void)bad;
    } catch (const std::invalid_argument&) {
        empty_list_threw = true;
    }
    assert(empty_list_threw);

    assert(!DocElement::doc().empty());
    assert(!Heading::doc().empty());
    assert(!Paragraph::doc().empty());
    assert(!BulletList::doc().empty());
    assert(!Renderer::doc().empty());
    assert(!PlainText::doc().empty());
    assert(!Markdown::doc().empty());
    assert(!Html::doc().empty());
    assert(!Document::doc().empty());
}

int main() {
    test_plain_markdown_and_html();
    test_owned_polymorphic_elements();
    test_validation_and_docstrings();

    const Heading title("Architecture Notes", 1);
    const Paragraph intro("Polymorphic document rendering demo.");
    const BulletList points({"Decoupled formatters", "Single element tree", "Extensible output"});

    const Document report({&title, &intro, &points});

    const PlainText plain;
    const Markdown md;
    const Html html;

    std::cout << report.render(plain) << "\n---\n";
    std::cout << report.render(md) << "\n---\n";
    std::cout << report.render(html) << "\n";

    return 0;
}