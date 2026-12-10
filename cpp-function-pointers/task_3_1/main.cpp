#include <iostream>
bool isEven(int x){return x%2==0;}
bool isPositive(int x){return x>0;}
bool isNegative(int x){return x<0;}
int count(const int* data,int n,bool (*pred)(int)){
    int matches = 0;
    for (int i = 0; i < n; ++i) {
        if (pred(data[i])) {
            ++matches;
        }
    }
    return matches;
}
int main(){int n{},mode{};std::cin>>n>>mode;int data[20]{};for(int i=0;i<n;++i)std::cin>>data[i];
    bool (*pred)(int) = nullptr;
    switch (mode) {
        case 1: pred = isEven; break;
        case 2: pred = isPositive; break;
        case 3: pred = isNegative; break;
    }
    if (pred) {
        std::cout << count(data, n, pred) << '\n';
    } else {
        std::cout << "Invalid\n";
    }
}
