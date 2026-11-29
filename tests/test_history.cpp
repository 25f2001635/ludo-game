#include <iostream>
#include <sstream>
#include <string>
#include "exceptions.hpp"
#include "history.hpp"
#include "token.hpp"

namespace {

int failures = 0;

void check(bool condition, const char* name) {
    std::cout << (condition ? "PASS: " : "FAIL: ") << name << '\n';
    if (!condition) {
        ++failures;
    }
}

template <typename Exception, typename Function>
bool throws(Function function) {
    try {
        function();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

}

int main() {
    History<std::string> strings(2);
    strings.push("first");
    strings.push("second");
    strings.push("third");
    check(strings.size() == 3 && strings.last() == "third",
          "History grows and exposes the last item");
    check(strings.pop() == "third" && strings.size() == 2,
          "History pop returns and removes the last item");

    History<std::string> copied(strings);
    copied[0] = "copy";
    check(strings[0] == "first" && copied[0] == "copy",
          "History copy is independent");

    History<std::string> assigned;
    assigned = strings;
    assigned = assigned;
    check(assigned.size() == 2 && assigned[1] == "second",
          "History assignment and self-assignment");

    strings.clear();
    check(strings.empty(), "History clear empties the collection");
    check(throws<LudoException>([&strings]() { strings.pop(); }),
          "pop on an empty History throws LudoException");
    check(throws<LudoException>([&strings]() { strings.last(); }),
          "last on an empty History throws LudoException");
    check(throws<LudoException>([&copied]() { (void)copied[2]; }),
          "out-of-range History access throws LudoException");
    check(throws<InvalidInputException>([]() { History<int> invalid(0); }),
          "non-positive History capacity throws InvalidInputException");

    Token::resetTotalMoves();
    Token token(7, 2);
    token.leaveHome();
    token.move(2);
    History<Token> tokens(1);
    tokens.push(token);
    tokens.push(Token(8, 3));
    History<Token> copiedTokens(tokens);
    copiedTokens[0].move(1);
    check(tokens[0].getSteps() == 2 && copiedTokens[0].getSteps() == 3,
          "History<Token> stores independent copies");

    std::stringstream tokenData;
    tokens[0].save(tokenData);
    Token loadedToken;
    tokenData >> loadedToken;
    check(tokenData && loadedToken == tokens[0],
          "Token stream round trip preserves equality");
    check(Token::getTotalMoves() == 2,
          "Token static counter includes successful moves");

    return failures == 0 ? 0 : 1;
}
