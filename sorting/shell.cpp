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

    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; ++i) {
            int value = numbers[i];
            int j = i;
            while (j >= gap && numbers[j - gap] > value) {
                numbers[j] = numbers[j - gap];
                j -= gap;
            }
            numbers[j] = value;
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
