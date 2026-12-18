#include <iostream>
#include <map>
#include <string>

int main() {
    std::multimap<std::string, std::string> items;
    items.insert({"mage", "potion"});
    items.insert({"archer", "arrow"});
    items.insert({"mage", "staff"});

    std::string player;
    std::cin >> player;

    std::cout << items.count(player) << '\n';

    for (auto it = items.cbegin(); it != items.cend(); ++it) {
        if (it->first == player) {
            std::cout << it->second << '\n';
        }
    }
}
