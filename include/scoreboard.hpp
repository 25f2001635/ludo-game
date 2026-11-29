#ifndef SCOREBOARD_HPP
#define SCOREBOARD_HPP

#include <map>
#include <string>
#include <utility>
#include <vector>

// CONCEPT: file handling + STL (map, sort)
class ScoreBoard {
private:
    std::map<std::string, int> wins;

public:
    void load(const std::string& filename);
    void save(const std::string& filename) const;
    void recordWin(const std::string& name);
    std::vector<std::pair<std::string, int>> ranking() const;
};

#endif
