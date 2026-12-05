#include <iostream>
#include <string>
using namespace std;


struct Order{
    int orderId;
    string customerName;
    string menuName;
    int quantity;
    int unitPrice;
    int totalPrice;
    string status;
    Order *next;
};

int main(){


    return 0;
}