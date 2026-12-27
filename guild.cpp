#include "guild.h"
#include <iostream>

// --- FUNCTION BASIC ---

void createList(ListGuild &L) {
    L.first = nullptr;
}

adrParty allocateParty(string namaParty) {
    adrParty P = new elmParty;
    P->info.namaParty = namaParty;
    P->info.totalPower = 0;
    P->next = nullptr;
    P->adventurer = nullptr;
    return P;
}

adrAdventurer allocateAdventurer(infoAdventurer x) {
    adrAdventurer A = new elmAdventurer;
    A->info = x;
    A->next = nullptr;
    return A;
}

adrParty findParty(ListGuild L, string namaParty) {
    adrParty P = L.first;
    while (P != nullptr) {
        if (P->info.namaParty == namaParty) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrAdventurer findAdventurer(adrParty P, string namaAdventurer) {
    if (P == nullptr) return nullptr;
    adrAdventurer A = P->adventurer;
    while (A != nullptr) {
        if (A->info.nama == namaAdventurer) {
            return A;
        }
        A = A->next;
    }
    return nullptr;
}

int countAdventurer(adrParty P) {
    int jumlah = 0;
    if (P != nullptr) {
        adrAdventurer A = P->adventurer;
        while (A != nullptr) {
            jumlah++;
            A = A->next;
        }
    }
    return jumlah;
}

int countPowerParty(adrParty P) {
    int total = 0;
    if (P != nullptr) {
        adrAdventurer A = P->adventurer;
        while (A != nullptr) {
            total += (A->info.hp + A->info.atk);
            A = A->next;
        }
        P->info.totalPower = total;
    }
    return total;
}

void insertFirstParty(ListGuild &L, adrParty P) {
    P->next = L.first;
    L.first = P;
}

void insertLastParty(ListGuild &L, adrParty P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParty temp = L.first;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = P;
    }
}

void deleteParty(ListGuild &L, string namaParty) {
    adrParty curr = L.first;
    adrParty temp = nullptr;

    while (curr != nullptr && curr->info.namaParty != namaParty) {
        temp = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Party '" << namaParty << "' tidak ditemukan!\n";
        return;
    }

    adrAdventurer A = curr->adventurer;
    while (A != nullptr) {
        adrAdventurer tempA = A;
        A = A->next;
        delete tempA;
    }
    curr->adventurer = nullptr;

    if (temp == nullptr) {
        L.first = curr->next;
    } else {
        temp->next = curr->next;
    }
    delete curr;
}

void insertAdventurer(ListGuild &L, string namaParty, adrAdventurer A) {
    adrParty P = findParty(L, namaParty);
    if (P == nullptr) {
        cout << "Party '" << namaParty << "' tidak ditemukan!\n";
        delete A;
        return;
    }

    if (countAdventurer(P) >= MAX_ADVENTURER) {
        cout << "Gagal! Party '" << namaParty << "' sudah penuh ("
             << MAX_ADVENTURER << "/" << MAX_ADVENTURER << " adventurer)!\n";
        delete A;
        return;
    }

    if (P->adventurer == nullptr) {
        P->adventurer = A;
    } else {
        adrAdventurer temp = P->adventurer;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = A;
    }

    countPowerParty(P);
}

void deleteAdventurer(ListGuild &L, string namaParty, string namaAdventurer) {
    adrParty P = findParty(L, namaParty);
    if (P == nullptr) {
        cout << "Party '" << namaParty << "' tidak ditemukan!\n";
        return;
    }

    // Proteksi Ketua (posisi paling atas) agar tidak dihapus sendirian
    if (P->adventurer != nullptr && P->adventurer->info.nama == namaAdventurer) {
        cout << "Gagal! '" << namaAdventurer << "' adalah Ketua Party dan tidak bisa dihapus!\n";
        return;
    }

    adrAdventurer curr = P->adventurer;
    adrAdventurer temp = nullptr;

    while (curr != nullptr && curr->info.nama != namaAdventurer) {
        temp = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Adventurer '" << namaAdventurer << "' tidak ada di party " << namaParty << "!\n";
    } else {
        temp->next = curr->next;
        delete curr;
        countPowerParty(P);
    }
}

int numberInput(string prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin >> ws, input);

        bool valid = !input.empty();
        for (int i = 0; i < (int)input.length(); i++) {
            if (!isdigit(input[i])) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return stoi(input);
        }
        cout << "Input tidak valid! Harap masukkan angka.\n";
    }
}

// --- FUNCTION UTAMA ---

void createNewParty(ListGuild &L) {
    string namaParty;
    infoAdventurer data;

    cout << "=== BUAT PARTY BARU ===\n";
    cout << "Nama Party : ";
    getline(cin >> ws, namaParty);

    cout << "\n-- Data Ketua Party --\n";
    cout << "Nama Ketua : ";
    getline(cin >> ws, data.nama);
    cout << "Peran      : ";
    getline(cin >> ws, data.peran);
    data.hp = numberInput("HP         : ");
    data.atk = numberInput("ATK        : ");

    adrParty P = allocateParty(namaParty);
    adrAdventurer A = allocateAdventurer(data);

    P->adventurer = A;
    countPowerParty(P);

    insertLastParty(L, P);

    cout << "\nParty berhasil dibuat dengan nama '" << P->info.namaParty << "'!\n\n";
}

void addAdventurerBaru(ListGuild &L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild! Buat party terlebih dahulu.\n\n";
        return;
    }

    string namaParty;
    cout << "=== TAMBAH ADVENTURER KE PARTY ===\n";
    cout << "Nama Party Tujuan : ";
    getline(cin >> ws, namaParty);

    adrParty P = findParty(L, namaParty);
    if (P == nullptr) {
        cout << "Party '" << namaParty << "' tidak ditemukan!\n\n";
        return;
    }

    if (countAdventurer(P) >= MAX_ADVENTURER) {
        cout << "Gagal! Party '" << namaParty << "' sudah penuh ("
             << MAX_ADVENTURER << "/" << MAX_ADVENTURER << " adventurer)!\n\n";
        return;
    }

    infoAdventurer data;
    cout << "\n-- Data Adventurer Baru (Slot " << countAdventurer(P) + 1
         << "/" << MAX_ADVENTURER << ") --\n";
    cout << "Nama  : ";
    getline(cin >> ws, data.nama);
    cout << "Peran : ";
    getline(cin >> ws, data.peran);
    data.hp = numberInput("HP    : ");
    data.atk = numberInput("ATK   : ");

    adrAdventurer A = allocateAdventurer(data);
    insertAdventurer(L, namaParty, A);

    cout << "\nAdventurer '" << data.nama << "' berhasil bergabung ke party '"
         << namaParty << "'! (Total Power: " << P->info.totalPower << ")\n\n";
}

void transferLeadership(ListGuild &L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild!\n\n";
        return;
    }

    string namaParty = "";
    string namaAdventurer = "";
    adrParty P = nullptr;
    adrAdventurer A = nullptr;
    bool batal = false;

    while (P == nullptr) {
        cout << "Nama Party (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaParty);

        if (namaParty == "Batal" || namaParty == "batal") {
            batal = true;
            break;
        }

        P = findParty(L, namaParty);
        if (P == nullptr) {
            cout << "\nData Tidak Ada. Silahkan Masukkan Party yang terdapat di list ini\n\n";
            showOnlyParty(L);
        }
    }

    if (batal) {
        cout << "Transfer pemimpin dibatalkan.\n\n";
        return;
    }

    if (P->adventurer == nullptr || P->adventurer->next == nullptr) {
        cout << "\nParty '" << namaParty << "' hanya memiliki 1 anggota atau kosong, tidak bisa transfer pemimpin.\n\n";
        return;
    }

    while (A == nullptr) {
        cout << "Nama Calon Ketua Baru (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaAdventurer);

        if (namaAdventurer == "Batal" || namaAdventurer == "batal") {
            batal = true;
            break;
        }

        A = findAdventurer(P, namaAdventurer);
        if (A == nullptr) {
            cout << "\nData Tidak Ada. Silahkan Masukkan Nama yang terdapat di party ini\n\n";
            showAdventurerInParty(L, namaParty);
        } else if (A == P->adventurer) {
            cout << "\n'" << namaAdventurer << "' sudah menjadi Ketua Party '" << namaParty << "'! Pilih anggota lain.\n\n";
            A = nullptr;
        }
    }

    if (batal) {
        cout << "Transfer pemimpin dibatalkan.\n\n";
        return;
    }

    adrAdventurer prev = P->adventurer;
    while (prev != nullptr && prev->next != A) {
        prev = prev->next;
    }

    if (prev != nullptr) {
        string ketuaLama = P->adventurer->info.nama;

        prev->next = A->next;
        A->next = P->adventurer;
        P->adventurer = A;

        cout << "\nJabatan Ketua Party '" << namaParty << "' berhasil ditransfer dari '"
             << ketuaLama << "' ke '" << P->adventurer->info.nama << "'!\n\n";
    }
}

void showAll(ListGuild L) {
    adrParty P = L.first;
    if (P == nullptr) {
        cout << "Belum ada party yang terdaftar di Guild.\n";
        return;
    }

    while (P != nullptr) {
        cout << "=== PARTY: " << P->info.namaParty
             << " [" << countAdventurer(P) << "/" << MAX_ADVENTURER << "]"
             << " | Total Power: " << P->info.totalPower << " ===\n";
        adrAdventurer A = P->adventurer;
        while (A != nullptr) {
            if (A == P->adventurer) {
                cout << "   * [KETUA] " << A->info.nama << " [" << A->info.peran << "] "
                     << "| HP: " << A->info.hp << " | ATK: " << A->info.atk << "\n";
            } else {
                cout << "   - " << A->info.nama << " [" << A->info.peran << "] "
                     << "| HP: " << A->info.hp << " | ATK: " << A->info.atk << "\n";
            }
            A = A->next;
        }
        cout << "\n";
        P = P->next;
    }
}

void showOnlyParty(ListGuild L) {
    adrParty P = L.first;
    if (P == nullptr) {
        cout << "Belum ada party yang terdaftar di Guild.\n";
        return;
    }

    int no = 1;
    cout << "=== DAFTAR PARTY DI GUILD ===\n";
    while (P != nullptr) {
        cout << no << ". " << P->info.namaParty
             << " [" << countAdventurer(P) << "/" << MAX_ADVENTURER << "]"
             << " | Total Power: " << P->info.totalPower << "\n";
        no++;
        P = P->next;
    }
    cout << "\n";
}

void showAdventurerInParty(ListGuild L, string namaParty) {
    adrParty P = findParty(L, namaParty);
    if (P == nullptr) {
        cout << "Party '" << namaParty << "' tidak ditemukan!\n\n";
        return;
    }

    cout << "=== ANGGOTA PARTY: " << P->info.namaParty
         << " [" << countAdventurer(P) << "/" << MAX_ADVENTURER << "]"
         << " | Total Power: " << P->info.totalPower << " ===\n";

    adrAdventurer A = P->adventurer;
    if (A == nullptr) {
        cout << "   (Belum ada adventurer di party ini)\n\n";
        return;
    }

    while (A != nullptr) {
        if (A == P->adventurer) {
            cout << "   * [KETUA] " << A->info.nama << " [" << A->info.peran << "] "
                 << "| HP: " << A->info.hp << " | ATK: " << A->info.atk << "\n";
        } else {
            cout << "   - " << A->info.nama << " [" << A->info.peran << "] "
                 << "| HP: " << A->info.hp << " | ATK: " << A->info.atk << "\n";
        }
        A = A->next;
    }
    cout << "\n";
}

void disbandParty(ListGuild &L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild yang bisa dibubarkan.\n\n";
        return;
    }

    string namaParty = "";
    adrParty P = nullptr;
    bool batal = false;

    while (P == nullptr) {
        cout << "=== BUBARKAN PARTY ===\n";
        cout << "Nama Party yang akan dibubarkan (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaParty);

        if (namaParty == "Batal" || namaParty == "batal") {
            batal = true;
            break;
        }

        P = findParty(L, namaParty);
        if (P == nullptr) {
            cout << "\nParty '" << namaParty << "' tidak ditemukan! Silahkan pilih dari daftar ini:\n\n";
            showOnlyParty(L);
        }
    }

    if (batal) {
        cout << "Pembubaran party dibatalkan.\n\n";
        return;
    }

    string konfirmasi = "";
    cout << "Yakin ingin membubarkan party '" << namaParty << "' beserta seluruh anggotanya? (y/n) : ";
    getline(cin >> ws, konfirmasi);

    if (konfirmasi == "y" || konfirmasi == "Y") {
        deleteParty(L, namaParty);
        cout << "Party '" << namaParty << "' berhasil dibubarkan dan seluruh anggotanya telah dihapus!\n\n";
    } else {
        cout << "Pembubaran party '" << namaParty << "' dibatalkan.\n\n";
    }
}

void kickAdventurer(ListGuild &L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild!\n\n";
        return;
    }

    string namaParty = "";
    string namaAdventurer = "";
    adrParty P = nullptr;
    adrAdventurer A = nullptr;
    bool batal = false;

    while (P == nullptr) {
        cout << "=== KICK ADVENTURER DARI PARTY ===\n";
        cout << "Nama Party (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaParty);

        if (namaParty == "Batal" || namaParty == "batal") {
            batal = true;
            break;
        }

        P = findParty(L, namaParty);
        if (P == nullptr) {
            cout << "\nParty '" << namaParty << "' tidak ditemukan! Silahkan pilih dari daftar ini:\n\n";
            showOnlyParty(L);
        }
    }

    if (batal) {
        cout << "Proses kick adventurer dibatalkan.\n\n";
        return;
    }

    if (P->adventurer == nullptr || P->adventurer->next == nullptr) {
        cout << "\nParty '" << namaParty << "' hanya memiliki Ketua saja. Gunakan menu Bubarkan Party jika ingin menghapus semuanya.\n\n";
        return;
    }

    showAdventurerInParty(L, namaParty);

    while (A == nullptr) {
        cout << "Nama Adventurer yang akan di-kick (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaAdventurer);

        if (namaAdventurer == "Batal" || namaAdventurer == "batal") {
            batal = true;
            break;
        }

        A = findAdventurer(P, namaAdventurer);
        if (A == nullptr) {
            cout << "\nAdventurer '" << namaAdventurer << "' tidak ditemukan di party '" << namaParty << "'!\n\n";
            showAdventurerInParty(L, namaParty);
        } else if (A == P->adventurer) {
            cout << "\nGagal! '" << namaAdventurer << "' adalah Ketua Party dan tidak bisa di-kick. Transfer kepemimpinan terlebih dahulu!\n\n";
            A = nullptr;
        }
    }

    if (batal) {
        cout << "Proses kick adventurer dibatalkan.\n\n";
        return;
    }

    string konfirmasi = "";
    cout << "Yakin ingin meng-kick '" << namaAdventurer << "' dari party '" << namaParty << "'? (y/n) : ";
    getline(cin >> ws, konfirmasi);

    if (konfirmasi == "y" || konfirmasi == "Y") {
        deleteAdventurer(L, namaParty, namaAdventurer);
        cout << "Adventurer '" << namaAdventurer << "' berhasil di-kick dari party '"
             << namaParty << "'! (Total Power: " << P->info.totalPower << ")\n\n";
    } else {
        cout << "Proses kick adventurer dibatalkan.\n\n";
    }
}

void showLeaderboardAdventurer(ListGuild L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild.\n\n";
        return;
    }

    int totalAdv = 0;
    adrParty P = L.first;
    while (P != nullptr) {
        totalAdv += countAdventurer(P);
        P = P->next;
    }

    if (totalAdv == 0) {
        cout << "Belum ada adventurer yang terdaftar di Guild.\n\n";
        return;
    }

    struct EntryLeaderboard {
        string nama;
        int power;
        string namaParty;
    };

    EntryLeaderboard* data = new EntryLeaderboard[totalAdv];
    int idx = 0;

    P = L.first;
    while (P != nullptr) {
        adrAdventurer A = P->adventurer;
        while (A != nullptr) {
            data[idx].nama = A->info.nama;
            data[idx].power = A->info.hp + A->info.atk;
            data[idx].namaParty = P->info.namaParty;
            idx++;
            A = A->next;
        }
        P = P->next;
    }

    for (int i = 0; i < totalAdv - 1; i++) {
        for (int j = 0; j < totalAdv - i - 1; j++) {
            if (data[j].power < data[j + 1].power) {
                EntryLeaderboard temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    cout << "=== LEADERBOARD ADVENTURER GUILD ===\n";
    for (int i = 0; i < totalAdv; i++) {
        cout << i + 1 << ". " << data[i].nama
             << " | Power: " << data[i].power
             << " | Party: " << data[i].namaParty << "\n";
    }
    cout << "\n";

    delete[] data;
}

void showLeaderboardParty(ListGuild L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild.\n\n";
        return;
    }

    int totalParty = 0;
    adrParty P = L.first;
    while (P != nullptr) {
        totalParty++;
        P = P->next;
    }

    adrParty* data = new adrParty[totalParty];
    int idx = 0;

    P = L.first;
    while (P != nullptr) {
        countPowerParty(P);
        data[idx] = P;
        idx++;
        P = P->next;
    }

    for (int i = 0; i < totalParty - 1; i++) {
        for (int j = 0; j < totalParty - i - 1; j++) {
            if (data[j]->info.totalPower < data[j + 1]->info.totalPower) {
                adrParty temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    cout << "=== LEADERBOARD PARTY TERKUAT ===\n";
    for (int i = 0; i < totalParty; i++) {
        string ketua = (data[i]->adventurer != nullptr) ? data[i]->adventurer->info.nama : "-";
        cout << i + 1 << ". " << data[i]->info.namaParty
             << " [" << countAdventurer(data[i]) << "/" << MAX_ADVENTURER << "]"
             << " | Total Power: " << data[i]->info.totalPower
             << " | Ketua: " << ketua << "\n";
    }
    cout << "\n";

    delete[] data;
}

void updateStatsAdventurer(ListGuild &L) {
    if (L.first == nullptr) {
        cout << "Belum ada party di Guild!\n\n";
        return;
    }

    string namaParty = "";
    string namaAdventurer = "";
    adrParty P = nullptr;
    adrAdventurer A = nullptr;
    bool batal = false;

    while (P == nullptr) {
        cout << "=== UPDATE STATS ADVENTURER ===\n";
        cout << "Nama Party (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaParty);

        if (namaParty == "Batal" || namaParty == "batal") {
            batal = true;
            break;
        }

        P = findParty(L, namaParty);
        if (P == nullptr) {
            cout << "\nParty '" << namaParty << "' tidak ditemukan! Silahkan pilih dari daftar ini:\n\n";
            showOnlyParty(L);
        }
    }

    if (batal) {
        cout << "Update stats dibatalkan.\n\n";
        return;
    }

    if (P->adventurer == nullptr) {
        cout << "\nParty '" << namaParty << "' belum memiliki anggota.\n\n";
        return;
    }

    showAdventurerInParty(L, namaParty);

    while (A == nullptr) {
        cout << "Nama Adventurer yang akan di-update (ketik 'Batal' untuk kembali) : ";
        getline(cin >> ws, namaAdventurer);

        if (namaAdventurer == "Batal" || namaAdventurer == "batal") {
            batal = true;
            break;
        }

        A = findAdventurer(P, namaAdventurer);
        if (A == nullptr) {
            cout << "\nAdventurer '" << namaAdventurer << "' tidak ditemukan di party '" << namaParty << "'!\n\n";
            showAdventurerInParty(L, namaParty);
        }
    }

    if (batal) {
        cout << "Update stats dibatalkan.\n\n";
        return;
    }

    string pilihStat = "";
    while (true) {
        cout << "\n-- Stats Saat Ini (" << A->info.nama << ") --\n";
        cout << "Peran : " << A->info.peran << "\n";
        cout << "HP    : " << A->info.hp << "\n";
        cout << "ATK   : " << A->info.atk << "\n\n";

        cout << "Pilih yang ingin di-update:\n";
        cout << "1. Peran\n";
        cout << "2. HP\n";
        cout << "3. ATK\n";
        cout << "4. Semua (Peran, HP, ATK)\n";
        cout << "0. Batal\n";
        cout << "Pilihan : ";
        getline(cin >> ws, pilihStat);

        if (pilihStat == "1") {
            cout << "Peran Baru : ";
            getline(cin >> ws, A->info.peran);
            break;
        } else if (pilihStat == "2") {
            A->info.hp = numberInput("HP Baru    : ");
            break;
        } else if (pilihStat == "3") {
            A->info.atk = numberInput("ATK Baru   : ");
            break;
        } else if (pilihStat == "4") {
            cout << "Peran Baru : ";
            getline(cin >> ws, A->info.peran);
            A->info.hp = numberInput("HP Baru    : ");
            A->info.atk = numberInput("ATK Baru   : ");
            break;
        } else if (pilihStat == "0") {
            cout << "Update stats dibatalkan.\n\n";
            return;
        } else {
            cout << "Pilihan tidak valid! Silahkan pilih 0-4.\n";
        }
    }

    countPowerParty(P);

    cout << "\nStats '" << A->info.nama << "' berhasil diperbarui! "
         << "(Total Power Party '" << namaParty << "': " << P->info.totalPower << ")\n\n";
}

void tampilkanMenu(){
        cout << "========== MENU RESEPSIONIS GUILD ANTI SUKI LIAR ========================\n\n";
        cout << "1. Tambah Party                        11. List Semua Party dan Adventurer\n";
        cout << "2. Tambah Member Party                 12. Tampikan Party Terdaftar\n";
        cout << "3. Bubarkan Party                      13. Tampilkan Member dari Party\n";
        cout << "4. Kick Adventurer dari Party\n";
        cout << "5. Update Data Adventurer\n";
        cout << "\n21. Pindah Leadership Party\n";
        cout << "22. Leaderboard Adventurer Terkuat di Guild\n";
        cout << "23. Leaderboard Party Terkuat di Guild\n";
        cout << "\n0. Keluar\n";
        cout << "\n=========================================================================\n";
}
