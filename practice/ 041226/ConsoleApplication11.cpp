#include <iostream>

void splitCharge(int total, int& first, int& second) {
	first = total / 2;
	second = total - first;
}

int main() {
	int total;
	std::cin >> total;

	int first = 0;
	int second = 0;
	splitCharge(total, first, second);

	std::cout << total << ' ' << first << ' ' << second << '\n';
}