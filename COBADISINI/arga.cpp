#include <iostream>
#include <string>
using namespace std;

struct Order {
    int orderId;
    string customerName;
    string menuName;
    int quantityl;
    int unitPrice;
    int totalPrice;
    string status;

};

int faktorial(int num){
    if(num <= 1){
        return 1;
    }
    return num * faktorial(num - 1);
}

int main(){
    int n = 5;
    cout << faktorial(n)<< endl;
    return 0;
}

