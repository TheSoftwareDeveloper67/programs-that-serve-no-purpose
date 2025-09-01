#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // for system()

int main() {
    std::ofstream file("output.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file!\n";
        return 1;
    }

    std::string text;
    std::cout << "Type your text: ";
    std::getline(std::cin, text);

    file << text;
    file.close();

    std::cout << "Text saved to output.txt\n";

    // Open the file in default program (on Windows)
    system("start \"\" \"output.txt\"");
    system("start cmd");

    return 0;
}
