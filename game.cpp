#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
// #include <thread>
// #include <chrono>
#include <conio.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <unistd.h>
#include <fstream>
#include <utility>
#include <limits>
// #include <windows.h>

using namespace std;

const int SIZE = 5;
const int GRAVITY = 1;
const int JUMP_VELOCITY = -3;
const int MAX_FALL_SPEED = 2;
constexpr int TICK_RATE = 100;

// Player class
class Player {
public:
    int x, y;
    int vy = 0;              
    bool grounded = false;  

    Player(int startX, int startY) {
        x = startX;
        y = startY;
    }

    // Horizontal movement
    void move(int dx, int dy) {
        int newX = x + dx;
        int newY = y + dy;

        if (newX >= 0 && newX < SIZE &&
            newY >= 0 && newY < SIZE) {

            x = newX;
            y = newY;
        }
    }

    // Jump only when standing on something
    void jump() {
        if (grounded) {
            vy = JUMP_VELOCITY;
            grounded = false;
        }
    }
};

// Obstacle structure
struct Obstacle {
    int x, y;
    char symbol;

    Obstacle(int posX, int posY, char s = '#') {
        x = posX;
        y = posY;
        symbol = s;
    }
};

struct Level {
    int startX, startY;
    int goalX, goalY;

    vector<Obstacle> obstacles;
    vector<pair<int, int>> coins;

    Level() {
        startX = 0;
        startY = 0;
        goalX = 4;
        goalY = 4;
    }
};

bool loadLevel(const string& filename, Level& level) {

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    level = Level();

    string line;
    int row = 0;
    bool startFound = false;
    bool goalFound = false;

    while (getline(file, line)) {

        if (row >= SIZE || line.length() != SIZE) {
            file.close();
            return false;
        }

        for (int col = 0; col < SIZE; col++) {

            char cell = line[col];

            if (cell == '@') {
                if (startFound) {
                    file.close();
                    return false;
                }

                level.startX = row;
                level.startY = col;
                startFound = true;
            }

            else if (cell == 'G') {
                if (goalFound) {
                    file.close();
                    return false;
                }

                level.goalX = row;
                level.goalY = col;
                goalFound = true;
            }

            else if (cell == '#') {
                level.obstacles.push_back(
                    Obstacle(row, col)
                );
            }

            else if (cell == 'C') {
                level.coins.push_back({row, col});
            }

            else if (cell != '.') {
                file.close();
                return false;
            }
        }

        row++;
    }

    file.close();

    return row == SIZE && startFound && goalFound;
}

const int COIN_POINTS = 10;

void collectCoin(
    Player& player,
    vector<pair<int, int>>& coins,
    int& score
) {

    for (int i = 0; i < coins.size(); i++) {

        if (player.x == coins[i].first &&
            player.y == coins[i].second) {

            score += COIN_POINTS;

            coins.erase(coins.begin() + i);
            break;
        }
    }
}

// Check whether a position contains an obstacle
bool isObstacle(int x, int y, const vector<Obstacle>& obstacles) {
    for (const auto& obs : obstacles) {
        if (obs.x == x && obs.y == y) {
            return true;
        }
    }
    return false;
}


void updatePhysics(Player& player, const vector<Obstacle>& obstacles) {

    // Apply vertical movement using current velocity
    int direction = (player.vy > 0) ? 1 : -1;
    int steps = abs(player.vy);

    for (int i = 0; i < steps; i++) {

        int nextX = player.x + direction;

        // Check top boundary
        if (nextX < 0) {
            player.x = 0;
            player.vy = 0;
            break;
        }

        // Check floor boundary
        if (nextX >= SIZE) {
            player.x = SIZE - 1;
            player.vy = 0;
            break;
        }

        // Check obstacle collision
        if (isObstacle(nextX, player.y, obstacles)) {
            player.vy = 0;
            break;
        }

        player.x = nextX;
    }

    // Check grounded status
    player.grounded =
        (player.x == SIZE - 1 ||
         isObstacle(player.x + 1, player.y, obstacles));

    // Stop downward movement when grounded
    if (player.grounded && player.vy > 0) {
        player.vy = 0;
    }
    else if (!player.grounded) {
        // Apply gravity after movement
        player.vy = min(player.vy + GRAVITY, MAX_FALL_SPEED);
    }
}


bool isPlatformCell(int x, int y) {
    return (x == 3 && y >= 1 && y <= 3);
}

// Generate random obstacles
vector<Obstacle> generateObstacles() {
    vector<Obstacle> obstacles;

    int count = 0+ rand() % 4; // 5 to 8 obstacles

    while (obstacles.size() < count) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        // Avoid player's starting position and goal and Platform
        if ((x == 0 && y == 0) ||
            (x == SIZE - 1 && y == SIZE - 1) ||
            isPlatformCell(x, y)) {
            continue;
        }

        // Avoid overlapping obstacles
        if (!isObstacle(x, y, obstacles)) {
            obstacles.push_back(Obstacle(x, y));
        }
    }

    return obstacles;
}

// Draw player, obstacles and goal
    void draw(
        const Player& player,
        const Level& level)
        {

    cout << "\n";

    for (int i = 0; i < SIZE; i++) {

        for (int j = 0; j < SIZE; j++) {

            if (i == player.x && j == player.y) {
                cout << " P ";
            }

            else if (i == level.goalX &&
                     j == level.goalY) {
                cout << " G ";
            }

            else if (isObstacle(
                i, j, level.obstacles
            )) {
                cout << " # ";
            }

            else {

                bool coinFound = false;

                for (const auto& coin : level.coins) {

                    if (coin.first == i &&
                        coin.second == j) {

                        coinFound = true;
                        break;
                    }
                }

                if (coinFound) {
                    cout << " C ";
                }
                else {
                    cout << " . ";
                }
            }
        }

        cout << endl;
    }
}

enum class GameState {
    Menu,
    Playing,
    GameOver,
    Win
};
bool testCollision() {

    vector<Obstacle> obstacles;

    obstacles.push_back(Obstacle(2, 2));

    return isObstacle(2, 2, obstacles) &&
           !isObstacle(1, 1, obstacles);
}
bool testScoring() {

    Player player(1, 1);

    vector<pair<int, int>> coins = {
        {1, 1}
    };

    int score = 0;

    collectCoin(player, coins, score);
    collectCoin(player, coins, score);

    return score == 10 && coins.empty();
}
bool testGravityClamp() {

    int velocity = 10;

    velocity = min(
        velocity + GRAVITY,
        MAX_FALL_SPEED
    );

    return velocity == MAX_FALL_SPEED;
}
bool testLevelLoading() {

    Level level;

    if (!loadLevel("level1.txt", level)) {
        return false;
    }

    return level.startX == 0 &&
           level.startY == 0 &&
           level.goalX == 4 &&
           level.goalY == 4 &&
           level.coins.size() == 2;
}
void runTests() {

    cout << "\n===== GAME TESTS =====\n\n";

    int passed = 0;
    int total = 4;

    if (testCollision()) {
        cout << "[PASS] Collision Detection\n";
        passed++;
    }
    else {
        cout << "[FAIL] Collision Detection\n";
    }

    if (testScoring()) {
        cout << "[PASS] Scoring System\n";
        passed++;
    }
    else {
        cout << "[FAIL] Scoring System\n";
    }

    if (testGravityClamp()) {
        cout << "[PASS] Gravity Clamp\n";
        passed++;
    }
    else {
        cout << "[FAIL] Gravity Clamp\n";
    }

    if (testLevelLoading()) {
        cout << "[PASS] Level Loading\n";
        passed++;
    }
    else {
        cout << "[FAIL] Level Loading\n";
    }

    cout << "\nTests Passed: "
         << passed << "/" << total << endl;
}
int main(int argc, char* argv[]) {

    srand(time(0));

    // Run automated tests
    if (argc > 1 && string(argv[1]) == "--test") {
        runTests();
        return 0;
    }

    GameState state = GameState::Menu;

    Player player(0, 0);

    Level level;

    int currentLevel = 1;
    int score = 0;

    string message = "";

    while (true) {

        switch (state) {

        // ================= MENU =================

        case GameState::Menu: {

            system("cls");

            cout << "============================\n";
            cout << "       GRID ADVENTURE       \n";
            cout << "============================\n";

            cout << "\n1. Start Game";
            cout << "\n2. Quit";

            cout << "\n\nEnter choice: ";

            int choice;
            cin >> choice;

            if (choice == 1) {

                currentLevel = 1;
                score = 0;

                if (loadLevel("level1.txt", level)) {

                    player = Player(
                        level.startX,
                        level.startY
                    );

                    state = GameState::Playing;
                }
                else {
                    cout << "\nUnable to load Level 1!";
                    system("pause");
                }
            }

            else if (choice == 2) {
                return 0;
            }

            break;
        }

        // ================= PLAYING =================

        case GameState::Playing: {

            int dy = 0;

            // Keyboard input
            if (_kbhit()) {

                char key = _getch();

                message = "";

                if (key == 'a' || key == 'A') {
                    dy = -1;
                }

                else if (key == 'd' || key == 'D') {
                    dy = 1;
                }

                else if (key == 'w' ||
                         key == 'W' ||
                         key == ' ') {

                    player.jump();
                }

                else if (key == 'q' || key == 'Q') {

                    state = GameState::GameOver;
                    break;
                }
            }

            // Apply physics
            updatePhysics(player, level.obstacles);

            // Horizontal movement
            if (dy != 0) {

                int newY = player.y + dy;

                if (newY >= 0 && newY < SIZE &&
                    !isObstacle(
                        player.x,
                        newY,
                        level.obstacles
                    )) {

                    player.move(0, dy);
                }
                else {
                    message = "Movement blocked!";
                }
            }

            // Update grounded status
            player.grounded =
                (player.x == SIZE - 1 ||
                 isObstacle(
                     player.x + 1,
                     player.y,
                     level.obstacles
                 ));

            if (player.grounded && player.vy > 0) {
                player.vy = 0;
            }

            // Collect coins
            collectCoin(
                player,
                level.coins,
                score
            );

            // Check goal
            if (player.x == level.goalX &&
                player.y == level.goalY) {

                if (currentLevel == 1) {

                    currentLevel = 2;

                    if (loadLevel("level2.txt", level)) {

                        player = Player(
                            level.startX,
                            level.startY
                        );

                        message = "Level 2 unlocked!";
                    }
                    else {
                        message = "Unable to load Level 2!";
                        state = GameState::GameOver;
                    }
                }

                else {
                    state = GameState::Win;
                }
            }

            system("cls");

            cout << "===== GRID ADVENTURE =====\n";

            cout << "\nLevel: " << currentLevel;
            cout << "\nScore: " << score;

            draw(player, level);

            cout << "\n\nA = Left";
            cout << "\nD = Right";
            cout << "\nW / SPACE = Jump";
            cout << "\nQ = Quit";

            if (player.grounded) {
                cout << "\n\nPlayer is grounded.";
            }

            if (!message.empty()) {
                cout << "\n" << message;
            }

            sleep(1.5);

            break;
        }

        // ================= GAME OVER =================

        case GameState::GameOver: {

            system("cls");

            cout << "============================\n";
            cout << "          GAME OVER         \n";
            cout << "============================\n";

            cout << "\nFinal Score: " << score;

            cout << "\n\nR = Restart";
            cout << "\nQ = Quit";

            char choice;
            cin >> choice;

            if (choice == 'r' || choice == 'R') {
                state = GameState::Menu;
            }
            else {
                return 0;
            }

            break;
        }

        // ================= WIN =================

        case GameState::Win: {

            system("cls");

            cout << "============================\n";
            cout << "       CONGRATULATIONS      \n";
            cout << "============================\n";

            cout << "\nYou completed both levels!";

            cout << "\nFinal Score: " << score;

            cout << "\n\nR = Play Again";
            cout << "\nQ = Quit";

            char choice;
            cin >> choice;

            if (choice == 'r' || choice == 'R') {
                state = GameState::Menu;
            }
            else {
                return 0;
            }

            break;
        }

        }
    }

    return 0;
}
