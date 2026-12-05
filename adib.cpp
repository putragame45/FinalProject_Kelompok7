#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct Order
{
    int orderId;
    string custName;
    string menuName;
    int jumlah;
    int harga;
    int totalharga;
    string status;
    Order* next;
};

struct QueueNode
{
    Order data;
    QueueNode* next;
};

struct Queue
{
    QueueNode* front;
    QueueNode* rear;
};

struct StackNode
{
    Order data;
    StackNode* next;
};

struct Stack
{
    StackNode* top;
};




int main() {
    
    return 0;
}