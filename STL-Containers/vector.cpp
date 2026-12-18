#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores;
    int score, sum = 0;

    while (std::cin >> score && score != -1) {
        scores.push_back(score);
        sum += score;
    }

    if (scores.empty()) {
        std::cout << "EMPTY\n";
        return 0;
    }

    double average = static_cast<double>(sum) / scores.size();
    std::vector<int> result;

    for (auto it = scores.begin(); it != scores.end(); ++it) {
        if (*it >= average) {
            result.push_back(*it);
        }
    }

    for (auto it = result.begin(); it != result.end(); ++it) {
        if (it != result.begin()) std::cout << ' ';
        std::cout << *it;
    }
    std::cout << '\n';
}
