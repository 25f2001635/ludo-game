#ifndef TOKEN_HPP
#define TOKEN_HPP
#include <iostream>
#include "interfaces.hpp"
#include "position.hpp"

enum class TokenState {
    HOME,
    ACTIVE,
    FINISHED
};

class Token : public Printable, public Serializable {
private:
    int id;
    int colour;
    TokenState state;
    int stepsTaken;
    Position pos;
    static int totalMoves;

public:
    Token();
    Token(int id, int colour);
    void leaveHome();
    Token& move(int steps);
    Token& move(int steps, bool extraTurn);
    Token& operator++();
    void sendHome();
    void finish();
    TokenState getState() const;
    int getCell() const;
    int getSteps() const;
    int getId() const;
    int getColour() const;
    bool isInHomeColumn() const;
    static int getTotalMoves();
    static void resetTotalMoves();
    bool operator==(const Token& other) const;
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    friend std::ostream& operator<<(std::ostream& out, const Token& token);
    friend std::istream& operator>>(std::istream& in, Token& token);
};

#endif
