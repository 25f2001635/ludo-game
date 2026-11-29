#include <cstdio>
#include <iostream>
#include "scoreboard.hpp"
#include "exceptions.hpp"

static int fails = 0;

static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << "\n";
    if (!ok) ++fails;
}

int main() {
    ScoreBoard sb;
    sb.recordWin("Abhay");
    sb.recordWin("Dakshin");
    sb.recordWin("Dakshin");
    sb.recordWin("Khaliq");
    sb.recordWin("Dakshin");
    sb.recordWin("Khaliq");

    auto r = sb.ranking();
    check(r.size() == 3, "three players ranked");
    check(r[0].first == "Dakshin" && r[0].second == 3, "most wins first");
    check(r[1].first == "Khaliq" && r[1].second == 2, "second place correct");
    check(r[2].first == "Abhay" && r[2].second == 1, "last place correct");

    const char* file = "test_scores_tmp.txt";
    sb.save(file);
    ScoreBoard other;
    other.load(file);
    auto r2 = other.ranking();
    check(r2 == r, "save then load keeps ranking");
    std::remove(file);

    ScoreBoard sp;
    sp.recordWin("Mary Jane");
    sp.save(file);
    ScoreBoard sp2;
    sp2.load(file);
    check(sp2.ranking().size() == 1 && sp2.ranking()[0].first == "Mary Jane", "names with spaces survive");
    std::remove(file);

    ScoreBoard empty;
    empty.load("no_such_scores_file.txt");
    check(empty.ranking().empty(), "missing file gives empty board");

    bool threw = false;
    try { sb.save("no_such_dir/scores.txt"); } catch (const FileException&) { threw = true; }
    check(threw, "save to bad path throws FileException");

    return fails ? 1 : 0;
}
