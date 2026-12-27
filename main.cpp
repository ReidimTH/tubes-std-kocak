#include "guild.h"
#include <iostream>

using namespace std;

int main() {
    ListGuild G;
    createList(G);

    //Data Dummy
    adrParty P1 = allocateParty("Rafly Punya Ide");
    insertLastParty(G, P1);
    insertAdventurer(G, "Rafly Punya Ide", allocateAdventurer({"Rafly Anti Bot", "Tank", 2500, 450}));
    insertAdventurer(G, "Rafly Punya Ide", allocateAdventurer({"Alvin M Tom", "Berserker", 1800, 950}));
    insertAdventurer(G, "Rafly Punya Ide", allocateAdventurer({"Adlan Bergaul pt.3", "Support", 1200, 300}));
    insertAdventurer(G, "Rafly Punya Ide", allocateAdventurer({"Zaidan Bubur Gate 1", "Assassin", 1400, 880}));

    adrParty P2 = allocateParty("Pasukan Anti Suki");
    insertLastParty(G, P2);
    insertAdventurer(G, "Pasukan Anti Suki", allocateAdventurer({"Cak Ironi", "Paladin", 2200, 500}));
    insertAdventurer(G, "Pasukan Anti Suki", allocateAdventurer({"Mas Narji", "Mage", 1100, 850}));

    adrParty P3 = allocateParty("Kosan GH");
    insertLastParty(G, P3);
    insertAdventurer(G, "Kosan GH", allocateAdventurer({"Riyadh Besok Imo", "Holy Knight", 5000, 400}));

    // Menu
    string pilihan = "1";
    while(pilihan != "0"){

        tampilkanMenu();
        cout << "Silahkan Pilih Menu dengan Memasukkan Angka: ";
        cin >> pilihan;
        cout << "\n";

        if (pilihan == "1") {
            createNewParty(G);
        } else if (pilihan == "2") {
            addAdventurerBaru(G);
        } else if (pilihan == "3") {
            disbandParty(G);
        } else if (pilihan == "4") {
            kickAdventurer(G);
        } else if (pilihan == "5") {
            updateStatsAdventurer(G);
        } else if (pilihan == "11") {
            showAll(G);
        } else if (pilihan == "12") {
            showOnlyParty(G);
        } else if (pilihan == "13") {
            string namaParty = "";
            cout << "Nama Party yang ingin dilihat : ";
            getline(cin >> ws, namaParty);
            showAdventurerInParty(G, namaParty);
        } else if (pilihan == "21") {
            transferLeadership(G);
        } else if (pilihan == "22"){
            showLeaderboardAdventurer(G);
        } else if (pilihan == "23"){
            showLeaderboardParty(G);
        } else if (pilihan == "0") {
            cout << "Terima kasih telah bertugas di Resepsionis Guild!\n";
        } else {
            cout << "Pilihan tidak valid! Silakan masukkan angka yang tersedia.\n\n";
        }
    }
    return 0;
}
