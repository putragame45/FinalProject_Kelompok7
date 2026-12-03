#include <iostream>
#include <string>
#include <limits>
using namespace std;

/* ==============================================================
   RESTAURANT ORDER MANAGEMENT SYSTEM - SATU FILE
   Setiap anggota HANYA mengisi bagiannya sendiri (cari tulisan
   "BAGIAN ANGGOTA X"). Jangan ubah nama fungsi, tipe kembalian,
   dan parameternya, dan jangan mengubah bagian anggota lain.
   Semua fungsi sudah punya isi kosong supaya program bisa
   dikompilasi dari awal.
   ============================================================== */

/* ---------- DATA BERSAMA (jangan diubah sendiri) ---------- */
const string STATUS_PENDING    = "PENDING";
const string STATUS_PROCESSING = "PROCESSING";
const string STATUS_DONE       = "DONE";

struct Order {
    int    orderId;
    string customerName;
    string menuName;
    int    quantity;
    double unitPrice;
    double totalPrice;      // = quantity * unitPrice
    string status;
    Order* next;            // untuk Linked List
};

struct QueueNode { Order data; QueueNode* next; };
struct Queue     { QueueNode* front; QueueNode* rear; };

struct StackNode { Order data; StackNode* next; };
struct Stack     { StackNode* top; };

/* ---------- DAFTAR FUNGSI (jangan diubah sendiri) ---------- */
// Anggota 1
bool   tambahPesanan(Order*& head, int orderId, const string& customer,
                     const string& menu, int qty, double unitPrice);   // FR01
void   tampilSemuaPesanan(Order* head);                                // FR02
Order* cariPesananById(Order* head, int orderId);                      // FR05
// Anggota 2
bool   ubahPesanan(Order* head, int orderId, const string& newMenu,
                   int newQty, double newUnitPrice);                   // FR03
bool   hapusPesanan(Order*& head, int orderId);                        // FR04
double hitungTotalPendapatan(Order* head);                             // FR13
int    hitungJumlahSelesai(Order* head);                               // FR14
// Anggota 3
void initQueue(Queue& q);
bool isQueueEmpty(const Queue& q);
bool enqueue(Queue& q, const Order& order);                            // FR06
bool dequeue(Queue& q, Order& hasil);                                  // FR07
void tampilAntrean(const Queue& q);                                    // FR08
// Anggota 4
void initStack(Stack& s);
bool isStackEmpty(const Stack& s);
bool push(Stack& s, const Order& order);
bool pop(Stack& s, Order& hasil);
void tampilRiwayat(const Stack& s);                                    // FR09
bool batalkanPenyelesaianTerakhir(Stack& s, Queue& q, Order* head);    // FR10
void bubbleSortByNama(Order* head);                                    // FR11
void selectionSortByTotal(Order* head);                                // FR12


/* ==============================================================
   BAGIAN ANGGOTA 1 : FR01, FR02, FR05 (Linked List)
   ============================================================== */

bool tambahPesanan(Order*& head, int orderId, const string& customer,
                   const string& menu, int qty, double unitPrice) {
    // TODO Anggota 1: buat node baru, hitung totalPrice, status PENDING,
    //                 tambahkan ke akhir daftar. Return true jika berhasil.
    return false;
}

void tampilSemuaPesanan(Order* head) {
    // TODO Anggota 1: tampilkan semua pesanan dari head sampai NULL
}

Order* cariPesananById(Order* head, int orderId) {
    // TODO Anggota 1: cari pesanan dengan ID tersebut, return NULL jika tidak ada
    return NULL;
}


/* ==============================================================
   BAGIAN ANGGOTA 2 : FR03, FR04, FR13, FR14
   ============================================================== */

bool ubahPesanan(Order* head, int orderId, const string& newMenu,
                 int newQty, double newUnitPrice) {
    // TODO Anggota 2: hanya boleh jika status PENDING; hitung ulang totalPrice
    return false;
}

bool hapusPesanan(Order*& head, int orderId) {
    // TODO Anggota 2: hanya boleh jika status PENDING
    return false;
}

double hitungTotalPendapatan(Order* head) {
    // TODO Anggota 2: WAJIB rekursif; jumlahkan totalPrice yang statusnya DONE
    return 0;
}

int hitungJumlahSelesai(Order* head) {
    // TODO Anggota 2: WAJIB rekursif; hitung pesanan berstatus DONE
    return 0;
}


/* ==============================================================
   BAGIAN ANGGOTA 3 : FR06, FR07, FR08 (Queue)
   ============================================================== */

void initQueue(Queue& q) {
    q.front = NULL;
    q.rear = NULL;
}

bool isQueueEmpty(const Queue& q) {
    return q.front == NULL;
}

bool enqueue(Queue& q, const Order& order) {
    // TODO Anggota 3: masukkan ke belakang antrean
    return false;
}

bool dequeue(Queue& q, Order& hasil) {
    // TODO Anggota 3: ambil dari depan antrean, simpan ke hasil
    return false;
}

void tampilAntrean(const Queue& q) {
    // TODO Anggota 3: tampilkan isi antrean dari depan ke belakang
}


/* ==============================================================
   BAGIAN ANGGOTA 4 : FR09, FR10, FR11, FR12 (Stack + Sorting)
   ============================================================== */

void initStack(Stack& s) {
    s.top = NULL;
}

bool isStackEmpty(const Stack& s) {
    return s.top == NULL;
}

bool push(Stack& s, const Order& order) {
    // TODO Anggota 4: taruh di puncak stack
    return false;
}

bool pop(Stack& s, Order& hasil) {
    // TODO Anggota 4: ambil dari puncak stack, simpan ke hasil
    return false;
}

void tampilRiwayat(const Stack& s) {
    // TODO Anggota 4: tampilkan dari puncak (terbaru dahulu)
}

bool batalkanPenyelesaianTerakhir(Stack& s, Queue& q, Order* head) {
    // TODO Anggota 4: pop dari stack, enqueue ulang ke antrean,
    //                 ubah status pesanan itu di daftar (head)
    return false;
}

void bubbleSortByNama(Order* head) {
    // TODO Anggota 4: Bubble Sort nama pelanggan A-Z.
    //                 Tukar ISI datanya, jangan tukar pointer next.
}

void selectionSortByTotal(Order* head) {
    // TODO Anggota 4: Selection Sort totalPrice kecil ke besar
}


/* ==============================================================
   MENU UTAMA (sudah jadi, tidak perlu diubah)
   ============================================================== */

void tampilMenu() {
    cout << "\n===== RESTAURANT ORDER MANAGEMENT SYSTEM =====\n";
    cout << " 1. Tambah pesanan baru\n";
    cout << " 2. Tampilkan seluruh pesanan\n";
    cout << " 3. Ubah pesanan (PENDING)\n";
    cout << " 4. Hapus pesanan (PENDING)\n";
    cout << " 5. Cari pesanan berdasarkan ID\n";
    cout << " 6. Masukkan pesanan ke antrean\n";
    cout << " 7. Proses pesanan berikutnya\n";
    cout << " 8. Tampilkan antrean pesanan\n";
    cout << " 9. Tampilkan riwayat penyelesaian\n";
    cout << "10. Batalkan penyelesaian terakhir\n";
    cout << "11. Urutkan berdasarkan nama pelanggan\n";
    cout << "12. Urutkan berdasarkan total harga\n";
    cout << "13. Hitung total pendapatan\n";
    cout << "14. Hitung jumlah pesanan selesai\n";
    cout << " 0. Keluar\n";
    cout << "Pilih menu: ";
}

void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    Order* head = NULL;   // awal daftar pesanan
    Queue  antrean;
    Stack  riwayat;
    int    pilihan;

    initQueue(antrean);
    initStack(riwayat);

    do {
        tampilMenu();
        if (!(cin >> pilihan)) {
            bersihkanInput();
            pilihan = -1;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (pilihan) {
            case 1: {
                int id, qty;
                double harga;
                string nama, menu;
                cout << "Order ID       : "; cin >> id; bersihkanInput();
                cout << "Nama pelanggan : "; getline(cin, nama);
                cout << "Nama menu      : "; getline(cin, menu);
                cout << "Quantity       : "; cin >> qty;
                cout << "Harga satuan   : "; cin >> harga; bersihkanInput();
                if (tambahPesanan(head, id, nama, menu, qty, harga))
                    cout << "Pesanan berhasil ditambahkan.\n";
                else
                    cout << "Gagal menambahkan pesanan.\n";
                break;
            }
            case 2:
                tampilSemuaPesanan(head);
                break;
            case 3: {
                int id, qty;
                double harga;
                string menu;
                cout << "Order ID yang diubah : "; cin >> id; bersihkanInput();
                cout << "Menu baru            : "; getline(cin, menu);
                cout << "Quantity baru        : "; cin >> qty;
                cout << "Harga satuan baru    : "; cin >> harga; bersihkanInput();
                if (ubahPesanan(head, id, menu, qty, harga))
                    cout << "Pesanan berhasil diubah.\n";
                else
                    cout << "Gagal mengubah (ID tidak ada atau bukan PENDING).\n";
                break;
            }
            case 4: {
                int id;
                cout << "Order ID yang dihapus: "; cin >> id; bersihkanInput();
                if (hapusPesanan(head, id))
                    cout << "Pesanan berhasil dihapus.\n";
                else
                    cout << "Gagal menghapus (ID tidak ada atau bukan PENDING).\n";
                break;
            }
            case 5: {
                int id;
                cout << "Order ID: "; cin >> id; bersihkanInput();
                Order* p = cariPesananById(head, id);
                if (p != NULL)
                    cout << "Ditemukan: " << p->customerName << " memesan "
                         << p->menuName << " x" << p->quantity
                         << " (" << p->status << ")\n";
                else
                    cout << "Pesanan tidak ditemukan.\n";
                break;
            }
            case 6: {
                int id;
                cout << "Order ID yang masuk antrean: "; cin >> id; bersihkanInput();
                Order* p = cariPesananById(head, id);
                if (p == NULL)
                    cout << "Pesanan tidak ditemukan.\n";
                else if (p->status != STATUS_PENDING)
                    cout << "Hanya pesanan PENDING yang bisa masuk antrean.\n";
                else if (enqueue(antrean, *p))
                    cout << "Pesanan masuk antrean.\n";
                else
                    cout << "Gagal memasukkan ke antrean.\n";
                break;
            }
            case 7: {
                Order hasil;
                if (dequeue(antrean, hasil)) {
                    hasil.status = STATUS_DONE;
                    Order* asli = cariPesananById(head, hasil.orderId);
                    if (asli != NULL) asli->status = STATUS_DONE;
                    push(riwayat, hasil);
                    cout << "Pesanan " << hasil.orderId << " selesai diproses.\n";
                } else {
                    cout << "Antrean kosong.\n";
                }
                break;
            }
            case 8:
                tampilAntrean(antrean);
                break;
            case 9:
                tampilRiwayat(riwayat);
                break;
            case 10:
                if (batalkanPenyelesaianTerakhir(riwayat, antrean, head))
                    cout << "Penyelesaian terakhir dibatalkan.\n";
                else
                    cout << "Tidak ada riwayat untuk dibatalkan.\n";
                break;
            case 11:
                bubbleSortByNama(head);
                tampilSemuaPesanan(head);
                break;
            case 12:
                selectionSortByTotal(head);
                tampilSemuaPesanan(head);
                break;
            case 13:
                cout << "Total pendapatan: " << hitungTotalPendapatan(head) << endl;
                break;
            case 14:
                cout << "Jumlah pesanan selesai: " << hitungJumlahSelesai(head) << endl;
                break;
            case 0:
                cout << "Terima kasih.\n";
                break;
            default:
                cout << "Menu tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}