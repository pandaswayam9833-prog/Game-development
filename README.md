# This is my 1st project 

## 🎮 Game Rules

1. **Starting Position:** The player (`P`) starts at the top-left corner of the 5×5 grid.

2. **Goal:** Reach the goal (`G`) located at the bottom-right corner of the grid.

3. **Player Movement:** Use the following keys to move the player:
| Key | Action |
|-----|-----|
|  A  | Move Left |
|  D  | Move Right |
| W / SPACE | Jump |
|  Q  | Quit |

4. **Grid Boundaries:** The player cannot move outside the 5×5 grid. Any illegal move will be rejected.

5. **Obstacles:** Between 5 and 8 obstacles (`#`) are randomly generated when the game starts.

6. **Obstacle Collision:** The player cannot move into a cell containing an obstacle. The movement will be blocked, and a warning message will be displayed.

7. **Unique Obstacle Positions:** Obstacles cannot overlap each other, the player's starting position, or the goal.

8. **Terminal Refresh:** The terminal screen refreshes after every movement to display the updated grid.

9. **Winning Condition:** The player wins by successfully reaching the goal (`G`).

10. **Game Over:** The game ends when the player reaches the goal or chooses to quit using `Q`.

### Grid Symbols

| Symbol | Description |
|:---:|---|
| `P` | Player |
| `#` | Obstacle |
| `G` | Goal |
| `.` | Empty Cell |

### Objective
Navigate through the grid, avoid randomly placed obstacles, and reach the goal to win the game!

## 🚀 New Game Features

### New Features

- **Two Levels:** Two different levels loaded from external text files.
- **Coin Collection:** Collect coins to earn 10 points each.
- **Scoring System:** Tracks the player's total score across both levels.
- **Level Progression:** Completing Level 1 automatically unlocks Level 2.
- **Game State Management:** Includes Menu, Playing, Game Over and Win states.
- **Restart System:** Allows players to restart the game.
- **Automated Testing:** Includes four tests for collision, scoring, gravity and level loading.


### Scoring System

Each collected coin awards 10 points.

The score is maintained when progressing from Level 1 to Level 2.

### Level Files

- `level1.txt` – First level layout.
- `level2.txt` – Second level layout.

Both levels are loaded dynamically when the game starts or progresses.

