#include <iostream>
#include <string>

using namespace std;

const string STATUS_PENDING    = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE       = "DONE";

struct Order
{
    int orderId;
    string custName;
    string menuName;
    int jumlah;
    int harga;
    int totalHarga;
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

//ubah menu, jumlah, dan harga pesanan yang berstatus PENDING lalu hitung ulang total harga
bool ubahPesanan(Order* head, int orderId, string menuBaru, int jumlahBaru, int hargaBaru)
{
    // pastikan jumlah dan harga lebih dari 0 (tidak negatif)
    if (jumlahBaru <= 0 || hargaBaru <= 0){
        return false;
    }

    // cari node berdasarkan ID
    Order* current = head;
    while (current != nullptr && current->orderId != orderId){
        current = current->next;
    }

    // ketika ID tidak ditemukan atau status bukan PENDING
    if (current == nullptr || current->status != STATUS_PENDING){
        return false;
    }

    // ganti data lama menjadi data baru
    current->menuName = menuBaru;
    current->jumlah = jumlahBaru;
    current->harga = hargaBaru;
    current->totalHarga = jumlahBaru * hargaBaru;

    return true;
}

// menghapus pesanan yang berstatus PENDING dari linked list dan membetulkan posisi head & tail
bool hapusPesanan(Order*& head, Order*& tail, int orderId)
{
    Order* previous = nullptr;
    Order* current = head;

    // cari node berdasarkan ID sambil mencatat node sebelumnya
    while (current != nullptr && current->orderId != orderId){
        previous = current;
        current = current->next;
    }

    // ketika ID tidak ditemukan atau status selain PENDING (proses/selesai)
    if (current == nullptr || current->status != STATUS_PENDING){
        return false;
    }

    if (previous == nullptr){
        // node pertama: head diarahkan ke node berikutnya
        head = current->next;
    }
    else
    {
        // node tengah atau akhir: node sebelumnya melewati node ini
        previous->next = current->next;
    }

    // jika node terakhir yang dihapus, tail mundur ke node sebelumnya (menjadi nullptr kalau list jadi kosong)
    if (current == tail){
        tail = previous;
    }

    delete current;
    return true;
}

// mencari pesanan berdasarkan ID, mengembalikan alamat pesanan asli atau nullptr jikalau tidak ditemukan
Order* cariPesananById(Order* head, int orderId)
{
    Order* current = head;
    while (current != nullptr){
        if (current->orderId == orderId){
            return current;
        }
        else{
       current = current->next;
        }
    }
    return nullptr;
}

int main() {
    
    return 0;
}