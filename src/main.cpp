#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "game.hpp"
#include "scoreboard.hpp"

static DiceType gDice = DiceType::FAIR;
static RuleType gRules = RuleType::CLASSIC;
static bool done = false;

static std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) done = true;
    return s;
}

static void newGame() {
    int n = std::stoi(ask("Number of players (2 or 4): "));
    Game g(n);
    g.setDice(gDice);
    g.setRules(gRules);
    g.setup();
    g.run();
}

static void loadGame() {
    std::string f = ask("Save file (Enter for ludo_save.txt): ");
    if (f.empty()) f = "ludo_save.txt";
    Game g(2);
    g.load(f);
    g.run();
}

static void showScores() {
    ScoreBoard sb;
    sb.load("scores.txt");
    auto r = sb.ranking();
    if (r.empty()) std::cout << "No scores yet.\n";
    int pos = 1;
    for (const auto& e : r) std::cout << pos++ << ". " << e.first << " - " << e.second << "\n";
}

static void chooseRules() {
    std::string c = ask("1 Classic, 2 Quick: ");
    gRules = (c == "2") ? RuleType::QUICK : RuleType::CLASSIC;
    std::cout << "Rules set.\n";
}

static void chooseDice() {
    std::string c = ask("1 Fair, 2 Loaded: ");
    gDice = (c == "2") ? DiceType::LOADED : DiceType::FAIR;
    std::cout << "Dice set.\n";
}

static void showRules() {
    std::cout << "\nRULES\n"
              << "- 4 tokens each, all start at home\n"
              << "- a 6 brings a token out, and gives another roll\n"
              << "- tokens go clockwise round 52 cells, then up their home column\n"
              << "- landing on an opponent sends it home, unless the cell is safe (*)\n"
              << "- you need the exact number to finish\n"
              << "- first player with all 4 tokens home wins\n";
}

static void quit() { done = true; }

struct MenuItem {
    const char* label;
    void (*action)();
};

int main() {
    srand(time(0));
    const MenuItem menu[] = {
        {"New game", newGame},
        {"Load game", loadGame},
        {"High scores", showScores},
        {"Rules", showRules},
        {"Choose rules", chooseRules},
        {"Choose dice", chooseDice},
        {"Quit", quit},
    };
    const int count = sizeof(menu) / sizeof(menu[0]);

    while (!done) {
        std::cout << "\n=== Ludo Arena ===\n";
        for (int i = 0; i < count; i++) std::cout << i + 1 << ". " << menu[i].label << "\n";
        std::string s = ask("Choice: ");
        if (done) break;
        try {
            int c = std::stoi(s);
            if (c < 1 || c > count) {
                std::cout << "Pick 1-" << count << "\n";
                continue;
            }
            menu[c - 1].action();
        } catch (const LudoException& e) {
            std::cout << e.what() << "\n";
        } catch (const std::exception&) {
            std::cout << "Invalid input\n";
        }
    }
    return 0;
}
