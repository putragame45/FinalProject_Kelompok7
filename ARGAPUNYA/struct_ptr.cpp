#include <iostream>
#include <string>
using namespace std;

struct Siswa {
    string nama;
    int umur;
    int nilai;
};

int main(){
    int n;
    cout << "Jumlah Siswa: ";
    cin >> n;
    Siswa *pointer = new Siswa[n]; // menyimpan alamat Struct ke variabel pointer

    for(int i=0;i<n;i++){
        cout << "===SISWA KE- " << i+1 << "===" << endl;
        cout << "Nama: ";
        cin >> (pointer +i)->nama; // sama seperti pointer[i].nama hanya saja beda penulisan
        cout << "Umur: ";
        cin >> (pointer+i)->umur;
        cout << "Nilai: ";
        cin >> (pointer+i)->nilai;

    }
    
    for(int i=0;i<n;i++){
        cout << "===TAMPILKAN SISWA KE- " << i+1  << "==="<< endl;
        cout << "Nama: "<< (pointer+i)->nama << endl;
        cout << "Umur: " << (pointer+i)->umur << endl;
        cout << "Nilai: " << (pointer+i)->nilai << endl;
    }
    delete[] pointer; // menghapus memory pointer
    daftar = nullptr; // tidak menunjuk ke alamat manapun
    return 0;
}




