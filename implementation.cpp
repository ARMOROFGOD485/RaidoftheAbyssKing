#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <sstream>
#include <stdexcept>

// =====================================================
// Character
// =====================================================

Character::Character(const std::string& n, int hp, int atk, int en)
    : name(n), health(hp), maxHealth(hp), energy(en), attackPower(atk), defending(false) {
    if (hp <= 0 || atk <= 0 || en < 0) {
        throw std::invalid_argument("Invalid character stats.");
    }
}

void Character::takeDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Damage cannot be negative.");
    }

    if (defending) {
        amount /= 2;
        if (amount < 0) amount = 0;
        defending = false;
    }

    health -= amount;
    if (health < 0) {
        health = 0;
    }
}

void Character::heal(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Heal amount cannot be negative.");
    }

    health += amount;
    if (health > maxHealth) {
        health = maxHealth;
    }
}

bool Character::isAlive() const { return health > 0; }
void Character::setDefending(bool value) { defending = value; }
bool Character::isDefending() const { return defending; }
const std::string& Character::getName() const { return name; }
int Character::getHealth() const { return health; }
int Character::getMaxHealth() const { return maxHealth; }
int Character::getEnergy() const { return energy; }
int Character::getAttackPower() const { return attackPower; }

void Character::addEnergy(int amount) {
    energy += amount;
    if (energy > 100) energy = 100;
    if (energy < 0) energy = 0;
}

void Character::consumeEnergy(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Energy cost cannot be negative.");
    }
    if (energy < amount) {
        throw std::runtime_error("Not enough energy.");
    }
    energy -= amount;
}

// =====================================================
// Player
// =====================================================

Player::Player(const std::string& n, int hp, int atk, int en, int pots)
    : Character(n, hp, atk, en), potions(pots) {}

int Player::usePotion() {
    if (potions <= 0) {
        throw std::runtime_error("No potions left.");
    }
    int before = health;
    heal(40);
    potions--;
    return health - before;
}

int Player::getPotions() const { return potions; }
void Player::addPotion(int amount) { potions += amount; }

Player& Player::operator+=(int amount) {
    heal(amount);
    return *this;
}

bool Player::operator==(const Player& other) const {
    return name == other.name && getClassName() == other.getClassName();
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
    os << p.getClassName() << "(" << p.getName() << ") HP: " << p.getHealth();
    return os;
}

// =====================================================
// Warrior
// =====================================================

Warrior::Warrior(const std::string& n) : Player(n, 160, 24, 100, 2) {}

int Warrior::basicAttack(Character& target) {
    int bonus = std::rand() % 6 + 5; // 5–10
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addEnergy(10);
    return dmg;
}

int Warrior::specialMove(Character& target) {
    consumeEnergy(30);
    int bonus = std::rand() % 11 + 20; // 20–30
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addEnergy(5);
    return dmg;
}

std::string Warrior::getClassName() const { return "Warrior"; }

// =====================================================
// Mage
// =====================================================

Mage::Mage(const std::string& n) : Player(n, 110, 20, 100, 3) {}

int Mage::basicAttack(Character& target) {
    int bonus = std::rand() % 8 + 8; // 8–15
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addEnergy(12);
    return dmg;
}

int Mage::specialMove(Character& target) {
    consumeEnergy(35);
    int bonus = std::rand() % 16 + 30; // 30–45
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addEnergy(5);
    return dmg;
}

std::string Mage::getClassName() const { return "Mage"; }

// =====================================================
// Healer
// =====================================================

Healer::Healer(const std::string& n) : Player(n, 125, 16, 100, 4) {}

int Healer::basicAttack(Character& target) {
    int bonus = std::rand() % 5 + 4; // 4–8
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addEnergy(10);
    return dmg;
}

int Healer::specialMove(Character& target) {
    (void)target;
    consumeEnergy(25);
    int healAmount = 45;
    heal(healAmount);
    return -healAmount; // negative = healing
}

std::string Healer::getClassName() const { return "Healer"; }

// =====================================================
// Boss
// =====================================================

Boss::Boss(const std::string& n) : Character(n, 420, 28, 100), rage(0) {}

int Boss::basicAttack(Character& target) {
    int bonus = std::rand() % 11; // 0–10
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addRage(10);
    return dmg;
}

int Boss::specialMove(Character& target) {
    if (rage < 30) {
        return basicAttack(target);
    }
    int bonus = 40 + rage / 2;
    int dmg = attackPower + bonus;
    target.takeDamage(dmg);
    addRage(-30);
    return dmg;
}

std::string Boss::getClassName() const { return "Boss"; }
int Boss::getRage() const { return rage; }

void Boss::addRage(int amount) {
    rage += amount;
    if (rage < 0) rage = 0;
    if (rage > 100) rage = 100;
}

std::string Boss::chooseAttackName() const {
    if (rage >= 70) return "Abyssal Cataclysm";
    if (rage >= 40) return "Shadow Nova";
    if (rage >= 20) return "Dark Cleave";
    return "Heavy Strike";
}

// =====================================================
// Button
// =====================================================

Button::Button(const sf::Font& font, const std::string& text, const std::string& actionName,
               sf::Vector2f position, sf::Vector2f size)
    : shape(size), label(font), action(actionName) {
    shape.setPosition(position);
    shape.setFillColor(sf::Color(55, 70, 110));
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color::White);

    label.setString(text);
    label.setCharacterSize(20);
    label.setFillColor(sf::Color::White);

    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin(bounds.left + bounds.width / 2.f,
                    bounds.top + bounds.height / 2.f);
    label.setPosition(
        shape.getPosition().x + shape.getSize().x / 2.f,
        shape.getPosition().y + shape.getSize().y / 2.f
    );
}

// =====================================================
// Game
// =====================================================

Game::Game()
    : window(sf::VideoMode({1200u, 760u}), "Raid of the Abyss King"),
      fontLoaded(false),
      boss("Abyss King"),
      currentPlayerIndex(0),
      selectedPlayerIndex(0),
      gameOver(false),
      playerWon(false) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    window.setFramerateLimit(60);

    players.emplace_back(std::make_unique<Warrior>("Brakus"));
    players.emplace_back(std::make_unique<Mage>("Lyra"));
    players.emplace_back(std::make_unique<Healer>("Seren"));

    loadResources();
    buildButtons();
    addLog("Raid begins. Select a hero and choose an action.");
}

void Game::loadResources() {
    const std::vector<std::string> candidates = {
        "/System/Library/Fonts/Supplemental/Arial Unicode.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Supplemental/Helvetica.ttc",
        "/Library/Fonts/Arial.ttf"
    };

    for (const auto& path : candidates) {
        if (font.openFromFile(path)) {
            fontLoaded = true;
            return;
        }
    }

    throw std::runtime_error("Could not load a font. Update loadResources() with a valid font path on your machine.");
}

void Game::buildButtons() {
    actionButtons.clear();
    actionButtons.emplace_back(font, "Attack", "attack", sf::Vector2f{40.f, 620.f}, sf::Vector2f{140.f, 46.f});
    actionButtons.emplace_back(font, "Special", "special", sf::Vector2f{195.f, 620.f}, sf::Vector2f{140.f, 46.f});
    actionButtons.emplace_back(font, "Defend", "defend", sf::Vector2f{350.f, 620.f}, sf::Vector2f{140.f, 46.f});
    actionButtons.emplace_back(font, "Use Item", "item", sf::Vector2f{505.f, 620.f}, sf::Vector2f{140.f, 46.f});
    actionButtons.emplace_back(font, "Restart", "restart", sf::Vector2f{660.f, 620.f}, sf::Vector2f{140.f, 46.f});
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        draw();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                window.close();
            }
        } else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePressed->button == sf::Mouse::Button::Left) {
                handleLeftClick(mousePressed->position);
            }
        }
    }
}


void Game::handleLeftClick(sf::Vector2i mousePos) {
    const sf::Vector2f point{static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)};

    // Hero selection
    for (std::size_t i = 0; i < players.size(); ++i) {
        float x = 30.f + static_cast<float>(i) * 180.f;
        float y = 120.f;
        sf::FloatRect cardRect(x, y, 160.f, 220.f);
        if (cardRect.contains(point) && players[i]->isAlive()) {
            selectedPlayerIndex = static_cast<int>(i);
            addLog("Selected " + players[i]->getName() + ".");
            return;
        }
    }

    for (const auto& button : actionButtons) {
        if (pointInRect(point, button.shape.getGlobalBounds())) {
            performAction(button.action);
            return;
        }
    }
}

void Game::performAction(const std::string& action) {
    if (action == "restart") {
        resetGame();
        return;
    }

    if (gameOver) {
        addLog("Game is over. Press Restart to play again.");
        return;
    }

    if (selectedPlayerIndex != currentPlayerIndex) {
        addLog("It is not that hero's turn.");
        return;
    }

    Player& player = *players[currentPlayerIndex];
    if (!player.isAlive()) {
        endTurnIfNeeded();
        return;
    }

    try {
        if (action == "attack") {
            int dmg = player.basicAttack(boss);
            addLog(player.getName() + " attacks for " + std::to_string(dmg) + " damage.");
        } else if (action == "special") {
            int result = player.specialMove(boss);
            if (result > 0) {
                addLog(player.getName() + " uses a special move for " + std::to_string(result) + " damage.");
            } else if (result < 0) {
                addLog(player.getName() + " uses a special move and heals " + std::to_string(-result) + " HP.");
            } else {
                addLog(player.getName() + " tried a special move but it failed.");
            }
        } else if (action == "defend") {
            player.setDefending(true);
            player.addEnergy(10);
            addLog(player.getName() + " braces for impact.");
        } else if (action == "item") {
            int healed = player.usePotion();
            addLog(player.getName() + " uses a potion and heals " + std::to_string(healed) + " HP.");
        }
    } catch (const std::exception& ex) {
        addLog(std::string("Action failed: ") + ex.what());
        return;
    }

    if (!boss.isAlive()) {
        gameOver = true;
        playerWon = true;
        addLog("The Abyss King has fallen! Victory!");
        return;
    }

    endTurnIfNeeded();
}

void Game::endTurnIfNeeded() {
    if (allPlayersDefeated()) {
        gameOver = true;
        playerWon = false;
        addLog("All heroes have fallen. Defeat.");
        return;
    }

    int n = static_cast<int>(players.size());
    int lastAlive = -1;
    for (int i = 0; i < n; ++i) {
        if (players[i]->isAlive()) lastAlive = i;
    }

    if (currentPlayerIndex == lastAlive) {
        bossTurn();
        if (gameOver) return;
    }

    currentPlayerIndex = findNextAlivePlayer(currentPlayerIndex + 1);
    selectedPlayerIndex = currentPlayerIndex;
}

void Game::bossTurn() {
    if (!boss.isAlive()) return;
    if (allPlayersDefeated()) {
        gameOver = true;
        playerWon = false;
        addLog("All heroes have fallen. Defeat.");
        return;
    }

    std::vector<int> aliveIndices;
    for (int i = 0; i < static_cast<int>(players.size()); ++i) {
        if (players[i]->isAlive()) aliveIndices.push_back(i);
    }
    if (aliveIndices.empty()) {
        gameOver = true;
        playerWon = false;
        addLog("All heroes have fallen. Defeat.");
        return;
    }

    int targetIndex = aliveIndices[std::rand() % aliveIndices.size()];
    Player& target = *players[targetIndex];

    int dmg = 0;
    std::string moveName;
    if (boss.getRage() >= 40) {
        moveName = boss.chooseAttackName();
        dmg = boss.specialMove(target);
    } else {
        moveName = "Heavy Strike";
        dmg = boss.basicAttack(target);
    }

    addLog("Abyss King uses " + moveName + " on " + target.getName() +
           " for " + std::to_string(dmg) + " damage.");

    if (allPlayersDefeated()) {
        gameOver = true;
        playerWon = false;
        addLog("All heroes have fallen. Defeat.");
    }
}

int Game::findNextAlivePlayer(int startIndex) const {
    const int n = static_cast<int>(players.size());
    for (int i = 0; i < n; ++i) {
        const int idx = (startIndex + i) % n;
        if (players[idx]->isAlive()) {
            return idx;
        }
    }
    return 0;
}

bool Game::allPlayersDefeated() const {
    for (const auto& player : players) {
        if (player->isAlive()) return false;
    }
    return true;
}

void Game::resetGame() {
    players.clear();
    players.emplace_back(std::make_unique<Warrior>("Brakus"));
    players.emplace_back(std::make_unique<Mage>("Lyra"));
    players.emplace_back(std::make_unique<Healer>("Seren"));
    boss = Boss("Abyss King");
    currentPlayerIndex = 0;
    selectedPlayerIndex = 0;
    gameOver = false;
    playerWon = false;
    battleLog.clear();
    addLog("Raid restarted.");
}

void Game::addLog(const std::string& line) {
    battleLog.push_back(line);
    const std::size_t maxLines = 12;
    if (battleLog.size() > maxLines) {
        battleLog.erase(battleLog.begin(), battleLog.begin() + (battleLog.size() - maxLines));
    }
}

void Game::draw() {
    window.clear(sf::Color(22, 24, 36));
    drawBackground();
    drawTitle();
    drawPlayers();
    drawBoss();
    drawButtons();
    drawLog();
    drawStatusBar();
    window.display();
}

void Game::drawBackground() {
    sf::RectangleShape panel({1140.f, 700.f});
    panel.setPosition({30.f, 30.f});
    panel.setFillColor(sf::Color(30, 34, 50));
    panel.setOutlineColor(sf::Color(110, 120, 180));
    panel.setOutlineThickness(2.f);
    window.draw(panel);
}

void Game::drawTitle() {
    // ASCII title block
    sf::Text text(font);
    text.setCharacterSize(16);
    text.setFillColor(sf::Color::White);

    std::string ascii =
        "________         ___          ___    ______\n"
        "|..____..|       // \\\\        | . |  |  ___ \\\n"
        "|..|  /../      //   \\\\        |.|   | |    \\\\\n"
        "|..| /../      //_____\\\\       |.|   | |     ||\n"
        "|......|      //_______\\\\      |.|   | |     ||\n"
        "|......\\     //         \\\\     |.|   | |     ||\n"
        "|..| \\..\\   //           \\\\    |.|   | |____ //\n"
        "|__|  \\__\\ //             \\\\  |___|  |_______/\n"
        "              OF THE ABYSS KING\n"
        "   By Justin Michell and Christopher Anderson";

    text.setString(ascii);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(600.f, 80.f);
    window.draw(text);

    // Status line: current turn or victory/defeat
    sf::Text status(font);
    status.setCharacterSize(20);
    status.setFillColor(sf::Color::White);

    if (gameOver) {
        if (playerWon) {
            status.setString("Victory! The Abyss King is defeated.");
            status.setFillColor(sf::Color::Green);
        } else {
            status.setString("Defeat... The Abyss King prevails.");
            status.setFillColor(sf::Color::Red);
        }
    } else {
        std::string turnText = players[currentPlayerIndex]->getName() + "'s turn";
        status.setString(turnText);
    }

    sf::FloatRect sb = status.getLocalBounds();
    status.setOrigin(sb.left + sb.width / 2.f,
                     sb.top + sb.height / 2.f);
    status.setPosition(600.f, 180.f);
    window.draw(status);
}

void Game::drawPlayers() {
    const std::vector<sf::Color> colors = {
        sf::Color(80, 150, 240), sf::Color(180, 100, 250), sf::Color(80, 200, 140)
    };

    for (std::size_t i = 0; i < players.size(); ++i) {
        const float x = 30.f + i * 180.f;
        const float y = 120.f;

        sf::RectangleShape card({160.f, 220.f});
        card.setPosition({x, y});
        card.setFillColor(i == static_cast<std::size_t>(selectedPlayerIndex) ? sf::Color(60, 70, 100) : sf::Color(45, 50, 75));

        if (i == static_cast<std::size_t>(currentPlayerIndex)) {
            card.setOutlineThickness(4.f);
            card.setOutlineColor(sf::Color(255, 215, 0));
        } else {
            card.setOutlineThickness(2.f);
            card.setOutlineColor(players[i]->isAlive() ? sf::Color::White : sf::Color(120, 120, 120));
        }
        window.draw(card);

        sf::CircleShape avatar(34.f);
        avatar.setPosition({x + 46.f, y + 18.f});
        avatar.setFillColor(players[i]->isAlive() ? colors[i] : sf::Color(90, 90, 90));
        window.draw(avatar);

        sf::RectangleShape hpBarBg({120.f, 14.f});
        hpBarBg.setPosition({x + 20.f, y + 125.f});
        hpBarBg.setFillColor(sf::Color(80, 80, 80));
        window.draw(hpBarBg);

        const float hpRatio = static_cast<float>(players[i]->getHealth()) / players[i]->getMaxHealth();
        sf::RectangleShape hpBar({120.f * hpRatio, 14.f});
        hpBar.setPosition({x + 20.f, y + 125.f});
        hpBar.setFillColor(sf::Color(60, 210, 90));
        window.draw(hpBar);

        sf::Text text(font);
        text.setCharacterSize(18);
        text.setFillColor(sf::Color::White);
        text.setString(players[i]->getName());
        text.setPosition({x + 20.f, y + 160.f});
        window.draw(text);

        text.setCharacterSize(15);
        text.setString(players[i]->getClassName());
        text.setPosition({x + 20.f, y + 184.f});
        window.draw(text);

        std::ostringstream stats;
        stats << "HP: " << players[i]->getHealth() << "  EN: " << players[i]->getEnergy()
              << "\nPotions: " << players[i]->getPotions();
        text.setCharacterSize(14);
        text.setString(stats.str());
        text.setPosition({x + 20.f, y + 205.f});
        window.draw(text);
    }
}

void Game::drawBoss() {
    sf::RectangleShape bossPanel({410.f, 300.f});
    bossPanel.setPosition({720.f, 150.f});
    bossPanel.setFillColor(sf::Color(70, 35, 45));
    bossPanel.setOutlineColor(sf::Color(220, 90, 100));
    bossPanel.setOutlineThickness(3.f);
    window.draw(bossPanel);

    sf::CircleShape head(58.f, 6);
    head.setPosition({870.f, 185.f});
    head.setFillColor(boss.isAlive() ? sf::Color(190, 60, 70) : sf::Color(80, 80, 80));
    window.draw(head);

    sf::RectangleShape hpBarBg({300.f, 18.f});
    hpBarBg.setPosition({775.f, 330.f});
    hpBarBg.setFillColor(sf::Color(80, 80, 80));
    window.draw(hpBarBg);

    const float hpRatio = static_cast<float>(boss.getHealth()) / boss.getMaxHealth();
    sf::RectangleShape hpBar({300.f * hpRatio, 18.f});
    hpBar.setPosition({775.f, 330.f});
    hpBar.setFillColor(sf::Color(220, 60, 60));
    window.draw(hpBar);

    sf::Text text(font);
    text.setCharacterSize(26);
    text.setFillColor(sf::Color::White);
    text.setString(boss.getName());
    text.setPosition({820.f, 120.f});
    window.draw(text);

    std::ostringstream info;
    info << "HP: " << boss.getHealth() << "/" << boss.getMaxHealth()
         << "\nRage: " << boss.getRage()
         << "\nNext pattern: " << boss.chooseAttackName();
    text.setCharacterSize(18);
    text.setString(info.str());
    text.setPosition({810.f, 360.f});
    window.draw(text);
}

void Game::drawButtons() {
    for (const auto& button : actionButtons) {
        window.draw(button.shape);
        window.draw(button.label);
    }
}

void Game::drawLog() {
    sf::RectangleShape logPanel({1140.f, 180.f});
    logPanel.setPosition({30.f, 420.f});
    logPanel.setFillColor(sf::Color(24, 27, 40));
    logPanel.setOutlineColor(sf::Color(95, 105, 160));
    logPanel.setOutlineThickness(2.f);
    window.draw(logPanel);

    sf::Text text(font);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);
    text.setString("Battle Log");
    text.setPosition({45.f, 430.f});
    window.draw(text);

    text.setCharacterSize(16);
    float y = 462.f;
    for (const auto& line : battleLog) {
        text.setString("- " + line);
        text.setPosition({50.f, y});
        window.draw(text);
        y += 18.f;
    }
}

void Game::drawStatusBar() {
    sf::Text text(font);
    text.setCharacterSize(16);
    text.setFillColor(sf::Color(220, 220, 220));
    text.setString("Click a hero card to select it. It must be that hero's turn before you can act.");
    text.setPosition({40.f, 685.f});
    window.draw(text);
}

void Game::drawCenteredText(const std::string& textValue, unsigned int size, sf::Vector2f center, sf::Color color) {
    sf::Text text(font);
    text.setString(textValue);
    text.setCharacterSize(size);
    text.setFillColor(color);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(center);
    window.draw(text);
}

bool Game::pointInRect(sf::Vector2f point, const sf::FloatRect& rect) const {
    return rect.contains(point);
}
