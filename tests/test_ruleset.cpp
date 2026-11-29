#include <iostream>
#include "ruleset.hpp"
#include "rules.hpp"
using namespace std;

static void check(bool ok, const char* msg) {
    cout << (ok ? "PASS: " : "FAIL: ") << msg << "\n";
}

int main() {
    ClassicRules classic;
    QuickRules quick;

    // classic: only a 6 leaves home
    check(classic.canLeaveHome(6) && !classic.canLeaveHome(1) && !classic.canLeaveHome(3),
          "classic: only a 6 leaves home");
    check(classic.grantsExtraTurn(6) && !classic.grantsExtraTurn(1), "classic: extra turn only on 6");
    check(classic.getName() == "Classic", "classic name");

    // quick: 1 or 6 leaves home
    check(quick.canLeaveHome(1) && quick.canLeaveHome(6) && !quick.canLeaveHome(4),
          "quick: 1 and 6 leave home");
    check(quick.grantsExtraTurn(6) && !quick.grantsExtraTurn(1), "quick: extra turn only on 6");
    check(quick.getName() == "Quick", "quick name");

    // polymorphism through a base reference
    const RuleSet& r = quick;
    check(r.canLeaveHome(1), "base reference calls QuickRules");

    // default is classic
    check(RuleSet::active().getName() == "Classic", "default active rules are Classic");
    check(!canLeaveHome(1) && canLeaveHome(6), "free function canLeaveHome follows Classic");

    // switching the active rule set changes the free functions
    RuleSet::setActive(&quick);
    check(RuleSet::active().getName() == "Quick", "setActive(&quick) switches to Quick");
    check(canLeaveHome(1) && canLeaveHome(6), "free function canLeaveHome now accepts 1 and 6");
    check(grantsExtraTurn(6), "free function grantsExtraTurn still works");

    RuleSet::setActive(&classic);
    check(!canLeaveHome(1), "switching back to classic");

    // nullptr goes back to classic
    RuleSet::setActive(&quick);
    RuleSet::setActive(nullptr);
    check(RuleSet::active().getName() == "Classic" && !canLeaveHome(1),
          "setActive(nullptr) goes back to Classic");
    return 0;
}