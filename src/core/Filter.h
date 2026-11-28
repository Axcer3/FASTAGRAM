#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Picture.h"

// An image filter is a functor: call it like a function on a Picture.
//     Blur blur(40);          // strength 40 %
//     blur(picture);          // applies it in place
// Every filter has an adjustable strength in percent. Grayscale and Blur use 0..100;
// Brightness and Contrast use -100..100 (negative = darker / flatter).
class Filter {
public:
    explicit Filter(int strength) : strength_(strength) {}
    virtual ~Filter() = default;

    virtual void operator()(Picture& pic) const = 0;
    virtual std::string name() const = 0;
    virtual char code() const = 0;                      // one letter used in saved specs
    virtual std::unique_ptr<Filter> clone() const = 0;  // deep copy
    virtual int minStrength() const { return 0; }
    virtual int maxStrength() const { return 100; }
    virtual int defaultStrength() const { return 100; }

    int strength() const { return strength_; }
    Filter& setStrength(int s);                         // clamped to the filter's own range

protected:
    float amount() const { return static_cast<float>(strength_) / 100.f; }
    int strength_;
};

class GrayscaleFilter : public Filter {
public:
    explicit GrayscaleFilter(int strength = 100) : Filter(strength) {}
    void operator()(Picture& pic) const override;
    std::string name() const override { return "Grayscale"; }
    char code() const override { return 'g'; }
    std::unique_ptr<Filter> clone() const override { return std::make_unique<GrayscaleFilter>(*this); }
};

class BrightnessFilter : public Filter {
public:
    explicit BrightnessFilter(int strength = 30) : Filter(strength) {}
    void operator()(Picture& pic) const override;
    std::string name() const override { return "Brightness"; }
    char code() const override { return 'b'; }
    std::unique_ptr<Filter> clone() const override { return std::make_unique<BrightnessFilter>(*this); }
    int minStrength() const override { return -100; }
    int defaultStrength() const override { return 30; }
};

class ContrastFilter : public Filter {
public:
    explicit ContrastFilter(int strength = 40) : Filter(strength) {}
    void operator()(Picture& pic) const override;
    std::string name() const override { return "Contrast"; }
    char code() const override { return 'c'; }
    std::unique_ptr<Filter> clone() const override { return std::make_unique<ContrastFilter>(*this); }
    int minStrength() const override { return -100; }
    int defaultStrength() const override { return 40; }
};

class BlurFilter : public Filter {
public:
    explicit BlurFilter(int strength = 40) : Filter(strength) {}
    void operator()(Picture& pic) const override;
    std::string name() const override { return "Blur"; }
    char code() const override { return 'u'; }
    std::unique_ptr<Filter> clone() const override { return std::make_unique<BlurFilter>(*this); }
    int defaultStrength() const override { return 40; }
};

// Warm / cool colour casts (kept from the old presets). Warm uses positive strength, cool negative.
class TintFilter : public Filter {
public:
    explicit TintFilter(int strength = 50) : Filter(strength) {}
    void operator()(Picture& pic) const override;
    std::string name() const override { return "Tint"; }
    char code() const override { return 't'; }
    std::unique_ptr<Filter> clone() const override { return std::make_unique<TintFilter>(*this); }
    int minStrength() const override { return -100; }
    int defaultStrength() const override { return 50; }
};

// An ordered stack of filters applied one after another. Copying a stack deep-copies its filters.
class FilterStack {
public:
    FilterStack() = default;
    FilterStack(const FilterStack& other);
    FilterStack& operator=(const FilterStack& other);
    FilterStack(FilterStack&&) noexcept = default;
    FilterStack& operator=(FilterStack&&) noexcept = default;

    // Kinds the UI can offer, in display order. makeFilter(code, strength) builds one (nullptr for unknown codes).
    static const std::vector<char>& availableCodes();
    static std::unique_ptr<Filter> makeFilter(char code, int strength);
    static std::unique_ptr<Filter> makeFilter(char code);   // with its default strength

    // Old "preset number" posts (0 Original, 1 Mono, 2 Warm, 3 Cool, 4 Vivid, 5 Fade) become a stack.
    static FilterStack fromPreset(int preset);
    // "g100,b30" <-> stack. Unknown or malformed pieces are skipped.
    static FilterStack fromSpec(const std::string& spec);
    std::string spec() const;

    FilterStack& add(std::unique_ptr<Filter> f);        // appended on top; replaces a filter of the same kind
    bool remove(char code);
    bool has(char code) const;
    Filter* find(char code) const;
    void clear() { filters_.clear(); }
    bool empty() const { return filters_.empty(); }
    std::size_t size() const { return filters_.size(); }
    const Filter& operator[](std::size_t i) const { return *filters_.at(i); }

    void operator()(Picture& pic) const;                // runs every filter in order

private:
    std::vector<std::unique_ptr<Filter>> filters_;
};
