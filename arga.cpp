#include <iostream>
#include <string>
using namespace std;

// global variable
const string STATUS_PENDING    = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE       = "DONE";

// cetakan untuk Pesanan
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

// cetakan untuk atrean
struct QueueNode {
    Order data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

// cetakan untuk riwayat pesanan
struct StackNode {
    Order data;
    StackNode* next;
};

struct Stack {
    StackNode* top;
};


bool tambahPesanan(Order*&head, Order*&tail, int orderId, string custName, string menuName, int jumlah, int harga){
    // cek jika ada id double
    Order* curr = head;
    while(curr != nullptr){
        if(curr->orderId == orderId){
            return false;
        }
        curr = curr->next;
    }

    Order *baru = new Order;
    baru->orderId = orderId;
    baru->custName = custName;
    baru->menuName = menuName;
    baru->jumlah = jumlah;
    baru->harga = harga;
    baru->totalHarga = jumlah * harga;
    baru->status = STATUS_PENDING;
    baru->next = nullptr;

    if(head == nullptr){
        head = baru;
        tail = baru;
    }else{
        tail->next = baru;
        tail = baru;
    }
    return true;
}

void tampilSemuaPesanan(Order* head){
    Order* curr = head;
    while(curr != nullptr){
        cout << "Order Id:  " << curr->orderId << endl;
        cout << "Nama:      " << curr->custName << endl;
        cout << "Menu:      " <<curr->menuName << endl;
        cout << "Jumlah:    " << curr->jumlah << endl;
        cout << "Harga:     " << curr->harga << endl;
        cout << "Total:     " << curr->totalHarga << endl;
        cout << "Status:    " << curr->status << endl;
        cout << "===============================\n";
        curr = curr->next;
        cout << endl;
    }
}

void tampilMenu(){
    cout << "\n\n=== L0VE KA$IR ===" << endl;
    cout << "01.    Tambah Pesanan\n";
    cout << "02.    Tampilkan Semua Pesanan\n";
    cout << "03.    Edit Pesanan\n";
    cout << "04.    Hapus Pesanan\n";
    cout << "05.    Cari Id\n";
    cout << "06.    Tambahkan ke Antrean\n";
    cout << "07.    Tambahkan ke Dapur\n";
    cout << "08.    Tampilkan Semua Antrean\n";
    cout << "09.    Tampilkan History Pesanan\n";
    cout << "10.    Tambahkan Ulang Pesanan Terakhir ke Antrean\n";
    cout << "11.    Urutkan Pesanan dari Nama\n";
    cout << "12.    Urutkan Pesanan dari Total Harga\n";
    cout << "13.    Hitung Pendapatan\n";
    cout << "14.    Hitung Pesanan Selesai\n";
    cout << "00.    KELUAR\n";
    cout << "==================\n\n";  
}

Order* cariPesananById(Order* head, int orderId){
    Order* curr = head;
    while (curr != nullptr) {
        if(curr->orderId == orderId){
            return curr;
        }
        curr = curr->next;

    }
    return nullptr;
}

// struct QueueNode {
//     Order data;
//     QueueNode* next;
// };

// struct Queue {
//     QueueNode* front;
//     QueueNode* rear;
// };


bool tambahkanAntrean(Queue& q, const Order& pesanan){
    QueueNode* baru = new QueueNode;
    baru->data = pesanan;
    baru->data.next = nullptr;
    baru->next = nullptr;
    if(q.front == nullptr){
        q.front = baru;
        q.rear = baru;
    }else{
        q.rear->next = baru;
        q.rear = baru;
    }
    return true;
}

int main() {
    // deklarasi variabel
    Order* head = nullptr;
    Order* tail = nullptr;
    Order* curr = nullptr;

    Queue antrean;
    antrean.front = nullptr;
    antrean.rear = nullptr;

    Stack riwayat;
    riwayat.top = nullptr;
    
    int id, jumlah, harga, cariId;
    string nama, menu;
    int pilih = -1;


    // menu
    tampilMenu(); 
    
    while (pilih != 0) {
        cout << "Pilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1:
                cout << "\n======= Tambahkan Pesanan =======\n";
                cout << "Id:        ";
                cin >> id;
                cin.ignore();
                cout << "Nama:      ";
                getline(cin, nama);
                cout << "Menu:      ";
                getline(cin, menu);
                cout << "Jumlah:    ";
                cin >> jumlah;
                cout << "Harga:     ";
                cin >> harga;

                if(tambahPesanan(head, tail, id, nama, menu, jumlah, harga)){
                    cout << "=== Pesanan Id " << id << " Ditambahkan ===\n";
                }else{
                    cout << "=== Order Id " << id << " sudah digunakan ===\n";
                }
                cout << endl;
                break;

            case 2:
                cout << "\n======== Cetak Pesanan ========\n";
                if(head == nullptr){
                    cout << "\n[Belum Ada Pesanan]\n";
                }
                tampilSemuaPesanan(head);
                cout << endl;
                break;

            case 5:
                cout << "\n======== Cari Id ========\n";
                cout << "Cari Id:   "; cin >> cariId;
                curr = cariPesananById(head, cariId);
                if(curr != nullptr){
                    cout << "\n[Id di Temukan]\nc";
                    cout << "Order Id:  " << curr->orderId << endl;
                    cout << "Nama:      " << curr->custName << endl;
                    cout << "Menu:      " << curr->menuName << endl;
                    cout << "Jumlah:    " << curr->jumlah << endl;
                    cout << "Harga:     " << curr->harga << endl;
                    cout << "Total:     " << curr->totalHarga << endl;
                    cout << "Status:    " << curr->status << endl;
                    cout << "===============================\n";
                    cout << endl;
                }else{
                    cout << "\n[Tidak Di Temukan]\n\n";
                }
                
                break;
            
            case 6:
                cout << "\n======== Tambahkan ke Antrean ========\n";
                cout << "Cari Id:   "; cin >> cariId;
                curr = cariPesananById(head, cariId);
                if(curr != nullptr){
                        if(curr->status == STATUS_PENDING){
                            curr->status = STATUS_PROCESSING;
                            if(tambahkanAntrean(antrean, *curr)){
                                cout << "\n[Sukses Di Tambahkan]\n\n";
                            }
                        }else{
                            cout << "\n[Tidak Sah]\n\n";
                        }
                    
                }else{
                    cout << "\n[Id Tidak Di Temukan]\n\n";
                }    
                break;
            
            case 0:
                cout << "\n[Anda Keluar]\n\n";
                break;
            default:
                cout << "\n[Kesalahan Input]\n\n";
                break;
        }
    }
    return 0;
}

