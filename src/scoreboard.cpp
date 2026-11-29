#include "scoreboard.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <fstream>

void ScoreBoard::load(const std::string& filename) {
    wins.clear();
    std::ifstream in(filename);
    if (!in) return;
    std::string line;
    while (std::getline(in, line)) {
        size_t sp = line.rfind(' ');
        if (sp == std::string::npos || sp == 0) continue;
        try {
            wins[line.substr(0, sp)] = std::stoi(line.substr(sp + 1));
        } catch (const std::exception&) {
            continue;
        }
    }
}

void ScoreBoard::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw FileException("cannot write " + filename);
    for (const auto& kv : wins) out << kv.first << ' ' << kv.second << '\n';
    out.flush();
    if (!out) throw FileException("write failed for " + filename);
}

void ScoreBoard::recordWin(const std::string& name) { wins[name]++; }

std::vector<std::pair<std::string, int>> ScoreBoard::ranking() const {
    std::vector<std::pair<std::string, int>> v(wins.begin(), wins.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    return v;
}
