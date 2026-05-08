#include <iostream>
#include <list>
#include <array>
#include <deque>
#include <set>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <random>

// Завдання 1: Вказівник на функцію для перевірки на непарність
bool isOdd(int n) {
    return n % 2 != 0;
}

// Завдання 2: Вказівник на функцію для порівняння довжин рядків
bool compareLength(const std::string& a, const std::string& b) {
    return a.length() < b.length();
}

// Завдання 3: Фанктор для застосування податку
struct TaxApplier {
    double taxRate;
    TaxApplier(double rate) : taxRate(rate) {}
    
    void operator()(double& price) const {
        price += price * taxRate;
    }
};

// Завдання 4: Фанктор для перевірки входження в діапазон
struct WithinRange {
    int minVal, maxVal;
    WithinRange(int min, int max) : minVal(min), maxVal(max) {}
    
    bool operator()(int val) const {
        return val >= minVal && val <= maxVal;
    }
};

int main() {

    // 1. std::list<int> на 20 елементів, std::remove_if та isOdd
    std::cout << "--- Завдання 1 ---\n";
    std::list<int> myList(20);

    std::generate(myList.begin(), myList.end(), []() { return std::rand() % 100; });
    
    std::cout << "До: ";
    for (int n : myList) std::cout << n << " ";
    
    myList.erase(std::remove_if(myList.begin(), myList.end(), isOdd), myList.end());
    
    std::cout << "\nПісля (видалено непарні): ";
    for (int n : myList) std::cout << n << " ";
    std::cout << "\n\n";

    // 2. std::array<string>, сортування за довжиною імені
    std::cout << "--- Завдання 2 ---\n";
    std::array<std::string, 5> names = {"Vlad", "Pasha", "Demian", "Oleksandr", "Ian"};
    
    std::sort(names.begin(), names.end(), compareLength);
    
    std::cout << "Посортовані імена: ";
    for (const auto& name : names) std::cout << name << " ";
    std::cout << "\n\n";

    // 3. std::deque<double>, фанктор TaxApplier
    std::cout << "--- Завдання 3 ---\n";
    std::deque<double> prices = {100.0, 450.50, 1200.0, 89.99};
    
    std::for_each(prices.begin(), prices.end(), TaxApplier(0.20));
    
    std::cout << "Ціни з урахуванням податку: ";
    for (double price : prices) std::cout << price << " ";
    std::cout << "\n\n";

    // 4. std::set<int>, фанктор WithinRange та std::count_if
    std::cout << "--- Завдання 4 ---\n";
    std::set<int> mySet = {5, 12, 25, 30, 45, 60, 75, 90};
    
    int countInRange = std::count_if(mySet.begin(), mySet.end(), WithinRange(20, 50));
    std::cout << "Кількість елементів між 20 та 50: " << countInRange << "\n\n";

    // 5. std::map<string, int>, вивід елементів > 100
    std::cout << "--- Завдання 5 ---\n";
    std::map<std::string, int> warehouse = {
        {"Apple iPhone 11", 150},
        {"Apple iPhone 13", 45},
        {"Apple iPhone 15", 300},
        {"Apple iPhone 17", 15}
    };
    
    std::cout << "Товари, кількість яких більша 100:\n";
    std::for_each(warehouse.begin(), warehouse.end(), [](const std::pair<const std::string, int>& item) {
        if (item.second > 100) {
            std::cout << "- " << item.first << " (" << item.second << " шт.)\n";
        }
    });
    std::cout << "\n";

    // 6. std::vector<int>, заміна від'ємних чисел на нуль
    std::cout << "--- Завдання 6 ---\n";
    std::vector<int> numbers = {15, -3, 42, -99, 0, 8, -1};
    
    std::replace_if(numbers.begin(), numbers.end(), [](int x) { return x < 0; }, 0);
    
    std::cout << "Вектор після заміни: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\n\n";

    // 7. std::vector<int>, сума та середнє значення без std::accumulate
    std::cout << "--- Завдання 7 ---\n";
    std::vector<int> values = {10, 20, 30, 40, 50};
    int totalSum = 0;
    
    // Використання stateful лямбди (захоплення змінної за посиланням)
    std::for_each(values.begin(), values.end(), [&totalSum](int x) {
        totalSum += x;
    });
    
    double average = values.empty() ? 0.0 : static_cast<double>(totalSum) / values.size();
    std::cout << "Сума: " << totalSum << ", Середнє значення: " << average << "\n\n";

    // 8. Підрахунок кількості голосних у рядку
    std::cout << "--- Завдання 8 ---\n";
    std::string text = "Asus Tuf Gaming A15";
    
    int vowelCount = std::count_if(text.begin(), text.end(), [](char c) {
        c = std::tolower(c);
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
    });
    
    std::cout << "Текст: " << text << "\n";
    std::cout << "Кількість голосних літер: " << vowelCount << "\n";

    return 0;
}