#include <iostream>
#include <string>
using namespace std;
struct Karyawan {
    string nama;
    int umur;
    Karyawan *next; // menyimpan ALAMAT node berikutnya
};

int main(){
    Karyawan *head = new Karyawan; // membuat node baru
    head->next = nullptr; // menuju ke alamat selanjutnya tapi null karena belum ada node kedua
    
    Karyawan* kedua = new Karyawan;
    head->next = nullptr;

    cout << "===HEAD===" << endl;
    cout << "Nama: ";
    cin >> head->nama;
    cout << "Umur: ";
    cin >> head->umur;

    cout << "===KEDUA===" << endl;
    cout << "Nama: ";
    cin >> kedua->nama;
    cout <<  "Umur: ";
    cin >> kedua->umur;
    

    head->next = kedua; // menyambunkan head ke alamat kedua

    cout << "\n===ISI ALAMAT LINKED LIST===\n";
    Karyawan* curr = head; // pakai variable bantuan yang menyimpan alamat dari head
    while(curr != nullptr){
        cout << "Nama: " << curr->nama << endl;
        cout << "Umur: " << curr->umur << endl;
        curr = curr->next;
    }


    delete head;
    delete kedua;
    head =nullptr;
    kedua = nullptr;
    curr == nullptr;
    return 0;
}



