#include "game.hpp"
#include "scoreboard.hpp"
#include "human_player.hpp"
#include "bot_player.hpp"
#include "assisted_player.hpp"
#include "types.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

static const char* SAVE_FILE = "ludo_save.txt";
static const char* SCORE_FILE = "scores.txt";

static bool inYard(const Token& t) { return t.getState() == TokenState::HOME; }
static bool isDone(const Token& t) { return t.getState() == TokenState::FINISHED; }
static bool onTrack(const Token& t) {
    return t.getState() == TokenState::ACTIVE && !t.isInHomeColumn();
}

static std::vector<Player*> rawList(const std::vector<std::unique_ptr<Player>>& v) {
    std::vector<Player*> r;
    for (const auto& p : v) r.push_back(p.get());
    return r;
}

static std::string ask(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

static std::unique_ptr<Player> makePlayer(PlayerType t, const std::string& name, int colour) {
    switch (t) {
        case PlayerType::HUMAN:          return std::make_unique<HumanPlayer>(name, colour);
        case PlayerType::BOT_AGGRESSIVE: return std::make_unique<AggressiveBot>(name, colour);
        case PlayerType::BOT_BALANCED:   return std::make_unique<BalancedBot>(name, colour);
        case PlayerType::ASSISTED:       return std::make_unique<AssistedPlayer>(name, colour);
    }
    throw InvalidInputException("unknown player type");
}

static bool typeFromName(const std::string& s, PlayerType& t) {
    if (s == "Human")          t = PlayerType::HUMAN;
    else if (s == "Aggressive bot") t = PlayerType::BOT_AGGRESSIVE;
    else if (s == "Balanced bot")   t = PlayerType::BOT_BALANCED;
    else if (s == "Assisted")  t = PlayerType::ASSISTED;
    else return false;
    return true;
}

Game::Game(int n)
    : numPlayers(n), turn(0), lastRoll(0), phase(TurnPhase::WAIT_ROLL),
      diceType(DiceType::FAIR), ruleType(RuleType::CLASSIC), winner(-1) {
    if (n != 2 && n != 4) throw InvalidInputException("players must be 2 or 4");
    setDice(DiceType::FAIR);
    setRules(RuleType::CLASSIC);
}

Game::~Game() {
    RuleSet::setActive(nullptr);
}

void Game::say(const std::string& line) { log.push(line); }

void Game::advanceTurn() { turn = (turn + 1) % numPlayers; }

// ---- setup ----

void Game::addPlayer(const std::string& name, PlayerType type) {
    if ((int)players.size() >= numPlayers) throw InvalidInputException("game is full");
    static const int four[4] = {RED, GREEN, YELLOW, BLUE};
    static const int two[2] = {RED, YELLOW};
    int colour = (numPlayers == 2) ? two[players.size()] : four[players.size()];
    players.push_back(makePlayer(type, name, colour));
}

void Game::setDice(DiceType type) {
    if (type == DiceType::FAIR) dice = std::make_unique<FairDice>();
    else dice = std::make_unique<LoadedDice>();
    diceType = type;
}

void Game::setRules(RuleType type) {
    if (type == RuleType::CLASSIC) rules = std::make_unique<ClassicRules>();
    else rules = std::make_unique<QuickRules>();
    RuleSet::setActive(rules.get());
    ruleType = type;
}

// ---- turn API ----

int Game::rollDice() {
    if (phase != TurnPhase::WAIT_ROLL) throw InvalidMoveException("not waiting for a roll");
    Player& p = *players[turn];
    lastRoll = dice->roll();
    say(p.getName() + " rolled " + std::to_string(lastRoll));
    if (!p.canMoveAny(lastRoll)) {
        say(p.getName() + " has no move, turn passes");
        advanceTurn();
        phase = TurnPhase::WAIT_ROLL;
    } else {
        phase = TurnPhase::WAIT_MOVE;
    }
    return lastRoll;
}

std::vector<int> Game::getMovableTokens() const {
    std::vector<int> v;
    if (phase != TurnPhase::WAIT_MOVE) return v;
    for (int i = 0; i < TOKENS_PER_PLAYER; i++)
        if (players[turn]->canMove(i, lastRoll)) v.push_back(i);
    return v;
}

int Game::resolveCaptures(int tokenIndex) {
    Token& t = (*players[turn])[tokenIndex];
    if (!onTrack(t)) return 0;
    std::vector<Player*> all = rawList(players);
    return board.checkCapture(t, all.data(), numPlayers);
}

MoveResult Game::applyMove(int i) {
    if (phase != TurnPhase::WAIT_MOVE) throw InvalidMoveException("not waiting for a move");
    if (i < 0 || i >= TOKENS_PER_PLAYER || !players[turn]->canMove(i, lastRoll))
        throw InvalidMoveException("token " + std::to_string(i + 1) + " cannot move");

    Player& p = *players[turn];
    MoveResult r;
    std::string who = p.getName() + " token " + std::to_string(i + 1);

    if (inYard(p[i])) {
        p[i].leaveHome();
        say(who + " left home");
    } else {
        p[i].move(lastRoll);
        say(who + " moved " + std::to_string(lastRoll));
    }

    r.captured = resolveCaptures(i);
    if (r.captured > 0) say(who + " captured " + std::to_string(r.captured) + " token(s)");

    if (isDone(p[i])) {
        p.tokenFinished();
        r.tokenFinished = true;
        say(who + " reached home");
    }

    if (p.hasWon()) {
        phase = TurnPhase::GAME_OVER;
        winner = turn;
        r.gameOver = true;
        say(p.getName() + " wins!");
        return r;
    }

    r.extraTurn = rules->grantsExtraTurn(lastRoll);
    if (r.extraTurn) say(p.getName() + " gets an extra turn");
    else advanceTurn();
    phase = TurnPhase::WAIT_ROLL;
    return r;
}

MoveResult Game::autoMove() {
    if (phase != TurnPhase::WAIT_MOVE) throw InvalidMoveException("not waiting for a move");
    int idx = players[turn]->chooseToken(lastRoll);
    if (idx < 0) throw InvalidMoveException("no token chosen");
    return applyMove(idx);
}

// ---- read-only state ----

int Game::getNumPlayers() const { return numPlayers; }
int Game::getCurrentPlayerIndex() const { return turn; }
int Game::getLastRoll() const { return lastRoll; }
TurnPhase Game::getPhase() const { return phase; }
int Game::getWinnerIndex() const { return winner; }
const Board& Game::getBoard() const { return board; }
const History<std::string>& Game::getLog() const { return log; }

const Player& Game::getPlayer(int i) const {
    if (i < 0 || i >= (int)players.size()) throw InvalidInputException("no such player");
    return *players[i];
}

// ---- files ----

void Game::save(const std::string& filename) const {
    if ((int)players.size() != numPlayers) throw FileException("game is not fully set up");
    std::ofstream out(filename);
    if (!out) throw FileException("cannot write " + filename);
    out << "LUDO_SAVE 1\n"
        << numPlayers << ' ' << turn << ' ' << static_cast<int>(phase) << ' ' << lastRoll << ' '
        << static_cast<int>(diceType) << ' ' << static_cast<int>(ruleType) << '\n';
    for (const auto& p : players) {
        out << p->getTypeName() << '\n';
        p->save(out);
    }
    out.flush();
    if (!out) throw FileException("write failed for " + filename);
}

void Game::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw FileException("cannot open " + filename);

    std::string line;
    if (!std::getline(in, line) || line != "LUDO_SAVE 1") throw FileException("not a Ludo save file");
    if (!std::getline(in, line)) throw FileException("missing header data");

    int n, t, ph, lr, d, r;
    std::istringstream hs(line);
    if (!(hs >> n >> t >> ph >> lr >> d >> r)) throw FileException("bad header data");
    if ((n != 2 && n != 4) || t < 0 || t >= n || ph < 0 || ph > 2 ||
        lr < 0 || lr > 6 || d < 0 || d > 1 || r < 0 || r > 1)
        throw FileException("header values out of range");

    std::vector<std::unique_ptr<Player>> loaded;
    for (int i = 0; i < n; i++) {
        std::string typeName;
        PlayerType pt;
        in >> std::ws;
        if (!std::getline(in, typeName) || !typeFromName(typeName, pt))
            throw FileException("bad player type");
        auto p = makePlayer(pt, "?", RED);
        try {
            p->load(in);
        } catch (const LudoException& e) {
            throw FileException(e.what());
        }
        if (in.fail()) throw FileException("player data is incomplete");
        loaded.push_back(std::move(p));
    }

    numPlayers = n;
    turn = t;
    phase = static_cast<TurnPhase>(ph);
    lastRoll = lr;
    players = std::move(loaded);
    setDice(static_cast<DiceType>(d));
    setRules(static_cast<RuleType>(r));

    winner = -1;
    if (phase == TurnPhase::GAME_OVER)
        for (int i = 0; i < numPlayers; i++)
            if (players[i]->hasWon()) winner = i;

    log.clear();
    say("Game loaded");
}

// ---- console mode ----

void Game::setup() {
    while ((int)players.size() < numPlayers) {
        int k = (int)players.size() + 1;
        std::string name = ask("Player " + std::to_string(k) + " name: ");
        if (name.empty()) name = "Player" + std::to_string(k);
        std::string c = ask("Type (1 Human, 2 Aggressive bot, 3 Balanced bot, 4 Assisted): ");
        PlayerType type = PlayerType::HUMAN;
        if (c == "2") type = PlayerType::BOT_AGGRESSIVE;
        else if (c == "3") type = PlayerType::BOT_BALANCED;
        else if (c == "4") type = PlayerType::ASSISTED;
        addPlayer(name, type);
    }
}

void Game::run() {
    if ((int)players.size() != numPlayers) throw InvalidInputException("players not added");

    {
        std::vector<Player*> all = rawList(players);
        board.display(all.data(), numPlayers);
    }
    int shown = log.size();
    auto flush = [&]() {
        for (; shown < log.size(); ++shown) std::cout << "  " << log[shown] << "\n";
    };

    while (phase != TurnPhase::GAME_OVER) {
        try {
            if (phase == TurnPhase::WAIT_ROLL) {
                const Player& cur = *players[turn];
                std::cout << "\n" << cur.getName() << " (" << describePlayer(cur) << ")\n" << cur;
                if (!cur.isBot()) {
                    std::string s = ask("Enter to roll, 's' to save and quit: ");
                    if (s == "s") {
                        save(SAVE_FILE);
                        std::cout << "Saved to " << SAVE_FILE << "\n";
                        return;
                    }
                }
                rollDice();
            } else {
                autoMove();
                flush();
                std::vector<Player*> all = rawList(players);
                board.display(all.data(), numPlayers);
            }
        } catch (const LudoException& e) {
            std::cout << e.what() << "\n";
        }
        flush();
    }

    std::cout << "\nWinner: " << players[winner]->getName() << " ("
              << players[winner]->getColourName() << ")\n";
    std::cout << "Tokens home:";
    for (int i = 0; i < numPlayers; i++) std::cout << ' ' << players[i]->getFinishedCount();
    std::cout << "\n";
    try {
        ScoreBoard sb;
        sb.load(SCORE_FILE);
        sb.recordWin(players[winner]->getName());
        sb.save(SCORE_FILE);
    } catch (const LudoException& e) {
        std::cout << e.what() << "\n";
    }
}

std::string Game::describePlayer(const Player& p) const {
    if (dynamic_cast<const AssistedPlayer*>(&p)) return "Assisted (hints on)";
    if (dynamic_cast<const BotPlayer*>(&p)) return p.getTypeName() + " (computer)";
    return "Human";
}
