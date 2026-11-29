#ifndef POSITION_HPP
#define POSITION_HPP
#include <iostream>
#include "interfaces.hpp"

class Position : public Printable, public Serializable {
private:
    int cell;
    bool homeColumn;

public:
    Position();
    explicit Position(int cell, bool homeColumn = false);
    int getCell() const;
    void setCell(int cell);
    bool isInHomeColumn() const;
    void setHomeColumn(bool value);
    Position operator+(int steps) const;
    bool operator==(const Position& other) const;
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

    friend std::ostream& operator<<(std::ostream& out, const Position& position);
    friend std::istream& operator>>(std::istream& in, Position& position);
};

#endif
