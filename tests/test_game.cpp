#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include "game.hpp"

static int fails = 0;

static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << "\n";
    if (!ok) ++fails;
}

static void step(Game& g) {
    g.rollDice();
    if (g.getPhase() == TurnPhase::WAIT_MOVE) g.autoMove();
}

static std::string dump(const Player& p) {
    std::ostringstream o;
    p.save(o);
    return o.str();
}

int main() {
    srand(42);

    {
        Game g(2);
        g.addPlayer("A", PlayerType::BOT_AGGRESSIVE);
        g.addPlayer("B", PlayerType::BOT_BALANCED);
        int steps = 0;
        while (g.getPhase() != TurnPhase::GAME_OVER && steps < 200000) {
            step(g);
            steps++;
        }
        check(g.getPhase() == TurnPhase::GAME_OVER, "bot vs bot game finishes");
        check(g.getWinnerIndex() >= 0, "winner index set");
        check(g.getLog().size() > 0, "log has entries");
        check(g.getPlayer(g.getWinnerIndex()).hasWon(), "winner has won");
    }

    {
        Game g(2);
        g.addPlayer("A", PlayerType::BOT_AGGRESSIVE);
        g.addPlayer("B", PlayerType::BOT_BALANCED);
        bool threw = false;
        try { g.applyMove(0); } catch (const InvalidMoveException&) { threw = true; }
        check(threw, "applyMove before roll throws");

        int tries = 0;
        while (g.getPhase() != TurnPhase::WAIT_MOVE && tries++ < 200) g.rollDice();
        check(g.getPhase() == TurnPhase::WAIT_MOVE, "reached WAIT_MOVE");

        threw = false;
        try { g.applyMove(9); } catch (const InvalidMoveException&) { threw = true; }
        check(threw, "applyMove on bad index throws");

        std::vector<int> mv = g.getMovableTokens();
        int bad = -1;
        for (int i = 0; i < 4; i++)
            if (std::find(mv.begin(), mv.end(), i) == mv.end()) { bad = i; break; }
        if (bad >= 0) {
            threw = false;
            try { g.applyMove(bad); } catch (const InvalidMoveException&) { threw = true; }
            check(threw, "applyMove on illegal token throws");
        }
    }

    {
        Game g(2);
        g.addPlayer("A", PlayerType::BOT_AGGRESSIVE);
        g.addPlayer("B", PlayerType::BOT_BALANCED);
        for (int i = 0; i < 40 && g.getPhase() != TurnPhase::GAME_OVER; i++) step(g);
        const char* file = "test_game_save.txt";
        g.save(file);

        Game h(2);
        h.load(file);
        bool same = h.getNumPlayers() == g.getNumPlayers() &&
                    h.getCurrentPlayerIndex() == g.getCurrentPlayerIndex() &&
                    h.getPhase() == g.getPhase() && h.getLastRoll() == g.getLastRoll();
        for (int i = 0; i < g.getNumPlayers(); i++)
            same = same && dump(g.getPlayer(i)) == dump(h.getPlayer(i));
        check(same, "save then load gives identical state");
        std::remove(file);
    }

    {
        Game g(2);
        bool threw = false;
        try { g.load("no_such_file.txt"); } catch (const FileException&) { threw = true; }
        check(threw, "load missing file throws FileException");

        const char* file = "test_game_bad.txt";
        std::ofstream(file) << "garbage\n";
        threw = false;
        try { g.load(file); } catch (const FileException&) { threw = true; }
        check(threw, "load corrupt file throws FileException");
        std::remove(file);
    }

    return fails ? 1 : 0;
}
