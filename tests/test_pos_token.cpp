#include <iostream>
#include <sstream>
#include <string>
#include "exceptions.hpp"
#include "position.hpp"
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
    Position trackPosition(50);
    check(trackPosition + 5 == Position(3), "Position wraps around the track");
    check(Position(2, true) + 2 == Position(4, true),
          "home-column positions do not wrap");

    std::stringstream positionData;
    Position savedPosition(12, true);
    savedPosition.save(positionData);
    Position loadedPosition;
    positionData >> loadedPosition;
    check(positionData && loadedPosition == savedPosition,
          "Position save/load round trip");

    Token::resetTotalMoves();
    Token token(1, 0);
    check(throws<InvalidMoveException>([&token]() { token.move(1); }),
          "moving a HOME token throws InvalidMoveException");
    token.leaveHome();
    check(token.getState() == TokenState::ACTIVE && token.getCell() == 0,
          "leaveHome activates token on its colour start cell");
    token.move(51);
    token.move(1);
    std::ostringstream printedToken;
    printedToken << token;
    check(printedToken.str().find("Home column: 0") != std::string::npos,
          "token enters the home column after the main track");
    check(Token::getTotalMoves() == 2, "static move counter counts successful moves");
    check(throws<InvalidMoveException>([&token]() { token.leaveHome(); }),
          "leaving home twice throws InvalidMoveException");

    std::stringstream tokenData;
    token.save(tokenData);
    Token loadedToken;
    tokenData >> loadedToken;
    check(tokenData && loadedToken == token, "Token save/load and equality");

    Token finishingToken(2, 1);
    finishingToken.leaveHome();
    finishingToken.move(56);
    check(finishingToken.isInHomeColumn() && finishingToken.getCell() == 4,
          "home column slot 4 after 56 steps");
    check(throws<InvalidMoveException>([&finishingToken]() {
              finishingToken.move(2);
          }),
          "moves beyond the finish throw InvalidMoveException");
    check(finishingToken.getSteps() == 56
              && finishingToken.getState() == TokenState::ACTIVE,
          "a rejected move leaves token state unchanged");
    finishingToken.move(1);
    check(finishingToken.getState() == TokenState::FINISHED,
          "a token finishes at the exact final step");
    check(finishingToken.isInHomeColumn() && finishingToken.getCell() == 5,
          "finished token sits in the final home slot 5");

    return failures == 0 ? 0 : 1;
}