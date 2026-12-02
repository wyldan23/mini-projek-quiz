// Mini Project Week 13 - Pelacak Peminjaman Buku Perpustakaan Sekolah
// Teknik: struct/class, vector, fungsi, percabangan (switch), perulangan (do-while),
//         validasi input, dan manipulasi string.

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MAKS_PINJAM = 2;

// ---------------------------------------------------------------
// Struktur data
// ---------------------------------------------------------------
struct Buku {
    int noID;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;  // true = available, false = dipinjam
};

struct Siswa {
    string nomor;
    vector<int> pinjaman;  // daftar noID buku yang sedang dipinjam
};

// ---------------------------------------------------------------
// Fungsi bantu
// ---------------------------------------------------------------
Buku* cariBuku(vector<Buku>& daftar, int id) {
    for (auto& b : daftar) {
        if (b.noID == id) return &b;
    }
    return nullptr;
}

// Mengubah input ("02", "2") menjadi angka. Mengembalikan false jika bukan angka.
bool parseID(const string& s, int& hasil) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    hasil = stoi(s);
    return true;
}

string formatID(int id) {
    string s = to_string(id);
    return (s.size() < 2) ? "0" + s : s;
}

// ---------------------------------------------------------------
// Tampilan
// ---------------------------------------------------------------
void tampilMenu() {
    cout << "Pilihan menu:\n"
         << "   1. Lihat tabel ('T')\n"
         << "   2. Lihat pinjaman saya ('S')\n"
         << "   3. Pinjam buku ('P')\n"
         << "   4. Kembalikan buku ('K')\n"
         << "   5. Keluar ('L')\n";
}

void tampilTabel(const vector<Buku>& daftar) {
    cout << "ID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA\n";
    cout << "-----------------------------------------------\n";
    for (const auto& b : daftar) {
        cout << formatID(b.noID) << " | " << b.judul << " | " << b.pengarang
             << " | " << b.penerbit << " | " << (b.tersedia ? 1 : 0) << "\n";
    }
    cout << "\n";
}

void tampilPinjaman(const Siswa& s) {
    if (s.pinjaman.empty()) {
        cout << "Nomor siswa " << s.nomor << " tidak sedang meminjam buku\n";
        return;
    }
    cout << "Nomor siswa " << s.nomor << " sedang meminjam buku ";
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        cout << formatID(s.pinjaman[i]);   
        if (i + 1 < s.pinjaman.size()) cout << ", ";
    }
    cout << "\n";
}

// ---------------------------------------------------------------
// Fitur utama
// ---------------------------------------------------------------
void pinjamBuku(vector<Buku>& daftar, Siswa& s) {
    // Cek kuota dulu (skenario 4)
    if (static_cast<int>(s.pinjaman.size()) >= MAKS_PINJAM) {
        cout << "Anda sudah meminjam " << MAKS_PINJAM
             << " buku, tidak bisa meminjam lagi\n";
        return;
    }

    string input;
    cout << "Tulis ID buku yang akan dipinjam:\nYour input: ";
    getline(cin, input);

    int id;
    Buku* b = parseID(input, id) ? cariBuku(daftar, id) : nullptr;

    if (b == nullptr) {
        cout << "Mohon maaf buku " << input << " tidak ada di dalam daftar\n";
        return;
    }
    if (!b->tersedia) {
        cout << "Mohon maaf buku sedang dipinjam.\n";
        return;
    }

    b->tersedia = false;
    s.pinjaman.push_back(id);
    cout << "Siswa " << s.nomor << " telah berhasil meminjam buku "
         << formatID(id) << "\n";
}

void kembalikanBuku(vector<Buku>& daftar, Siswa& s) {
    string input;
    cout << "Tulis ID buku yang akan dikembalikan:\nYour input: ";
    getline(cin, input);

    int id;
    Buku* b = parseID(input, id) ? cariBuku(daftar, id) : nullptr;

    if (b == nullptr) {
        cout << "Mohon maaf buku " << input << " tidak ada di dalam daftar\n";
        return;
    }

    auto it = find(s.pinjaman.begin(), s.pinjaman.end(), id);
    if (it == s.pinjaman.end()) {
        cout << "Buku " << formatID(id) << " tidak sedang Anda pinjam\n";
        return;
    }

    b->tersedia = true;
    s.pinjaman.erase(it);
    cout << "Siswa " << s.nomor << " telah berhasil mengembalikan buku "
         << formatID(id) << "\n";
}

// ---------------------------------------------------------------
// Program utama
// ---------------------------------------------------------------
int main() {
    // Data awal (sesuai skenario di PDF)
    vector<Buku> daftarBuku = {
        {1, "judul1", "pengarang1", "penerbit1", true},
        {2, "judul2", "pengarang2", "penerbit2", false},
        {3, "judul3", "pengarang3", "penerbit3", false},
        {4, "judul4", "pengarang4", "penerbit4", false},
    };

    // Siswa 007 sedang meminjam buku 02 dan 04
    Siswa siswa{"007", {2, 4}};

    cout << "Selamat datang di perpustakaan sekolah!\n";

    bool jalan = true;
    while (jalan) {
        tampilMenu();
        cout << "Your input: ";

        string input;
        if (!getline(cin, input)) break;  // EOF
        cout << "\n";

        char pilihan = input.size() == 1
                           ? static_cast<char>(toupper(static_cast<unsigned char>(input[0])))
                           : '?';

        switch (pilihan) {
            case 'T': tampilTabel(daftarBuku); break;
            case 'S': tampilPinjaman(siswa); cout << "\n"; break;
            case 'P': pinjamBuku(daftarBuku, siswa); cout << "\n"; break;
            case 'K': kembalikanBuku(daftarBuku, siswa); cout << "\n"; break;
            case 'L':
                cout << "Program ditutup\n\nTerima kasih\n";
                jalan = false;
                break;
            default:
                cout << "Input tidak ada di pilihan menu\n\n";
        }
    }
    return 0;
}