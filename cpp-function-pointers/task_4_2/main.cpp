#include <iostream>
using Operation = int (*)(int);
int absolute(int x){return x<0?-x:x;}
int doubleValue(int x){return 2*x;}
int clampValue(int x){return x<0?0:(x>50?50:x);}
Operation selectOp(int mode){
    Operation ops[3] = {absolute, doubleValue, clampValue};
    if (mode >= 1 &&  mode <= 3) {
        return ops[mode - 1];
    }
    return nullptr;
}
int aggregate(const int* data,int n,Operation op){
    int sum = 0;
    for (const int* p = data; p != data + n; ++p) {
         sum += op(*p);
    }
    return sum;
}
int main(){int n{},mode{};std::cin>>n>>mode;int data[20]{};for(int i=0;i<n;++i)std::cin>>data[i];
    Operation op = selectOp(mode);
    if (op) {
        std::cout << aggregate(data, n, op) << '\n';
    } else {
        std::cout << "Invalid\n";
    }
}
