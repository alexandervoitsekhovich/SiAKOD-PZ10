#include <chrono>
#include <iostream>

int main() {
    int size;
    std::cin >> size;

    int* numbers = new int[size];
    for (int i = 0; i < size; ++i) {
        std::cin >> numbers[i];
    }

    const auto start = std::chrono::steady_clock::now();

    for (int end = size - 1; end > 0; --end) {
        for (int i = 0; i < end; ++i) {
            if (numbers[i] > numbers[i + 1]) {
                int temporary = numbers[i];
                numbers[i] = numbers[i + 1];
                numbers[i + 1] = temporary;
            }
        }
    }

    const auto end = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    for (int i = 0; i < size; ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << numbers[i];
    }
    std::cout << '\n' << elapsed.count() << " мкс\n";

    delete[] numbers;
    return 0;
}
