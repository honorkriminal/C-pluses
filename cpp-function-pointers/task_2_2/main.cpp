#include <iostream>
int add(int a,int b){return a+b;}
int sub(int a,int b){return a-b;}
int mul(int a,int b){return a*b;}
int main(){int a{},b{},q{};std::cin>>a>>b>>q;
    int (*ops[3])(int, int) = {add, sub, mul};
    for (int i = 0; i < q; ++i) {
         int mode;
         std::cin >> mode;
         if (mode >= 0 && mode < 3) {
             std::cout << ops[mode](a, b) << '\n';
             } else {
                 std::cout << "Invalid\n";
             }
    }
}
