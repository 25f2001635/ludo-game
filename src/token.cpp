#include "token.hpp"
#include "exceptions.hpp"
int Token::totalMoves = 0;

Token::Token()
    : id(0), colour(0), state(TokenState::HOME), stepsTaken(0), pos() {}

Token::Token(int id, int colour)
    : id(id), colour(colour), state(TokenState::HOME), stepsTaken(0), pos() {}

void Token::leaveHome() {
    if (state != TokenState::HOME) {
        throw InvalidMoveException("only a token at HOME can leave home");
    }

    const int normalizedColour = ((colour % 4) + 4) % 4;
    const int startCell = normalizedColour * 13;
    pos = Position(startCell);
    stepsTaken = 0;
    state = TokenState::ACTIVE;
}

Token& Token::move(int steps) {
    return move(steps, false);
}

Token& Token::move(int steps, bool extraTurn) {
    (void)extraTurn;

    if (state != TokenState::ACTIVE) {
        throw InvalidMoveException("token is not ACTIVE");
    }
    if (steps < 0) {
        throw InvalidMoveException("step count cannot be negative");
    }

    if (steps > 57 - stepsTaken) {
        throw InvalidMoveException("move exceeds the finish");
    }
    const int newStepsTaken = stepsTaken + steps;

    if (newStepsTaken <= 51) {
        pos = pos + steps;
    } else {
        pos = Position(newStepsTaken - 51, true);
    }

    stepsTaken = newStepsTaken;
    ++totalMoves;
    if (stepsTaken == 57) {
        state = TokenState::FINISHED;
    }

    return *this;
}

Token& Token::operator++() { return move(1); }

void Token::sendHome() {
    state = TokenState::HOME;
    stepsTaken = 0;
    pos = Position();
}

void Token::finish() {
    if (state == TokenState::ACTIVE) state = TokenState::FINISHED;
}

TokenState Token::getState() const { return state; }
int Token::getCell() const { return pos.getCell(); }
int Token::getSteps() const { return stepsTaken; }
int Token::getId() const { return id; }
int Token::getColour() const { return colour; }
bool Token::isInHomeColumn() const { return pos.isInHomeColumn(); }  

int Token::getTotalMoves() {
    return totalMoves;
}

void Token::resetTotalMoves() {
    totalMoves = 0;
}

bool Token::operator==(const Token& other) const {
    return id == other.id
        && colour == other.colour
        && state == other.state
        && stepsTaken == other.stepsTaken
        && pos == other.pos;
}

void Token::print(std::ostream& out) const {
    out << "T" << id << ": ";
    if (state == TokenState::HOME) {
        out << "HOME";
    } else if (state == TokenState::FINISHED) {
        out << "FINISHED";
    } else {
        out << pos << " (steps " << stepsTaken << ")";
    }
}

void Token::save(std::ostream& out) const {
    out << id << ' ' << colour << ' ' << static_cast<int>(state) << ' '
        << stepsTaken << ' ';
    pos.save(out);
    out << '\n';
}

void Token::load(std::istream& in) {
    int loadedId;
    int loadedColour;
    int loadedState;
    int loadedSteps;
    if (!(in >> loadedId >> loadedColour >> loadedState >> loadedSteps)) {
        return;
    }
    if (loadedState < static_cast<int>(TokenState::HOME)
        || loadedState > static_cast<int>(TokenState::FINISHED)
        || loadedSteps < 0 || loadedSteps > 57) {
        in.setstate(std::ios::failbit);
        return;
    }

    Position loadedPosition;
    loadedPosition.load(in);
    if (!in) {
        return;
    }

    id = loadedId;
    colour = loadedColour;
    state = static_cast<TokenState>(loadedState);
    stepsTaken = loadedSteps;
    pos = loadedPosition;
}

std::ostream& operator<<(std::ostream& out, const Token& token) {
    token.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Token& token) {
    token.load(in);
    return in;
}
