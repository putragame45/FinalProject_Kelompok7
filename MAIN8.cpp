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

// Fungsi ini sebagai proses tukar untuk FR 11 (Bubbleshort)
void tukarIsiOrder(Order* a, Order* b){
    Order sementara = *a;

    a->orderId = b->orderId;
    a->custName = b->custName;
    a->menuName = b->menuName;
    a->jumlah = b->jumlah;
    a->harga = b->harga;
    a->totalHarga = b->totalHarga;
    a->status = b->status;

    b->orderId = sementara.orderId;
    b->custName = sementara.custName;
    b->menuName = sementara.menuName;
    b->jumlah = sementara.jumlah;
    b->harga = sementara.harga;
    b->totalHarga = sementara.totalHarga;
    b->status = sementara.status;
}


// FR 11. Bubble short untuk ngurutin nama (A-Z).
void bubbleSortByNama(Order* head){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    bool adaTukar = true;
    Order* batas = nullptr;

    while(adaTukar){
        adaTukar = false;
        Order* penelusur = head;

        while(penelusur->next != batas){
            if(penelusur->custName > penelusur->next->custName){
                tukarIsiOrder(penelusur, penelusur->next);
                adaTukar = true;
            }
            penelusur = penelusur->next;
        }
        batas = penelusur;
    }
}

// FR12: Mengurutkan pesanan berdasarkan totalHarga (ascending: kecil ke besar) dengan Selection Sort
void selectionSortByTotalHarga(Order* head){
    if(head == nullptr || head->next == nullptr){
        return;
    }

    for(Order* i = head; i->next != nullptr; i = i->next){
        Order* minNode = i;

        for(Order* j = i->next; j != nullptr; j = j->next){
            if(j->totalHarga < minNode->totalHarga){
                minNode = j;
            }
        }

        if(minNode != i){
            swap(i->orderId, minNode->orderId);
            swap(i->custName, minNode->custName);
            swap(i->menuName, minNode->menuName);
            swap(i->jumlah, minNode->jumlah);
            swap(i->harga, minNode->harga);
            swap(i->totalHarga, minNode->totalHarga);
            swap(i->status, minNode->status);
        }
    }
}

// FR13
int hitungTotalPendapatan(Order* head){
    if(head == nullptr){
        return 0;
    }

    int total = 0;
    if(head->status == STATUS_DONE){
        total = head->totalHarga;
    }

    return total + hitungTotalPendapatan(head->next);
}

// FR14
int jumlahSelesai(Order* head){
    if(head == nullptr){
        return 0;
    }

    int hitung = 0;
    if(head->status == STATUS_DONE){
        hitung++;
    }else{
        hitung += 0;
    }
    return hitung + jumlahSelesai(head->next);
}

int main(){
    Order* head = nullptr;
    Order* tail = nullptr;
    Order* curr = nullptr;
    Queue antrean;
    antrean.front = nullptr;
    antrean.rear = nullptr;
    Stack riwayat;
    riwayat.top = nullptr;
    int id, jumlah, harga;
    string nama, menu, status;
    int cariId = -1;
    int pilih = -1;
    bool inputValid = true;
    tampilkanMenu();
    while(pilih != 0){
        cout << "Pilih Menu: ";
        if(!(cin >> pilih)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[INPUT TIDAK VALID - HARUS ANGKA]\n\n";
            pilih = -1;
            continue;
        }
        switch (pilih) {
            case 1:
                inputValid = true;
                cout << "\n======== Tambah Pesanan ========\n";
                cout << "Order Id:        ";
                if(!(cin >> id)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "\n[Order Id Harus Berupa Angka]\n\n";
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if(cariPesananById(head, id) != nullptr){
                    cout << "\n[Order Id Sudah Ada, Pesanan Tidak Ditambahkan]\n\n";
                    break;
                }

                cout << "Nama Pelanggan:  ";
                getline(cin, nama);
                cout << "Nama Menu:       ";
                getline(cin, menu);
                cout << "Jumlah:          ";
                if(!(cin >> jumlah)){
                    cin.clear();
                    inputValid = false;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Harga Satuan:    ";
                if(!(cin >> harga)){
                    cin.clear();
                    inputValid = false;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if(inputValid && tambahPesanan(head, tail, id, nama, menu, jumlah, harga)){
                    cout << "\n[Pesanan Berhasil Ditambahkan]\n\n";
                }else{
                    cout << "\n[Data Tidak Valid]\n\n";
                }
                break;
            case 2:
                cout << "\n======== Semua Pesanan ========\n";
                tampilSemuaPesanan(head);
                cout << endl;
                break;
            case 3:
                cout << "\n======== Ubah Pesanan ========\n";
                cout << "Order Id:           "; cin >> cariId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                curr = cariPesananById(head, cariId);
                if(curr == nullptr){
                    cout << "\n[ID Tidak Ditemukan]\n\n";
                    break;
                }

                cout << "Nama Menu Baru:     "; getline(cin, menu);
                cout << "Jumlah Baru:        "; cin >> jumlah;
                cout << "Harga Satuan Baru:  "; cin >> harga;

                if(!menu.empty() && ubahPesanan(head, cariId, menu, jumlah, harga)){
                    cout << "\n[Pesanan Berhasil Diubah]\n\n";
                }else{
                    cout << "\n[Gagal Diubah: ID Tidak Ditemukan, Bukan PENDING, atau Data Tidak Valid]\n\n";
                }
                break;
            case 4:
                cout << "\n======== Hapus Pesanan ========\n";
                cout << "Order Id:  "; cin >> cariId;

                if(hapusPesanan(head, tail, cariId)){
                    cout << "\n[Pesanan Berhasil Dihapus]\n\n";
                }else{
                    cout << "\n[Gagal Dihapus: ID Tidak Ditemukan atau Bukan PENDING]\n\n";
                }
                break;
            case 5:
                cout << "\n======== Cari Id ========\n";
                cout << "Cari Id:   "; cin >> cariId;
                curr = cariPesananById(head, cariId);
                if(curr != nullptr){
                    cout << "\n[Id di Temukan]\n";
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
                    cout << "\n[Id Tidak Di Temukan]\n\n";
                }
                break;
            case 6:
                cout << "\n======== Tambahkan Antrean ========\n";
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
            case 7: {
                cout << "\n======== Proses Pesanan (Dapur) ========\n";
                
                Order pesananSelesai;
                if(prosesPesananBerikutnya(antrean, riwayat, head, pesananSelesai)){
                    cout << "\n[Pesanan Selesai Diproses]\n";
                    cout << "Order Id:  " << pesananSelesai.orderId << endl;
                    cout << "Nama:      " << pesananSelesai.custName << endl;
                    cout << "Menu:      " << pesananSelesai.menuName << endl;
                    cout << "Total:     " << pesananSelesai.totalHarga << endl;
                    cout << "Status:    " << pesananSelesai.status << endl;
                    cout << "========================================\n\n";
                }else{
                    cout << "\n[Antrean Kosong, Tidak Ada Pesanan Diproses]\n\n";
                }
                break;
            }
            case 8:
                cout << "\n======== Semua Antrean ========\n";
                tampilkanSemuaAntrean(antrean);
                break;
            case 9:
                cout << "\n======== Riwayat Penyelesaian ========\n";
                tampilkanRiwayatPenyelesaian(riwayat);
                break;
            case 10:
                {
                cout << "\n======== Undo Penyelesaian Terakhir ========\n";
                Order pesananDikembalikan;
                if(undoPenyelesaianTerakhir(riwayat, antrean, head, pesananDikembalikan)){
                    cout << "\n[Penyelesaian Dibatalkan & Dimasukkan Ulang ke Antrean]\n";
                    cout << "Order Id:  " << pesananDikembalikan.orderId << endl;
                    cout << "Nama:      " << pesananDikembalikan.custName << endl;
                    cout << "Menu:      " << pesananDikembalikan.menuName << endl;
                    cout << "Total:     " << pesananDikembalikan.totalHarga << endl;
                    cout << "Status:    " << pesananDikembalikan.status << endl;
                    cout << "============================================\n\n";
                }else{
                    cout << "\n[Riwayat Kosong, Tidak Ada Pesanan untuk Di-undo]\n\n";
                }
                break;
                }
            case 11:
                cout << "\n======== Urutkan Pesanan dari Nama ========\n";
                if(head == nullptr){
                    cout << "\n[Daftar Pesanan Kosong]\n\n";
                }else{
                    bubbleSortByNama(head);
                    cout << "\n[Pesanan Berhasil Diurutkan dari Nama A-Z]\n\n";
                    tampilSemuaPesanan(head);
                }
                break;
            case 12:
                cout << "\n======== Urutkan Pesanan dari Total Harga ========\n";
                if(head == nullptr){
                    cout << "\n[Daftar Pesanan Kosong]\n\n";
                }else{
                    selectionSortByTotalHarga(head);
                    cout << "\n[Pesanan Berhasil Diurutkan dari Total Harga Termurah]\n\n";
                    tampilSemuaPesanan(head);
                }
                break;
            case 13:
                cout << "\n======== Total Pendapatan ========\n";
                cout << "Total Pendapatan: Rp " << hitungTotalPendapatan(head) << "\n\n";
                break;  
            case 14:
                cout << "\n======== Hitung Pesanan Done ========\n" << endl;
                int selesai; 
                selesai = jumlahSelesai(head);
                printf("JUMLAH PESANAN STATUS DONE [%d]\n\n", selesai);
                break;
            case 15:
                tampilkanMenu();
                break;
            case 0:
                cout << "[KELUAR]\n";
                break;
            default:
                cout << "[INPUT TIDAK VALID]\n\n";
                break;
        }
    }
    return 0;
}