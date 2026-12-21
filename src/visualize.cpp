#include "console/Utf8Console.hpp"
#include "life/LifeEngine.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

// Ставит курсор в левый верхний угол, чтобы кадр рисовался на том же месте.
void moveCursorHome() {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD home;
    home.X = 0;
    home.Y = 0;
    SetConsoleCursorPosition(handle, home);
#else
    std::cout << "\033[H";
#endif
}

// Прячет курсор, чтобы он не мигал поверх поля.
void hideCursor() {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    if (GetConsoleCursorInfo(handle, &info)) {
        info.bVisible = FALSE;
        SetConsoleCursorInfo(handle, &info);
    }
#else
    std::cout << "\033[?25l";
#endif
}

// Возвращает курсор после окончания показа.
void showCursor() {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    if (GetConsoleCursorInfo(handle, &info)) {
        info.bVisible = TRUE;
        SetConsoleCursorInfo(handle, &info);
    }
#else
    std::cout << "\033[?25h";
#endif
}

}  // namespace

// Показывает 100 шагов автомата на сохранённом решении, 2 кадра в секунду.
int main(int argc, char** argv) {
    enableUtf8Console();
    try {
        if (argc < 2) {
            throw std::invalid_argument("Использование: life_vis <файл_решения> [--width N] [--height N] [--steps N]");
        }

        std::string path = argv[1];
        int width = kFieldWidth;
        int height = kFieldHeight;
        int steps = kLifeSteps;
        for (int i = 2; i < argc; ++i) {
            const std::string key = argv[i];
            if (i + 1 >= argc) {
                throw std::invalid_argument("У параметра " + key + " нет значения");
            }
            const int value = std::stoi(argv[++i]);
            if (key == "--width") {
                width = value;
            } else if (key == "--height") {
                height = value;
            } else if (key == "--steps") {
                steps = value;
            } else {
                throw std::invalid_argument("Неизвестный параметр " + key);
            }
        }

        LifeEngine engine(width, height);
        BitVector field = engine.loadMatrix(path);

        hideCursor();
        for (int step = 0; step <= steps; ++step) {
            moveCursorHome();
            std::cout << "Шаг " << step << " из " << steps << "   \n";
            std::cout << engine.toMatrix(field) << std::flush;
            if (step < steps) {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));  // 2 кадра в секунду
                field = engine.step(field);
            }
        }
        showCursor();
        return 0;
    } catch (const std::exception& error) {
        showCursor();
        std::cerr << error.what() << '\n';
        return 1;
    }
}
