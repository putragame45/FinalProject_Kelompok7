#include <stdio.h>
#include <string.h>
#include "order.h"

/* ============================================================
   main.c - kerangka menu utama (dikerjakan Anggota 1)
   Bagian "TODO" diisi setelah fungsi tiap anggota selesai.
   ============================================================ */

void tampilMenu(void) {
    printf("\n===== RESTAURANT ORDER MANAGEMENT SYSTEM =====\n");
    printf(" 1. Tambah pesanan baru\n");
    printf(" 2. Tampilkan seluruh pesanan\n");
    printf(" 3. Ubah pesanan (PENDING)\n");
    printf(" 4. Hapus pesanan (PENDING)\n");
    printf(" 5. Cari pesanan berdasarkan ID\n");
    printf(" 6. Masukkan pesanan ke antrean\n");
    printf(" 7. Proses pesanan berikutnya\n");
    printf(" 8. Tampilkan antrean pesanan\n");
    printf(" 9. Tampilkan riwayat penyelesaian\n");
    printf("10. Batalkan penyelesaian terakhir\n");
    printf("11. Urutkan berdasarkan nama pelanggan\n");
    printf("12. Urutkan berdasarkan total harga\n");
    printf("13. Hitung total pendapatan\n");
    printf("14. Hitung jumlah pesanan selesai\n");
    printf(" 0. Keluar\n");
    printf("Pilih menu: ");
}

int main(void) {
    Order *head = NULL;   /* Linked List semua pesanan */
    Queue antrean;        /* antrean pengerjaan */
    Stack riwayat;        /* riwayat penyelesaian */
    int pilihan;

    initQueue(&antrean);
    initStack(&riwayat);

    do {
        tampilMenu();
        if (scanf("%d", &pilihan) != 1) {
            while (getchar() != '\n');   /* buang input yang salah */
            pilihan = -1;
        }

        switch (pilihan) {
            case 1:  /* TODO: input data, panggil tambahPesanan */ break;
            case 2:  tampilSemuaPesanan(head); break;
            case 3:  /* TODO: input ID dan data baru, panggil ubahPesanan */ break;
            case 4:  /* TODO: input ID, panggil hapusPesanan */ break;
            case 5:  /* TODO: input ID, panggil cariPesananById */ break;
            case 6:  /* TODO: panggil enqueue */ break;
            case 7:  /* TODO: panggil dequeue, ubah status, push ke riwayat */ break;
            case 8:  tampilAntrean(&antrean); break;
            case 9:  tampilRiwayat(&riwayat); break;
            case 10: /* TODO: panggil batalkanPenyelesaianTerakhir */ break;
            case 11: bubbleSortByNama(head); tampilSemuaPesanan(head); break;
            case 12: selectionSortByTotal(head); tampilSemuaPesanan(head); break;
            case 13: printf("Total pendapatan: %.2f\n", hitungTotalPendapatan(head)); break;
            case 14: printf("Jumlah pesanan selesai: %d\n", hitungJumlahSelesai(head)); break;
            case 0:  printf("Terima kasih.\n"); break;
            default: printf("Menu tidak valid.\n");
        }
    } while (pilihan != 0);

    /* TODO: free semua node (linked list, queue, stack) sebelum keluar */
    return 0;
}
