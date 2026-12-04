// ConsoleApplication15.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>

int main()
{
	int data[5]{};
	for (auto& x : data) {
		std::cin >> x;
	}

	int delta;
	std::cin >> delta;
	for (auto& x : data) {
		x += delta;
	}

	for (int i = 0; i < 5; ++i) {
		if (i > 0) {
			std::cout << ' ';
		}
		std::cout << data[i];
	}
	std::cout << '\n';

	int sum = 0;
	int maximum = data[0];
	for (int i = 0; i < 5; ++i) {
		const int* p = &data[i];
		sum += *p;
		if (*p > maximum) {
			maximum = *p;
		}
	}

	std::cout << sum << ' ' << maximum << '\n';
}
