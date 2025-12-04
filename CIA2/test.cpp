#include <iostream>
using namespace std;

int main() {
    float price = 10.5;
    int quantity = 5;
    double total;
    
    if (quantity > 0) {
        total = price * quantity;
        return total;
    }
    
    return 0;
}