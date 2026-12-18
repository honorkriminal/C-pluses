#include <iostream>
#include <map>
#include <string>

int main() {
    int n;
    std::cin >> n;

    std::map<std::string, int> inventory;
    std::string item;

    for (int i = 0; i < n; ++i) {
        std::cin >> item;
        ++inventory[item];
    }

    std::string query;
    std::cin >> query;

    if (inventory.count(query)) {
        std::cout << inventory.at(query) << '\n';
    } else {
        std::cout << 0 << '\n';
    }

    for (auto it = inventory.cbegin(); it != inventory.cend(); ++it) {
        std::cout << it->first << ' ' << it->second << '\n';
    }
}
