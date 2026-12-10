#include <iostream>
int main(){
    int data[5]{};
    for(int& x:data) std::cin>>x;
    int sum=0, maximum=data[0], negative=0;
    for (const int* p = data; p != data + 5; ++p) {
    sum += *p;
    if (*p > maximum) {
        maximum = *p;
        }
    if (*p < 0) {
        ++negative; 
    }
 }
 std::cout << sum << ' ' << maximum << ' ' << negative << '\n';
}
