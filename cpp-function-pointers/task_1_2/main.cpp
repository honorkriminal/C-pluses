#include <iostream>
int main(){
    int a[2][3]{};
    for(auto& row:a) for(int& x:row) std::cin>>x;
    int row{},col{},value{}; std::cin>>row>>col>>value;
    if (row >= 1 && row <= 2 && col >= 1 && col <= 3) {
        int* p = a[row - 1];
        *(p + col - 1) = value;
    } else {
        std::cout << "Invalid\n";
    }
    
    for (int i = 0; i < 2; ++i) {
         const int* p = a[i];
         if (i > 0) {
             std::cout << ' ';
         }
         std::cout << *p + *(p + 1) + *(p + 2); 
    }
    std::cout << '\n';
}
