#include <iostream>
#include <ctime>
#include <thread>
#include <chrono>
#include <string>
#include <fstream>

struct Vector2D {
    float x;
    float y;
};

class BouncingBall {
private:
    Vector2D position;
    Vector2D velocity;
    struct { int r, g, b; } color;
    int width, height;

    void LogCollision(const std::string& side) {
        std::ofstream log("collisions.txt", std::ios::app);
        if (log.is_open()) log << side << "\n";
    }

public:
    BouncingBall(float x, float y, float vx, float vy, int w, int h)
        : position{x, y}, velocity{vx, vy}, color{255, 255, 255}, width{w}, height{h} {}

    int GetX() const { return (int)position.x; }
    int GetY() const { return (int)position.y; }
    int GetR() const { return color.r; }
    int GetG() const { return color.g; }
    int GetB() const { return color.b; }

    void UpdateColor(int hour) {
        float t = hour / 23.0f;
        auto calc = [](float t, int target) { return 255 + (int)(t * (target - 255)); };
        color.r = calc(t, 220);
        color.g = calc(t, 20);
        color.b = calc(t, 60);
    }

    void UpdatePosition() {
        position.x += velocity.x;
        position.y += velocity.y;
        if (position.x <= 1 || position.x >= width - 2)  { velocity.x = -velocity.x; LogCollision("X"); }
        if (position.y <= 1 || position.y >= height - 2) { velocity.y = -velocity.y; LogCollision("Y"); }
    }
};

int main() {
    const int W = 70, H = 25;
    BouncingBall ball(W/2.0f, H/2.0f, 1.4f, 0.9f, W, H);

    std::ofstream("collisions.txt", std::ios::trunc) << "--- Start ---\n";

    int mode = 1;
    while (true) {
        std::time_t now = std::time(nullptr);
        std::tm* local = std::localtime(&now);
        int hour = local ? local->tm_hour : 0;

        ball.UpdateColor(hour);
        ball.UpdatePosition();

        std::cout << "\033[2J\033[H";
        std::cout << "+" << std::string(W, '-') << "+\n";

        for (int row = 0; row < H; ++row) {
            std::cout << "|";
            for (int col = 0; col < W; ++col) {
                if (row == ball.GetY() && col == ball.GetX())
                    std::cout << "\033[38;2;" << ball.GetR() << ";" << ball.GetG() << ";" << ball.GetB() << "m●\033[0m";
                else
                    std::cout << " ";
            }
            std::cout << "|\n";
        }

        std::cout << "+" << std::string(W, '-') << "+\n";
        std::cout << " Hour: " << hour << " | Color: (" << ball.GetR() << "," << ball.GetG() << "," << ball.GetB() << ")\n";

        switch (mode) {
            case 1: std::cout << " Mode: Normal\n"; break;
            case 2: std::cout << " Mode: Eco\n"; break;
            default: std::cout << " Mode: Unknown\n";
        }
        std::cout << " Ctrl+C to exit\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(45));
    }
}