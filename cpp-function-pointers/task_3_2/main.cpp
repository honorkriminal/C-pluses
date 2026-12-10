#include <iostream>
int plus3(int x){return x+3;}
int negate(int x){return -x;}
int square(int x){return x*x;}
void transform(int* data,int n,int (*op)(int)){
    for (int i = 0; i < n; ++i) {
        *(data + i) = op(*(data + i));
    }
}
int main(){int n{},mode{};std::cin>>n>>mode;int data[20]{};for(int i=0;i<n;++i)std::cin>>data[i];
    int (*op)(int) = nullptr;
    switch (mode) {
        case 1: op = plus3; break;
        case 2: op = negate; break;
        case 3: op = square; break;
    }
    
    if (op) {
        transform(data, n, op);
    } else {
        std::cout << "Invalid\n";
    }
    
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << data[i];
    }
    std::cout << '\n';
}
