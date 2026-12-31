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
void draw(const Player& player,
          const vector<Obstacle>& obstacles) {

    cout << "\n";

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (i == player.x && j == player.y) {
                cout << " P ";
            }
            else if (i == SIZE - 1 && j == SIZE - 1) {
                cout << " G ";
            }
            else if (isObstacle(i, j, obstacles)) {
                cout << " # ";
            }
            else {
                cout << " . ";
            }
        }
        cout << endl;
    }
}

int main() {
    srand(time(0));

    Player player(0, 0);

    vector<Obstacle> obstacles = generateObstacles();
    obstacles.push_back(Obstacle(3, 1));
    obstacles.push_back(Obstacle(3, 2));
    obstacles.push_back(Obstacle(3, 3));


    cout << "===== GRID GAME =====\n";
    cout << "P = Player\n";
    cout << "# = Obstacle\n";
    cout << "G = Goal\n";

    string message = "";

while (true) {

    int dy = 0;

    // Read keyboard without blocking the game
    if (_kbhit()) {

        char key = _getch();

        message = "";

        if (key == 'a' || key == 'A') {
            dy = -1;
        }
        else if (key == 'd' || key == 'D') {
            dy = 1;
        }
        else if (key == 'w' || key == 'W' || key == ' ') {
            player.jump();
        }
        else if (key == 'q' || key == 'Q') {
            break;
        }
    }

    // Apply gravity and vertical movement
    updatePhysics(player, obstacles);

    // Apply horizontal movement
    if (dy != 0) {

        int newY = player.y + dy;

        if (newY >= 0 && newY < SIZE &&
            !isObstacle(player.x, newY, obstacles)) {

            player.move(0, dy);
        }
        else {
            message = "Illegal move! Movement blocked.";
        }
    }

    // Update grounded status after horizontal movement
    player.grounded =
        (player.x == SIZE - 1 ||
         isObstacle(player.x + 1, player.y, obstacles));

    if (player.grounded && player.vy > 0) {
        player.vy = 0;
    }

    // Refresh terminal
    system("cls");

    draw(player, obstacles);

    cout << "\nA = Left";
    cout << "\nD = Right";
    cout << "\nW / SPACE = Jump";
    cout << "\nQ = Quit";

    // cout << "\nVelocity: " << player.vy;

    if (player.grounded) {
        cout << "\nPlayer is grounded.";
    }

    if (!message.empty()) {
        cout << "\n" << message;
    }

    // Check winning condition
    if (player.x == SIZE - 1 &&
        player.y == SIZE - 1) {

        cout << "\nCongratulations! You reached the goal!";
        break;
    }

    // Fixed timestep

        sleep(1.5);
}

    cout << "\nGame Over!";
    return 0;
}
