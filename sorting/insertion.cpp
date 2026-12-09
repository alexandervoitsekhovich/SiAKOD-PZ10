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

    for (int i = 1; i < size; ++i) {
        int value = numbers[i];
        int j = i;
        while (j > 0 && numbers[j - 1] > value) {
            numbers[j] = numbers[j - 1];
            --j;
        }
        numbers[j] = value;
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
