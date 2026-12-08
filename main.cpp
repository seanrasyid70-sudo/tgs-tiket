#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

// Data rute dan harga tiket
struct Rute {
    string nama;
    int harga;
};

// Data pesanan yang sudah dibuat
struct Pesanan {
    string tujuan;
    int jumlah;
    long long total;
};

Rute rute[3] = {
    {"Surabaya", 35000},
    {"Pasuruan", 20000},
    {"Jombang", 25000}
};

Pesanan riwayat[100];
int banyakPesanan = 0;

// Mengubah angka menjadi format Rupiah
string formatRupiah(long long angka) {
    string angkaTeks = to_string(angka);
    string hasil = "";
    int posisi = 0;

    for (int i = angkaTeks.length() - 1; i >= 0; i--) {
        hasil = angkaTeks[i] + hasil;
        posisi++;

        if (posisi % 3 == 0 && i > 0) {
            hasil = "." + hasil;
        }
    }

    return "Rp" + hasil;
}

// Meminta input angka dan mengecek apakah nilainya sesuai
int inputAngka(string pesan, int minimum, int maksimum) {
    string teks;
    int angka;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        stringstream cek(teks);
        char karakterTambahan;

        if (teks.empty() || !(cek >> angka) || (cek >> karakterTambahan)) {
            cout << "Input harus berupa angka. Coba lagi.\n";
        } else if (angka < minimum || angka > maksimum) {
            cout << "Masukkan angka dari " << minimum
                 << " sampai " << maksimum << ".\n";
        } else {
            return angka;
        }
    }
}

// Menampilkan pilihan tujuan bus
void tampilkanRute() {
    cout << "\n--- DAFTAR RUTE BUS ---\n";

    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". Malang - " << rute[i].nama
             << " (" << formatRupiah(rute[i].harga) << ")\n";
    }
}

// Mengambil harga sesuai pilihan rute
int ambilTarif(int pilihan) {
    return rute[pilihan - 1].harga;
}

// Menghitung total harga tiket
long long hitungTotal(int tarif, int jumlah) {
    return static_cast<long long>(tarif) * jumlah;
}

// Menjalankan proses pemesanan
void pesanTiket() {
    if (banyakPesanan == 100) {
        cout << "\nData pesanan sudah penuh.\n";
        return;
    }

    tampilkanRute();

    int pilihan = inputAngka("Pilih rute (1-3): ", 1, 3);
    int jumlah = inputAngka("Jumlah penumpang (1-40): ", 1, 40);

    int tarif = ambilTarif(pilihan);
    long long total = hitungTotal(tarif, jumlah);

    // Menyimpan pesanan ke dalam array
    riwayat[banyakPesanan].tujuan = rute[pilihan - 1].nama;
    riwayat[banyakPesanan].jumlah = jumlah;
    riwayat[banyakPesanan].total = total;
    banyakPesanan++;

    cout << "\n--- RINGKASAN PESANAN ---\n";
    cout << "Tujuan             : Malang - " << rute[pilihan - 1].nama << '\n';
    cout << "Harga per tiket    : " << formatRupiah(tarif) << '\n';
    cout << "Jumlah penumpang   : " << jumlah << " orang\n";
    cout << "Total pembayaran   : " << formatRupiah(total) << '\n';
    cout << "Pesanan berhasil dibuat.\n";
}

// Menampilkan pesanan yang sudah tersimpan
void tampilkanRekap() {
    cout << "\n--- REKAP PESANAN ---\n";

    if (banyakPesanan == 0) {
        cout << "Belum ada pesanan.\n";
        return;
    }

    long long pendapatan = 0;
    int semuaPenumpang = 0;

    cout << left << setw(5) << "No"
         << setw(18) << "Tujuan"
         << setw(12) << "Penumpang"
         << "Total\n";

    for (int i = 0; i < banyakPesanan; i++) {
        cout << left << setw(5) << i + 1
             << setw(18) << riwayat[i].tujuan
             << setw(12) << riwayat[i].jumlah
             << formatRupiah(riwayat[i].total) << '\n';

        pendapatan += riwayat[i].total;
        semuaPenumpang += riwayat[i].jumlah;
    }

    cout << "-------------------------------------------\n";
    cout << "Jumlah pesanan : " << banyakPesanan << '\n';
    cout << "Total penumpang: " << semuaPenumpang << " orang\n";
    cout << "Pendapatan     : " << formatRupiah(pendapatan) << '\n';
}

// Menghitung jumlah tiket yang bisa dibeli dengan anggaran tertentu
void cekAnggaran() {
    tampilkanRute();

    int pilihan = inputAngka("Pilih rute (1-3): ", 1, 3);
    string teks;
    long long anggaran;

    while (true) {
        cout << "Masukkan anggaran (Rupiah): ";
        getline(cin, teks);

        stringstream cek(teks);
        char karakterTambahan;

        if (teks.empty() || !(cek >> anggaran) ||
            (cek >> karakterTambahan) || anggaran < 0) {
            cout << "Anggaran tidak valid. Masukkan angka 0 atau lebih.\n";
        } else {
            break;
        }
    }

    int tarif = ambilTarif(pilihan);
    long long maksimal = anggaran / tarif;
    long long terpakai = maksimal * tarif;
    long long sisa = anggaran - terpakai;

    cout << "\n--- HASIL CEK ANGGARAN ---\n";
    cout << "Tujuan            : Malang - " << rute[pilihan - 1].nama << '\n';
    cout << "Harga per tiket   : " << formatRupiah(tarif) << '\n';
    cout << "Anggaran          : " << formatRupiah(anggaran) << '\n';
    cout << "Maksimal penumpang: " << maksimal << " orang\n";
    cout << "Sisa uang         : " << formatRupiah(sisa) << '\n';
}

// Petunjuk singkat untuk pengguna
void tampilkanPetunjuk() {
    cout << "\n--- PETUNJUK PENGGUNAAN ---\n";
    cout << "1. Pilih menu Pesan Tiket.\n";
    cout << "2. Pilih tujuan bus yang tersedia.\n";
    cout << "3. Masukkan jumlah penumpang, maksimal 40 orang.\n";
    cout << "4. Program akan menghitung total pembayaran.\n";
    cout << "5. Menu Rekap digunakan untuk melihat pesanan.\n";
    cout << "6. Menu Cek Anggaran digunakan untuk menghitung tiket sesuai uang.\n";
}

int main() {
    int menu;

    cout << "====================================\n";
    cout << "       PEMESANAN TIKET BUS\n";
    cout << "          MALANG DAN SEKITARNYA\n";
    cout << "====================================\n";

    do {
        cout << "\n=========== MENU UTAMA ===========\n";
        cout << "1. Pesan Tiket / Book Ticket\n";
        cout << "2. Rekap Pesanan / Order Recap\n";
        cout << "3. Cek Anggaran / Check Budget\n";
        cout << "4. Petunjuk / Help\n";
        cout << "5. Keluar / Exit\n";

        menu = inputAngka("Pilih menu (1-5): ", 1, 5);

        switch (menu) {
            case 1:
                pesanTiket();
                break;
            case 2:
                tampilkanRekap();
                break;
            case 3:
                cekAnggaran();
                break;
            case 4:
                tampilkanPetunjuk();
                break;
            case 5:
                cout << "\nTerima kasih sudah menggunakan program ini.\n";
                break;
        }

    } while (menu != 5);

    return 0;
}
