#ifndef ORDER_H
#define ORDER_H

/* ============================================================
   order.h - Restaurant Order Management System
   File ini disepakati BERSAMA. Jangan diubah sendiri-sendiri:
   kalau ada yang perlu diubah, kabari seluruh anggota kelompok.
   ============================================================ */

#define MAX_NAMA   50
#define MAX_MENU   50
#define MAX_STATUS 15

/* Status pesanan (semua anggota wajib memakai konstanta ini) */
#define STATUS_PENDING    "PENDING"
#define STATUS_PROCESSING "PROCESSING"
#define STATUS_DONE       "DONE"
/* TODO: sesuaikan dengan business rules di bagian 3 soal */

/* ---------- STRUCT UTAMA ---------- */
typedef struct Order {
    int    orderId;
    char   customerName[MAX_NAMA];
    char   menuName[MAX_MENU];
    int    quantity;
    double unitPrice;
    double totalPrice;              /* = quantity * unitPrice */
    char   status[MAX_STATUS];
    struct Order *next;             /* untuk Linked List */
} Order;

/* ---------- QUEUE (antrean pengerjaan) ---------- */
typedef struct QueueNode {
    Order data;                     /* salinan data pesanan */
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

/* ---------- STACK (riwayat penyelesaian) ---------- */
typedef struct StackNode {
    Order data;                     /* salinan data pesanan */
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
} Stack;

/* ============================================================
   DEKLARASI FUNGSI (isi di file masing-masing)
   ============================================================ */

/* ----- linkedlist.c (Anggota 1 dan 2) ----- */
/* FR01 */ int    tambahPesanan(Order **head, int orderId, const char *customer,
                                const char *menu, int qty, double unitPrice);
/* FR02 */ void   tampilSemuaPesanan(Order *head);
/* FR03 */ int    ubahPesanan(Order *head, int orderId, const char *newMenu,
                              int newQty, double newUnitPrice);
/* FR04 */ int    hapusPesanan(Order **head, int orderId);
/* FR05 */ Order *cariPesananById(Order *head, int orderId);

/* ----- queue.c (Anggota 3) ----- */
void   initQueue(Queue *q);
int    isQueueEmpty(Queue *q);
/* FR06 */ int  enqueue(Queue *q, Order *order);
/* FR07 */ int  dequeue(Queue *q, Order *hasil);   /* hasil = pesanan yang diproses */
/* FR08 */ void tampilAntrean(Queue *q);

/* ----- stack.c (Anggota 4) ----- */
void   initStack(Stack *s);
int    isStackEmpty(Stack *s);
int    push(Stack *s, Order *order);
int    pop(Stack *s, Order *hasil);
/* FR09 */ void tampilRiwayat(Stack *s);           /* terbaru dahulu */
/* FR10 */ int  batalkanPenyelesaianTerakhir(Stack *s, Queue *q, Order *head);
                                                    /* pop dari stack, enqueue ulang ke antrean,
                                                       dan ubah status di Linked List (head)
                                                       agar tetap sinkron */

/* ----- sorting.c (Anggota 4) ----- */
/* FR11 */ void bubbleSortByNama(Order *head);      /* ascending */
/* FR12 */ void selectionSortByTotal(Order *head);  /* ascending */
/* Catatan: tukar ISI data antar node (jangan tukar pointer next). */

/* ----- rekursi.c (Anggota 2) ----- */
/* FR13 */ double hitungTotalPendapatan(Order *head);  /* hanya status DONE, wajib rekursif */
/* FR14 */ int    hitungJumlahSelesai(Order *head);    /* hanya status DONE, wajib rekursif */

#endif
