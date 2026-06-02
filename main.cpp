#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

const int MAX_VALUE = 100;
const std::string HIGH_SCORES_FILENAME = "high_scores.txt";

int main() {
    std::srand(std::time(nullptr));
    const int target_value = std::rand() % MAX_VALUE + 1;
    
    std::cout << "Hi! Enter your name, please:" << std::endl;
    std::string user_name;
    std::cin >> user_name;
    
    int current_value = 0;
    int attempts = 0;
    
    std::cout << "Enter your guess (1.." << MAX_VALUE << "):" << std::endl;
    
    while (true) {
        std::cin >> current_value;
        attempts++;
        
        if (current_value < target_value) {
            std::cout << "greater than " << current_value << std::endl;
        }
        else if (current_value > target_value) {
            std::cout << "less than " << current_value << std::endl;
        }
        else {
            std::cout << "you win! attempts = " << attempts << std::endl;
            break;  // ← Выход из цикла
        }
    }
    
    // Запись результата
    {
        std::ofstream out_file{HIGH_SCORES_FILENAME, std::ios_base::app};
        if (!out_file.is_open()) {
            std::cout << "Failed to open file for write: " << HIGH_SCORES_FILENAME << "!" << std::endl;
            return -1;
        }
        out_file << user_name << ' ' << attempts << std::endl;
    }
    
    // Вывод таблицы рекордов
    {
        std::ifstream in_file{HIGH_SCORES_FILENAME};
        if (!in_file.is_open()) {
            std::cout << "Failed to open file for read: " << HIGH_SCORES_FILENAME << "!" << std::endl;
            return -1;
        }
        
        std::cout << "\nHigh scores table:" << std::endl;
        
        std::string username;
        int high_score = 0;
        while (in_file >> username >> high_score) {
            std::cout << username << '\t' << high_score << std::endl;
        }
    }
    
    return 0;
}