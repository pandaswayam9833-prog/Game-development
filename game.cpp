#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 5;

// Player class
class Player {
public:
    int x, y;

    Player(int startX, int startY) {
        x = startX;
        y = startY;
    }

    // Move player while respecting grid boundaries
    void move(int dx, int dy) {
        int newX = x + dx;
        int newY = y + dy;

        if (newX >= 0 && newX < SIZE &&
            newY >= 0 && newY < SIZE) {
            x = newX;
            y = newY;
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

// Generate random obstacles
vector<Obstacle> generateObstacles() {
    vector<Obstacle> obstacles;

    int count = 5 + rand() % 4; // 5 to 8 obstacles

    while (obstacles.size() < count) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        // Avoid player's starting position and goal
        if ((x == 0 && y == 0) ||
            (x == SIZE - 1 && y == SIZE - 1)) {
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

    char move;

    cout << "===== GRID GAME =====\n";
    cout << "P = Player\n";
    cout << "# = Obstacle\n";
    cout << "G = Goal\n";

    while (true) {
        system("cls");
        draw(player, obstacles);

        cout << "\nW = Up";
        cout << "\nS = Down";
        cout << "\nA = Left";
        cout << "\nD = Right";
        cout << "\nQ = Quit";

        cout << "\nEnter your move: ";
        cin >> move;

        int dx = 0, dy = 0;

        // Determine movement direction
        if (move == 'w' || move == 'W') {
            dx = -1;
        }
        else if (move == 's' || move == 'S') {
            dx = 1;
        }
        else if (move == 'a' || move == 'A') {
            dy = -1;
        }
        else if (move == 'd' || move == 'D') {
            dy = 1;
        }
        else if (move == 'q' || move == 'Q') {
            break;
        }
        else {
            cout << "\nInvalid move!";
            continue;
        }

        int newX = player.x + dx;
        int newY = player.y + dy;

        // Check grid boundaries
        if (newX < 0 || newX >= SIZE ||
            newY < 0 || newY >= SIZE) {
            cout << "\nCannot move outside the grid!";
             system("pause");
            continue;
        }

        // Check obstacle collision
        if (isObstacle(newX, newY, obstacles)) {
            cout << "\nObstacle encountered! Move blocked.";
             system("pause");
            continue;
        }

        // Move player
        player.move(dx, dy);

        // Check winning condition
        if (player.x == SIZE - 1 &&
            player.y == SIZE - 1) {

            draw(player, obstacles);
            cout << "\nCongratulations! You reached the goal!";
            break;
        }
    }

    cout << "\nGame Over!";
    return 0;
}
