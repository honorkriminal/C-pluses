#include <iostream>
int twice(int x){return 2*x;}
int decrease(int x){return x-10;}
int square(int x){return x*x;}
int main(){int mode{},x{};std::cin>>mode>>x;
    int (*action)(int) = nullptr;
    switch (mode) {
        case 1: action = twice; break;
        case 2: action = decrease; break;
        case 3: action = square; break;
    }
    if (action) {
        std::cout << action(x) << '\n';
    } else {
        std::cout << "Invalid\n";
    }
}
