#ifndef RULESET_HPP
#define RULESET_HPP

#include <string>

// CONCEPT: abstract class + static data member + static function
class RuleSet {
private:
    static const RuleSet* activeRules;   // defined in ruleset.cpp
public:
    virtual ~RuleSet() {}
    virtual bool canLeaveHome(int dice) const = 0;
    virtual bool grantsExtraTurn(int dice) const = 0;
    virtual std::string getName() const = 0;

    static void setActive(const RuleSet* rules);   // nullptr = back to ClassicRules
    static const RuleSet& active();                // never null
};

class ClassicRules : public RuleSet {      // only a 6 leaves home
public:
    bool canLeaveHome(int dice) const override;
    bool grantsExtraTurn(int dice) const override;
    std::string getName() const override;          // "Classic"
};

class QuickRules : public RuleSet {        // a 1 or a 6 leaves home
public:
    bool canLeaveHome(int dice) const override;
    bool grantsExtraTurn(int dice) const override;
    std::string getName() const override;          // "Quick"
};

#endif