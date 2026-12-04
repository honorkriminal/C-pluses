#include <iostream>

int main() {
	int a, b, delta;
	std::cin >> a >> b >> delta;

	const int limit = 100;
	const int* reader = &a;
	int* const fixed = &a;
	const int* const locked = &limit;

	*fixed += delta;
	std::cout << *reader << ' ' << *locked << '\n';

	reader = &b;
	std::cout << *reader << ' ' << *fixed << '\n';
}
