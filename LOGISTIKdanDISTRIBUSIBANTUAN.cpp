#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// KONSTANTA & STRUKTUR DATA
const int MAX_BANTUAN = 100;
const int MAX_DISTRIBUSI = 200;

string daftarPosko[5] = {
    "Posko_Utara",
    "Posko_Selatan",
    "Posko_Timur",
    "Posko_Barat",
    "Posko_Pusat"
};

// Struct 1: Data Utama
struct Bantuan {
    string kode;
    string nama;
    string jenis;
    int stok;
    string satuan;
};

// Struct 2: Data Riwayat
struct Distribusi {
    string id;
    string kodeBarang;
    string namaPosko;
    int jmlDiminta;
    int jmlDikirim;
    string status;
    int hari;
};

// DEKLARASI FUNCTION
int inputAngka();
int cariKodeBantuan(Bantuan dataBantuan[], int jmlBantuan, string kode);
void simpanFile(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi);
void bacaFile(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi);

void menuStokBantuan(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi);
void menuPermintaanPosko(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi);
void menuDistribusi(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi);
void menuCariFilter(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi);
void menuLaporanUrutkan(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi);
void menuSimpanBaca(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi);

// PROGRAM UTAMA (MAIN)
int main() {
    Bantuan dataBantuan[MAX_BANTUAN];
    Distribusi dataDistribusi[MAX_DISTRIBUSI];
    int jmlBantuan = 0;
    int jmlDistribusi = 0;

    // Baca data dari file 
    bacaFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);

    int pilihan;
    do {
        cout << "\n============================================\n";
        cout << "\n    SISTEM LOGISTIK & DISTRIBUSI BANTUAN    \n";
        cout << "\n============================================\n";
        cout << "1. Stok Bantuan\n";
        cout << "2. Permintaan Posko\n";
        cout << "3. Distribusi Bantuan\n";
        cout << "4. Cari / Filter Data\n";
        cout << "5. Laporan / Urutkan Data\n";
        cout << "6. Simpan / Baca Data File\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu (0-6): ";
        pilihan = inputAngka();

        if (pilihan < 0 || pilihan > 6) {
            cout << "Error: Pilihan menu tidak valid!\n";
            continue;
        }

        switch (pilihan) {
            case 1: menuStokBantuan(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 2: menuPermintaanPosko(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 3: menuDistribusi(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 4: menuCariFilter(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 5: menuLaporanUrutkan(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 6: menuSimpanBaca(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi); break;
            case 0:simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
                cout << "Data tersimpan. Program selesai.\n";
                break;
        }
    } while (pilihan != 0);
    return 0;
}

// FUNCTION BANTU & VALIDASI
int inputAngka() {
    int angka;
    cin >> angka;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return angka;
}

int cariKodeBantuan(Bantuan dataBantuan[], int jmlBantuan, string kode) {
    for (int i = 0; i < jmlBantuan; i++) {
        if (dataBantuan[i].kode == kode) {
            return i;
        }
    }
    return -1;
}

// FUNCTION BACA & TULIS FILE
void simpanFile(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi) {
    ofstream fileB("bantuan.txt");
    for (int i = 0; i < jmlBantuan; i++) {
        fileB << dataBantuan[i].kode << " "
              << dataBantuan[i].nama << " "
              << dataBantuan[i].jenis << " "
              << dataBantuan[i].stok << " "
              << dataBantuan[i].satuan << endl;
    }
    fileB.close();

    ofstream fileD("distribusi.txt");
    for (int i = 0; i < jmlDistribusi; i++) {
        fileD << dataDistribusi[i].id << " "
              << dataDistribusi[i].kodeBarang << " "
              << dataDistribusi[i].namaPosko << " "
              << dataDistribusi[i].jmlDiminta << " "
              << dataDistribusi[i].jmlDikirim << " "
              << dataDistribusi[i].status << " "
              << dataDistribusi[i].hari << endl;
    }
    fileD.close();
}

void bacaFile(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi) {
    ifstream fileB("bantuan.txt");
    if (fileB.is_open()) {
        jmlBantuan = 0;
        while (fileB >> dataBantuan[jmlBantuan].kode
                     >> dataBantuan[jmlBantuan].nama
                     >> dataBantuan[jmlBantuan].jenis
                     >> dataBantuan[jmlBantuan].stok
                     >> dataBantuan[jmlBantuan].satuan) {
            jmlBantuan++;
        }
        fileB.close();
    } else {
        cout << "[Info] File bantuan.txt belum tersedia. Membuat file data awal...\n";
        dataBantuan[0] = {"B001", "Beras_Premium", "Pangan", 150, "Karung"};
        dataBantuan[1] = {"B002", "Air_Mineral", "Minuman", 8, "Dus"};
        dataBantuan[2] = {"B003", "Selimut_Tebal", "Sandang", 45, "Buah"};
        dataBantuan[3] = {"B004", "Obat_P3K", "Kesehatan", 6, "Paket"};
        dataBantuan[4] = {"B005", "Tenda_Darurat", "Logistik", 12, "Unit"};
        jmlBantuan = 5;
    }

    ifstream fileD("distribusi.txt");
    if (fileD.is_open()) {
        jmlDistribusi = 0;
        while (fileD >> dataDistribusi[jmlDistribusi].id
                     >> dataDistribusi[jmlDistribusi].kodeBarang
                     >> dataDistribusi[jmlDistribusi].namaPosko
                     >> dataDistribusi[jmlDistribusi].jmlDiminta
                     >> dataDistribusi[jmlDistribusi].jmlDikirim
                     >> dataDistribusi[jmlDistribusi].status
                     >> dataDistribusi[jmlDistribusi].hari) {
            jmlDistribusi++;
        }
        fileD.close();
    } else {
        cout << "[Info] File distribusi.txt belum tersedia. Membuat file riwayat awal...\n";
        dataDistribusi[0] = {"DST-1", "B001", "Posko_Utara", 100, 100, "Terpenuhi", 1};
        dataDistribusi[1] = {"DST-2", "B002", "Posko_Selatan", 20, 12, "Sebagian", 2};
        dataDistribusi[2] = {"DST-3", "B003", "Posko_Timur", 30, 0, "Menunggu", 3};
        jmlDistribusi = 3;
    }

    simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
}

// MENU 1: STOK BANTUAN 
void menuStokBantuan(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi) {
    int pilih;
    do {
        cout << "\n--- MENU 1: STOK BANTUAN ---\n";
        cout << "1. Tambah Bantuan Baru\n";
        cout << "2. Tambah Stok Barang Saja\n";
        cout << "3. Tampilkan Semua Stok\n";
        cout << "4. Ubah Data Bantuan\n";
        cout << "5. Hapus Data Bantuan\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih (0-5): ";
        pilih = inputAngka();

        if (pilih == 1) {
            if (jmlBantuan >= MAX_BANTUAN) {
                cout << "Error: Kapasitas array penuh!\n";
                continue;
            }
            string kode, nama, jenis, satuan;
            int stok;
            cout << "Catatan: Gunakan tanda '_' pengganti spasi (contoh: Beras_Merah)\n";
            cout << "Kode Bantuan : "; cin >> kode;
            if (cariKodeBantuan(dataBantuan, jmlBantuan, kode) != -1) {
                cout << "Error: Kode sudah ada!\n";
                continue;
            }
            cout << "Nama Bantuan : "; cin >> nama;
            cout << "Jenis        : "; cin >> jenis;
            cout << "Stok Awal    : "; stok = inputAngka();
            if (stok < 0) {
                cout << "Error: Stok tidak valid!\n";
                continue;
            }
            cout << "Satuan       : "; cin >> satuan;

            dataBantuan[jmlBantuan] = {kode, nama, jenis, stok, satuan};
            jmlBantuan++;
            simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
            cout << "Bantuan baru berhasil ditambahkan dan disimpan ke file.\n";

        } else if (pilih == 2) {
            string kode;
            cout << "Masukkan Kode Barang yang akan ditambah stoknya: "; cin >> kode;
            int idx = cariKodeBantuan(dataBantuan, jmlBantuan, kode);
            if (idx == -1) {
                cout << "Error: Kode barang tidak ditemukan!\n";
                continue;
            }
            cout << "Barang: " << dataBantuan[idx].nama
                 << " | Stok saat ini: " << dataBantuan[idx].stok << " " << dataBantuan[idx].satuan << endl;
            cout << "Masukkan Jumlah Tambahan Stok: ";
            int tambahStok = inputAngka();
            if (tambahStok <= 0) {
                cout << "Error: Jumlah tambahan stok harus lebih dari 0!\n";
                continue;
            }
            dataBantuan[idx].stok += tambahStok;
            simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
            cout << "Stok berhasil ditambah! Total stok " << dataBantuan[idx].nama
                 << " sekarang: " << dataBantuan[idx].stok << " " << dataBantuan[idx].satuan << endl;

        } else if (pilih == 3) {
            if (jmlBantuan == 0) {
                cout << "Data bantuan masih kosong.\n";
                continue;
            }
            cout << "\n-------------------------------------------------------------\n";
            cout << left << setw(8) << "Kode" << setw(20) << "Nama" << setw(13) << "Jenis"
                 << setw(8) << "Stok" << setw(10) << "Satuan" << endl;
            cout << "-------------------------------------------------------------\n";
            for (int i = 0; i < jmlBantuan; i++) {
                cout << left << setw(8) << dataBantuan[i].kode
                     << setw(20) << dataBantuan[i].nama
                     << setw(13) << dataBantuan[i].jenis
                     << setw(8) << dataBantuan[i].stok
                     << setw(10) << dataBantuan[i].satuan << endl;
            }

        } else if (pilih == 4) {
            string kode;
            cout << "Masukkan Kode Bantuan yang diubah: "; cin >> kode;
            int idx = cariKodeBantuan(dataBantuan, jmlBantuan, kode);
            if (idx == -1) {
                cout << "Error: Kode tidak ditemukan!\n";
            } else {
                cout << "Nama Baru   : "; cin >> dataBantuan[idx].nama;
                cout << "Jenis Baru  : "; cin >> dataBantuan[idx].jenis;
                cout << "Stok Baru   : "; int stokBaru = inputAngka();
                if (stokBaru < 0) {
                    cout << "Error: Stok tidak valid!\n";
                    continue;
                }
                dataBantuan[idx].stok = stokBaru;
                cout << "Satuan Baru : "; cin >> dataBantuan[idx].satuan;
                simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
                cout << "Data berhasil diubah dan disimpan ke file.\n";
            }

        } else if (pilih == 5) {
            string kode;
            cout << "Masukkan Kode Bantuan yang dihapus: "; cin >> kode;
            int idx = cariKodeBantuan(dataBantuan, jmlBantuan, kode);
            if (idx == -1) {
                cout << "Error: Kode tidak ditemukan!\n";
            } else {
                for (int i = idx; i < jmlBantuan - 1; i++) {
                    dataBantuan[i] = dataBantuan[i + 1];
                }
                jmlBantuan--;
                simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
                cout << "Data berhasil dihapus dan disimpan ke file.\n";
            }

        } else if (pilih != 0) {
            cout << "Error: Pilihan sub-menu tidak valid!\n";
        }
    } while (pilih != 0);
}

// MENU 2: PERMINTAAN POSKO
void menuPermintaanPosko(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi) {
    cout << "\n--- MENU 2: PERMINTAAN POSKO ---\n";
    if (jmlDistribusi >= MAX_DISTRIBUSI) {
        cout << "Error: Kapasitas riwayat penuh!\n";
        return;
    }

    for (int i = 0; i < 5; i++) {
        cout << (i + 1) << ". " << daftarPosko[i] << endl;
    }
    cout << "Pilih Nomor Posko (1-5): ";
    int noPosko = inputAngka();
    if (noPosko < 1 || noPosko > 5) {
        cout << "Error: Nomor posko harus 1-5!\n";
        return;
    }

    string kodeBarang;
    cout << "Masukkan Kode Barang: "; cin >> kodeBarang;
    if (cariKodeBantuan(dataBantuan, jmlBantuan, kodeBarang) == -1) {
        cout << "Error: Kode barang tidak ditemukan!\n";
        return;
    }

    cout << "Jumlah Diminta: "; int diminta = inputAngka();
    cout << "Hari ke-      : "; int hari = inputAngka();
    if (diminta <= 0 || hari <= 0) {
        cout << "Error: Jumlah dan hari harus > 0!\n";
        return;
    }

    string idBaru = "DST-" + to_string(jmlDistribusi + 1);
    dataDistribusi[jmlDistribusi] = {idBaru, kodeBarang, daftarPosko[noPosko - 1], diminta, 0, "Menunggu", hari};
    jmlDistribusi++;

    simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
    cout << "Permintaan tercatat dengan ID: " << idBaru << endl;
}
// MENU 3: DISTRIBUSI BANTUAN
void menuDistribusi(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi) {
    cout << "\n--- MENU 3: DISTRIBUSI BANTUAN ---\n";
    bool adaAktif = false;
    for (int i = 0; i < jmlDistribusi; i++) {
        if (dataDistribusi[i].status != "Terpenuhi") {
            cout << dataDistribusi[i].id << " | " << dataDistribusi[i].namaPosko
                 << " | Kode: " << dataDistribusi[i].kodeBarang
                 << " | Terkirim: " << dataDistribusi[i].jmlDikirim << "/" << dataDistribusi[i].jmlDiminta
                 << " | Status: " << dataDistribusi[i].status << endl;
            adaAktif = true;
        }
    }

    if (!adaAktif) {
        cout << "Semua permintaan posko sudah terpenuhi.\n";
        return;
    }

    string idCari;
    cout << "\nMasukkan ID Distribusi yang diproses: "; cin >> idCari;

    int idxDist = -1;
    for (int i = 0; i < jmlDistribusi; i++) {
        if (dataDistribusi[i].id == idCari) {
            idxDist = i;
            break;
        }
    }

    if (idxDist == -1 || dataDistribusi[idxDist].status == "Terpenuhi") {
        cout << "Error: ID tidak valid atau sudah terpenuhi!\n";
        return;
    }

    int idxBarang = cariKodeBantuan(dataBantuan, jmlBantuan, dataDistribusi[idxDist].kodeBarang);
    if (idxBarang == -1 || dataBantuan[idxBarang].stok <= 0) {
        cout << "Error: Stok barang kosong (0)!\n";
        return;
    }

    int sisa = dataDistribusi[idxDist].jmlDiminta - dataDistribusi[idxDist].jmlDikirim;
    int kirim = (dataBantuan[idxBarang].stok < sisa) ? dataBantuan[idxBarang].stok : sisa;

    dataBantuan[idxBarang].stok -= kirim;
    dataDistribusi[idxDist].jmlDikirim += kirim;

    // Aturan hitung berlapis: status berdasarkan jumlah dikirim vs diminta
    if (dataDistribusi[idxDist].jmlDikirim == 0) {
        dataDistribusi[idxDist].status = "Menunggu";
    } else if (dataDistribusi[idxDist].jmlDikirim < dataDistribusi[idxDist].jmlDiminta) {
        dataDistribusi[idxDist].status = "Sebagian";
    } else {
        dataDistribusi[idxDist].status = "Terpenuhi";
    }

    simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
    cout << "Berhasil mengirim " << kirim << " unit. Status sekarang: " << dataDistribusi[idxDist].status << endl;
}

// MENU 4: CARI & FILTER
void menuCariFilter(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi) {
    int pilih;
    do {
        cout << "\n--- MENU 4: CARI & FILTER ---\n";
        cout << "1. Cari Bantuan (Kode/Nama)\n";
        cout << "2. Filter Status Distribusi (Terpenuhi / Sebagian / Menunggu)\n";
        cout << "3. Filter Jenis Bantuan\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih (0-3): ";
        pilih = inputAngka();

        if (pilih == 1) {
            string cari;
            bool ketemu = false;
            cout << "Masukkan Kode atau Nama Bantuan: "; cin >> cari;
            for (int i = 0; i < jmlBantuan; i++) {
                if (dataBantuan[i].kode == cari || dataBantuan[i].nama == cari) {
                    cout << dataBantuan[i].kode << " - " << dataBantuan[i].nama
                         << " | Stok: " << dataBantuan[i].stok << " " << dataBantuan[i].satuan << endl;
                    ketemu = true;
                }
            }
            if (!ketemu) cout << "Data bantuan tidak ditemukan.\n";

        } else if (pilih == 2) {
            // Menampilkan seluruh status distribusi sekaligus (Terpenuhi, Sebagian, Menunggu)
            string daftarStatus[3] = {"Terpenuhi", "Sebagian", "Menunggu"};
            cout << "\n=== FILTER STATUS DISTRIBUSI (SEKALIGUS) ===\n";

            for (int s = 0; s < 3; s++) {
                cout << "\n[ STATUS: " << daftarStatus[s] << " ]\n";
                bool ada = false;
                for (int i = 0; i < jmlDistribusi; i++) {
                    if (dataDistribusi[i].status == daftarStatus[s]) {
                        cout << "- " << dataDistribusi[i].id << " | " << dataDistribusi[i].namaPosko
                             << " | Kode: " << dataDistribusi[i].kodeBarang
                             << " | Terkirim: " << dataDistribusi[i].jmlDikirim << "/" << dataDistribusi[i].jmlDiminta
                             << " | Hari ke-" << dataDistribusi[i].hari << endl;
                        ada = true;
                    }
                }
                if (!ada) {
                    cout << "- Tidak ada data berstatus " << daftarStatus[s] << ".\n";
                }
            }

        } else if (pilih == 3) {
            string jenis;
            bool ketemu = false;
            cout << "Masukkan Jenis Bantuan (Pangan/Minuman/Sandang/Kesehatan/Logistik): "; cin >> jenis;
            for (int i = 0; i < jmlBantuan; i++) {
                if (dataBantuan[i].jenis == jenis) {
                    cout << dataBantuan[i].kode << " - " << dataBantuan[i].nama
                         << " | Stok: " << dataBantuan[i].stok << " " << dataBantuan[i].satuan << endl;
                    ketemu = true;
                }
            }
            if (!ketemu) cout << "Tidak ada bantuan dengan jenis tersebut.\n";

        } else if (pilih != 0) {
            cout << "Error: Pilihan sub-menu tidak valid!\n";
        }
    } while (pilih != 0);
}

// MENU 5: LAPORAN & URUTKAN
void menuLaporanUrutkan(Bantuan dataBantuan[], int jmlBantuan, Distribusi dataDistribusi[], int jmlDistribusi) {
    int pilih;
    do {
        cout << "\n--- MENU 5: LAPORAN & URUTKAN ---\n";
        cout << "1. Urut Stok Bantuan (Bubble Sort)\n";
        cout << "2. Laporan Total & Rincian Distribusi per Posko\n";
        cout << "3. Laporan Permintaan Belum Terpenuhi\n";
        cout << "4. Laporan Stok Kritis (<= 10)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih (0-4): ";
        pilih = inputAngka();

        if (pilih == 1) {
            Bantuan temp[MAX_BANTUAN];
            for (int i = 0; i < jmlBantuan; i++) temp[i] = dataBantuan[i];

            // Bubble Sort Manual (Menaik)
            for (int i = 0; i < jmlBantuan - 1; i++) {
                for (int j = 0; j < jmlBantuan - i - 1; j++) {
                    if (temp[j].stok > temp[j + 1].stok) {
                        Bantuan tukar = temp[j];
                        temp[j] = temp[j + 1];
                        temp[j + 1] = tukar;
                    }
                }
            }
            for (int i = 0; i < jmlBantuan; i++) {
                cout << temp[i].kode << " | " << temp[i].nama
                     << " | Stok: " << temp[i].stok << " " << temp[i].satuan << endl;
            }

        } else if (pilih == 2) {
            cout << "\n=== LAPORAN TOTAL & RINCIAN DISTRIBUSI PER POSKO ===\n";
            for (int p = 0; p < 5; p++) {
                int total = 0;
                for (int d = 0; d < jmlDistribusi; d++) {
                    if (dataDistribusi[d].namaPosko == daftarPosko[p]) {
                        total += dataDistribusi[d].jmlDikirim;
                    }
                }
                cout << "\n" << daftarPosko[p] << " : Total Terkirim = " << total << " unit\n";

                if (total == 0) {
                    cout << "   (Belum ada bantuan yang dikirim ke posko ini)\n";
                } else {
                    cout << "   Rincian barang terkirim:\n";
                    // Rincian berdasarkan daftar barang bantuan
                    for (int b = 0; b < jmlBantuan; b++) {
                        int subtotalBarang = 0;
                        for (int d = 0; d < jmlDistribusi; d++) {
                            if (dataDistribusi[d].namaPosko == daftarPosko[p] &&
                                dataDistribusi[d].kodeBarang == dataBantuan[b].kode) {
                                subtotalBarang += dataDistribusi[d].jmlDikirim;
                            }
                        }
                        if (subtotalBarang > 0) {
                            cout << "   - " << subtotalBarang << " " << dataBantuan[b].satuan
                                 << " " << dataBantuan[b].nama << endl;
                        }
                    }
                    // Cadangan jika ada kode barang di riwayat yang sudah dihapus dari master bantuan
                    for (int d = 0; d < jmlDistribusi; d++) {
                        if (dataDistribusi[d].namaPosko == daftarPosko[p] &&
                            dataDistribusi[d].jmlDikirim > 0 &&
                            cariKodeBantuan(dataBantuan, jmlBantuan, dataDistribusi[d].kodeBarang) == -1) {
                            cout << "   - " << dataDistribusi[d].jmlDikirim << " unit ("
                                 << dataDistribusi[d].kodeBarang << ")\n";
                        }
                    }
                }
            }

        } else if (pilih == 3) {
            Distribusi belum[MAX_DISTRIBUSI];
            int nBelum = 0;
            for (int i = 0; i < jmlDistribusi; i++) {
                if (dataDistribusi[i].status != "Terpenuhi") {
                    belum[nBelum++] = dataDistribusi[i];
                }
            }

            if (nBelum == 0) {
                cout << "Tidak ada yang belum Terpenuhi.\n";
            } else {
                // Bubble Sort berdasarkan sisa kekurangan terbesar
                for (int i = 0; i < nBelum - 1; i++) {
                    for (int j = 0; j < nBelum - i - 1; j++) {
                        int kurang1 = belum[j].jmlDiminta - belum[j].jmlDikirim;
                        int kurang2 = belum[j + 1].jmlDiminta - belum[j + 1].jmlDikirim;
                        if (kurang1 < kurang2) {
                            Distribusi tukar = belum[j];
                            belum[j] = belum[j + 1];
                            belum[j + 1] = tukar;
                        }
                    }
                }
                for (int i = 0; i < nBelum; i++) {
                    int sisa = belum[i].jmlDiminta - belum[i].jmlDikirim;
                    cout << belum[i].id << " | " << belum[i].namaPosko
                         << " | Kurang: " << sisa << " | Status: " << belum[i].status << endl;
                }
            }

        } else if (pilih == 4) {
            bool adaKritis = false;
            for (int i = 0; i < jmlBantuan; i++) {
                if (dataBantuan[i].stok <= 10) {
                    cout << "[KRITIS] " << dataBantuan[i].kode << " - " << dataBantuan[i].nama
                         << " (Sisa: " << dataBantuan[i].stok << " " << dataBantuan[i].satuan << ")\n";
                    adaKritis = true;
                }
            }
            if (!adaKritis) {
                cout << "Semua stok bantuan dalam kondisi aman (> 10).\n";
            }

        } else if (pilih != 0) {
            cout << "Error: Pilihan sub-menu tidak valid!\n";
        }
    } while (pilih != 0);
}

// MENU 6: SIMPAN & BACA FILE
void menuSimpanBaca(Bantuan dataBantuan[], int &jmlBantuan, Distribusi dataDistribusi[], int &jmlDistribusi) {
    int pilih;
    do {
        cout << "\n--- MENU 6: SIMPAN & BACA FILE ---\n";
        cout << "1. Simpan ke File\n";
        cout << "2. Baca Ulang dari File\n";
        cout << "0. Kembali\n";
        cout << "Pilih (0-2): ";
        pilih = inputAngka();

        if (pilih == 1) {
            simpanFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
            cout << "Berhasil disimpan ke bantuan.txt & distribusi.txt.\n";
        } else if (pilih == 2) {
            bacaFile(dataBantuan, jmlBantuan, dataDistribusi, jmlDistribusi);
            cout << "Berhasil membaca ulang data (" << jmlBantuan << " bantuan, " << jmlDistribusi << " distribusi).\n";
        } else if (pilih != 0) {
            cout << "Error: Pilihan sub-menu tidak valid!\n";
        }
    } while (pilih != 0);
}