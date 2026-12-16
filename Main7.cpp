#include <iostream>
#include <string>
#include <limits>
using namespace std;

const string STATUS_PENDING = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE = "DONE";

struct Order{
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
    Order data; // salinan pesanan
    QueueNode* next;
};
struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

struct StackNode{
    Order data;
    StackNode* next;
};

struct Stack {
    StackNode* top;
};

void tampilkanMenu(){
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
    cout << "15.    HOME\n";
    cout << "00.    KELUAR\n";
    cout << "==================\n"; 
    cout << "[Input Tanpa 0 di Depan]\n\n";
}

// FR01
// nambah pesennan baru di akhir daftar jika data valid dan ID belum ada
bool tambahPesanan(Order*& head, Order*& tail, int orderId, string custName, string menuName, int jumlah, int harga){
    if(custName.empty() || menuName.empty() || jumlah <= 0 || harga <= 0){
        return false;
    }

    Order* penelusur = head;
    while(penelusur != nullptr){
        if(penelusur->orderId == orderId){
            return false;
        }
        penelusur = penelusur->next;
    }

    Order* nodeBaru = new Order;
    nodeBaru->orderId = orderId;
    nodeBaru->custName = custName;
    nodeBaru->menuName = menuName;
    nodeBaru->jumlah = jumlah;
    nodeBaru->harga = harga;
    nodeBaru->totalHarga = jumlah * harga;
    nodeBaru->status = STATUS_PENDING;
    nodeBaru->next = nullptr;

    if(head == nullptr){
        head = nodeBaru;
        tail = nodeBaru;
    }else{
        tail->next = nodeBaru;
        tail = nodeBaru;
    }
    return true;
}

// FR02
// Menampilkan seluruh pesanan dari head sampai nullptr
void tampilSemuaPesanan(Order* head){
    if(head == nullptr){
        cout << "Daftar pesanan kosong" << endl;
        return;
    }

    Order* penelusur = head;
    while(penelusur != nullptr){
        cout << "Order Id:  " << penelusur->orderId << endl;
        cout << "Nama:      " << penelusur->custName << endl;
        cout << "Menu:      " << penelusur->menuName << endl;
        cout << "Jumlah:    " << penelusur->jumlah << endl;
        cout << "Harga:     " << penelusur->harga << endl;
        cout << "Total:     " << penelusur->totalHarga << endl;
        cout << "Status:    " << penelusur->status << endl;
        cout << "===============================\n";
        penelusur = penelusur->next;
    }
}

// FR03: mengubah menu, jumlah, dan harga pesanan yang berstatus PENDING lalu hitung ulang total harga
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

// FR04: menghapus pesanan yang berstatus PENDING dari linked list dan membetulkan posisi head & tail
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
        // node tengah atau akhir: node sebelum melewati node ini
        previous->next = current->next;
    }

    // jika node terakhir yang dihapus, tail mundur ke node sebelumnya (menjadi nullptr kalau list jadi kosong)
    if (current == tail){
        tail = previous;
    }

    delete current;
    return true;
}

// FR05
Order* cariPesananById(Order* head, int orderId){
    Order* curr = head;
    while (curr != nullptr) {
        if(curr->orderId == orderId){
            return curr;
            break;
        }
        curr = curr->next;
    }
    return nullptr;
}

// FR06
bool tambahkanAntrean(Queue& antrean, const Order &curr){
    QueueNode* baru = new QueueNode;
    baru->data = curr;
    baru->data.next = nullptr;
    baru->next = nullptr;
    if(antrean.front == nullptr){
        antrean.front = baru;
        antrean.rear = baru;
    }else{
        antrean.rear->next = baru;
        antrean.rear = baru;
    }
    return true;
}

// FR07: Proses pesanan paling depan dari antrean -> set DONE -> push ke riwayat -> dequeue
bool prosesPesananBerikutnya(Queue& antrean, Stack& riwayat, Order* head, Order& hasilDiproses){
    if(antrean.front == nullptr){
        return false;
    }

    QueueNode* temp = antrean.front;
    Order pesananDiproses = temp->data;
    pesananDiproses.status = STATUS_DONE;
    pesananDiproses.next = nullptr;

    Order* asli = cariPesananById(head, pesananDiproses.orderId);
    if(asli != nullptr){
        asli->status = STATUS_DONE;
    }

    StackNode* nodeRiwayat = new StackNode;
    nodeRiwayat->data = pesananDiproses;
    nodeRiwayat->next = riwayat.top;
    riwayat.top = nodeRiwayat;

    antrean.front = antrean.front->next;
    if(antrean.front == nullptr){
        antrean.rear = nullptr;
    }
    delete temp;

    hasilDiproses = pesananDiproses;
    return true;
}

// FR08: Tampilkan semua pesanan yang masih berada di antrean
void tampilkanSemuaAntrean(const Queue& antrean){
    if(antrean.front == nullptr){
        cout << "\n[Antrean Kosong]\n\n";
        return;
    }

    QueueNode* curr = antrean.front;
    int no = 1;
    while(curr != nullptr){
        cout << "\n--- Antrean #" << no++ << " ---\n";
        cout << "Order Id:  " << curr->data.orderId << endl;
        cout << "Nama:      " << curr->data.custName << endl;
        cout << "Menu:      " << curr->data.menuName << endl;
        cout << "Jumlah:    " << curr->data.jumlah << endl;
        cout << "Harga:     " << curr->data.harga << endl;
        cout << "Total:     " << curr->data.totalHarga << endl;
        cout << "Status:    " << curr->data.status << endl;
        curr = curr->next;
    }
    cout << "=======================\n\n";
}

//FR09: Menampilkan riwayat penyelesaian(terbaru dahulu)->metode: Stack
void tampilkanRiwayatPenyelesaian(const Stack& riwayat){
    // BR09: Tangani jika stack kosong tanpa crash
    if(riwayat.top == nullptr){
        cout << "\n[Riwayat Penyelesaian Kosong]\n\n";
        return;
    }

    StackNode* curr = riwayat.top;
    int no = 1;
    while(curr != nullptr){
        cout << "\n--- Riwayat #" << no++ << " ---\n";
        cout << "Order Id:  " << curr->data.orderId << endl;
        cout << "Nama:      " << curr->data.custName << endl;
        cout << "Menu:      " << curr->data.menuName << endl;
        cout << "Jumlah:    " << curr->data.jumlah << endl;
        cout << "Harga:     " << curr->data.harga << endl;
        cout << "Total:     " << curr->data.totalHarga << endl;
        cout << "Status:    " << curr->data.status << endl;
        curr = curr->next;
    }
    cout << "=======================\n\n";
}

// FR10: Membatalkan penyelesaian terakhir (undo) dan mengantrekan ulang -> Stack
bool undoPenyelesaianTerakhir(Stack& riwayat, Queue& antrean, Order* head, Order& hasilUndo){
    // BR09: Jika stack riwayat kosong, batalkan operasi dengan aman
    if(riwayat.top == nullptr){
        return false;
    }

    // 1. Ambil node paling atas (terbaru) dari Stack
    StackNode* temp = riwayat.top;
    Order pesananUndo = temp->data;
    
    // 2. Ubah status kembali menjadi status antrean 
    pesananUndo.status = STATUS_PROCESSING;
    pesananUndo.next = nullptr;

    // 3. Perbarui juga status pada Linked List utama agar sinkron
    Order* asli = cariPesananById(head, pesananUndo.orderId);
    if(asli != nullptr){
        asli->status = STATUS_PROCESSING;
    }

    // 4. Masukkan kembali pesanan ke bagian belakang Queue (ENQUEUE)
    tambahkanAntrean(antrean, pesananUndo);

    // 5. Geser pointer top stack ke elemen di bawahnya dan hapus node lama
    riwayat.top = riwayat.top->next;
    delete temp;

    hasilUndo = pesananUndo;
    return true;
}

// FR11: ngurutno pesenan berdasarkan nama pelanggan (A- Z) dengan Bubble Sort
void bubbleSortByNama(Order* head){
    if(head == nullptr || head