#ifndef GAME_HPP
#define GAME_HPP

#include <memory>
#include <string>
#include <vector>
#include "board.hpp"
#include "dice.hpp"
#include "player.hpp"
#include "ruleset.hpp"
#include "history.hpp"
#include "exceptions.hpp"

enum class TurnPhase { WAIT_ROLL, WAIT_MOVE, GAME_OVER };
enum class PlayerType { HUMAN, BOT_AGGRESSIVE, BOT_BALANCED, ASSISTED };
enum class DiceType { FAIR, LOADED };
enum class RuleType { CLASSIC, QUICK };

struct MoveResult {
    int captured = 0;
    bool tokenFinished = false;
    bool extraTurn = false;
    bool gameOver = false;
};

class Game {
private:
    Board board;
    std::vector<std::unique_ptr<Player>> players;
    std::unique_ptr<Dice> dice;
    std::unique_ptr<RuleSet> rules;
    History<std::string> log;
    int numPlayers;
    int turn;
    int lastRoll;
    TurnPhase phase;
    DiceType diceType;
    RuleType ruleType;
    int winner;

    void say(const std::string& line);
    void advanceTurn();
    int resolveCaptures(int tokenIndex);

public:
    explicit Game(int numPlayers);
    ~Game();

    void addPlayer(const std::string& name, PlayerType type);
    void setDice(DiceType type);
    void setRules(RuleType type);

    int rollDice();
    std::vector<int> getMovableTokens() const;
    MoveResult applyMove(int tokenIndex);
    MoveResult autoMove();

    int getNumPlayers() const;
    const Player& getPlayer(int i) const;
    int getCurrentPlayerIndex() const;
    int getLastRoll() const;
    TurnPhase getPhase() const;
    int getWinnerIndex() const;
    const Board& getBoard() const;
    const History<std::string>& getLog() const;

    void save(const std::string& filename) const;
    void load(const std::string& filename);

    void setup();
    void run();
    std::string describePlayer(const Player& p) const;
};

#endif
