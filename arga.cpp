#include <iostream>
#include <string>
using namespace std;

const string STATUS_PENDING    = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE       = "DONE";

struct Order {
  int orderId;
  string custName;
  string menuName;
  int jumlah;
  int harga;
  int totalHarga;
  string status;
  Order* next;
};

struct QueueNode {
    Order data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

struct StackNode {
    Order data;
    StackNode* next;
};

struct Stack {
    StackNode* top;
};

Order* cariPesananById(Order* head, int orderId){

    return nullptr;
}

bool enqueue(Queue& q, const Order& pesanan){
    
    return false;
}

int main() {
    
    return 0;
}