#include <iostream>
#include <conio.h>      // Dùng cho _kbhit() và _getch()
#include <windows.h>    // Dùng cho Sleep()
#include <ctime> // Dùng cho srand() và time()
#include <deque>
#include <map>

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 10;
pair<int, int> food;
map<pair<int, int>, char> board;
deque<pair<int, int>> snake;
int dx = 1, dy = 0;
bool gameOver = false;

// Hàm tạo thức ăn mới
void spawnFood() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    food = {x, y};
    board[food] = 'F';
}

// Hàm vẽ màn hình
void drawBoard() {
    system("cls");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pair<int, int> p = {x, y};
            if (board.count(p)) {
                cout << board[p];
            } else {
                cout << ' ';
            }
        }
        cout << endl;
    }
}

// Hàm di chuyển rắn
void moveSnake() {
    pair<int, int> head = snake.front();
    pair<int, int> newHead = {head.first + dx, head.second + dy};

    // Kiểm tra va chạm
    if (newHead.first < 0 || newHead.first >= WIDTH || 
        newHead.second < 0 || newHead.second >= HEIGHT || 
        board.count(newHead)) {
        gameOver = true;
        return;
    }

    // Ăn thức ăn
    if (newHead == food) {
        snake.push_front(newHead);
        board[newHead] = 'O';
        spawnFood();
    } else {
        snake.push_front(newHead);
        board[newHead] = 'O';

        pair<int, int> tail = snake.back();
        board.erase(tail); // Xóa đuôi
        snake.pop_back();
    }
}

// Hàm xử lý input
void input() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'w') { dx = 0; dy = -1; }
        else if (ch == 's') { dx = 0; dy = 1; }
        else if (ch == 'a') { dx = -1; dy = 0; }
        else if (ch == 'd') { dx = 1; dy = 0; }
    }
}

int main() {
    srand(time(0));
    snake.push_back({WIDTH / 2, HEIGHT / 2});
    board[snake.front()] = 'O';
    spawnFood();

    while (!gameOver) {
        drawBoard();
        input();
        moveSnake();
        Sleep(200);  // Giảm tốc độ game
    }

    cout << "\n💀 Game Over! Điểm của bạn: " << snake.size() - 1 << endl;
    return 0;
}
