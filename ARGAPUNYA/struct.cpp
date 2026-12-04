#include <iostream>
#include <string>
using namespace std;

struct Mhs{
    string nama;
    int nrp;
    int umur;
};

int main(){
    int n = 3;
    Mhs mahasiswa[n];
    for(int i = 0; i< n; i++){
        cout << "==Mahasiswa ke- " << i+1 << "==" << endl;
        cout << "Nama: ";
        cin >> mahasiswa[i].nama;
        cout << "NRP: ";
        cin >> mahasiswa[i].nrp;
        cout << "Umur: ";
        cin >> mahasiswa[i].umur;
    }

    cout << "DAFTAR MAHASISWA" << endl;
    for(int i=0; i<n;i++){
        cout << "==Mahasiswa ke- " << i+1 << "==" << endl;
        cout << "Nama: " << mahasiswa[i].nama << endl;
        cout << "NRP: " << mahasiswa[i].nrp << endl;
        cout << "Umur: "<< mahasiswa[i].umur << endl;
        cout << "==============" << endl;
    }
    return 0;
}




