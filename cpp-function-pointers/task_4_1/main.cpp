#include <iostream>
int smaller(int a,int b){return a<b?a:b;}
int larger(int a,int b){return a>b?a:b;}
int distance(int a,int b){return a>b?a-b:b-a;}
int (*selectOp(int mode))(int,int){
    switch (mode) {
        case 1: return smaller;
        case 2: return larger;
        case 3: return distance;
    }
    return nullptr;
}
int main(){int mode{},a{},b{};std::cin>>mode>>a>>b;
    int (*op)(int, int) = selectOp(mode);
    if (op) {
        std::cout << op(a, b) << '\n';
    } else {
        std::cout << "Invalid\n";
    }
}
