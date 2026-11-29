#include "position.hpp"

Position::Position() : cell(-1), homeColumn(false) {}

Position::Position(int cell, bool homeColumn) : cell(cell), homeColumn(homeColumn) {}

int Position::getCell() const {
    return cell;
}

void Position::setCell(int cell) {
    this->cell = cell;
}

bool Position::isInHomeColumn() const {
    return homeColumn;
}

void Position::setHomeColumn(bool value) {
    homeColumn = value;
}

Position Position::operator+(int steps) const {
    // Home-column movement is not circular.
    if (homeColumn) {
        return Position(cell + steps, true);
    }

    // Wrap around the 52-cell main track.
    int newCell = (cell + steps) % 52;

    // Handle negative steps safely too.
    if (newCell < 0) {
        newCell += 52;
    }

    return Position(newCell, false);
}

bool Position::operator==(const Position& other) const {
    return cell == other.cell && homeColumn == other.homeColumn;
}

void Position::print(std::ostream& out) const {
    if (homeColumn) {
        out << "Home column: " << cell;
    } else if (cell == -1) {
        out << "Position: HOME";
    } else {
        out << "Cell: " << cell;
    }
}

void Position::save(std::ostream& out) const {
    out << cell << ' ' << static_cast<int>(homeColumn);
}

void Position::load(std::istream& in) {
    int loadedCell;
    int loadedHomeColumn;
    if (!(in >> loadedCell >> loadedHomeColumn)) {
        return;
    }
    if (loadedHomeColumn != 0 && loadedHomeColumn != 1) {
        in.setstate(std::ios::failbit);
        return;
    }
    cell = loadedCell;
    homeColumn = loadedHomeColumn != 0;
}

std::ostream& operator<<(std::ostream& out, const Position& position) {
    position.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, Position& position) {
    position.load(in);
    return in;
}
