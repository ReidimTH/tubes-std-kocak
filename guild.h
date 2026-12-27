#ifndef GUILD_H_INCLUDED
#define GUILD_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

const int MAX_ADVENTURER = 4;

struct infoAdventurer {
    string nama;
    string peran;
    int hp;
    int atk;
};

struct infoParty {
    string namaParty;
    int totalPower;
};

typedef struct elmParty* adrParty;
typedef struct elmAdventurer* adrAdventurer;

struct elmAdventurer {
    infoAdventurer info;
    adrAdventurer next;
};

struct elmParty {
    infoParty info;
    adrParty next;
    adrAdventurer adventurer;
};

struct ListGuild {
    adrParty first;
};

//Function Umum

void createList(ListGuild &L);
adrParty allocateParty(string namaParty);
adrAdventurer allocateAdventurer(infoAdventurer x);

adrParty findParty(ListGuild L, string namaParty);
adrAdventurer findAdventurer(adrParty P, string namaAdventurer);
int countAdventurer(adrParty P);
int countPowerParty(adrParty P);

void insertFirstParty(ListGuild &L, adrParty P);
void insertLastParty(ListGuild &L, adrParty P);
void deleteParty(ListGuild &L, string namaParty);

void insertAdventurer(ListGuild &L, string namaParty, adrAdventurer A);
void deleteAdventurer(ListGuild &L, string namaParty, string namaAdventurer);

void tampilkanMenu();

//Function Tambahan

void createNewParty(ListGuild &L);
void addAdventurerBaru(ListGuild &L);
void transferLeadership(ListGuild &L);
void showAll(ListGuild L);
void showOnlyParty(ListGuild L);
void showAdventurerInParty(ListGuild L, string namaParty);
void disbandParty(ListGuild &L);
void kickAdventurer(ListGuild &L);
void showLeaderboardAdventurer(ListGuild L);
void showLeaderboardParty(ListGuild L);
void updateStatsAdventurer(ListGuild &L);

#endif // GUILD_H_INCLUDED
