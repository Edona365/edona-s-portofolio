
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum { ADMIN = 0, MESUES = 1, NXENES = 2 } Roli;

typedef struct {
    int id;
    char username[50];
    char password[50];
    Roli roli;
} Perdorues;

typedef struct {
    int id;  // identifikues unik
    char titulli[100];
    char pershkrimi[200];
} Lenda;


typedef struct {
    int id;
    char titulli[100];
    char pershkrimi[200];
    int lendetId[100]; // ID-te e lendeve te perfshira ne kurs
    int nrLendeve; // Sa lende jane perfshire
} Kurs;

typedef struct {
    int idPerdoruesi;  // ID e perdoruesit
    int idKursi;       // ID e kursit
    float progresi;    // Progresi i perfundimit (0.0 - 100.0)
} Progres;


// Gjeneron nje ID unike per perdoruesin e ri duke gjetur ID-ne maksimale aktuale ne skedar dhe duke shtuar 1.
int gjeneroID() {
    FILE *f = fopen("perdorues.bin", "rb");  // Hap skedarin e perdoruesve per lexim binar
    if (!f) return 1;  // Nese nuk ekziston skedari, kthen ID 1

    Perdorues p;
    int maxId = 0;
    while (fread(&p, sizeof(Perdorues), 1, f)) {  // Lexon cdo perdorues
        if (p.id > maxId) maxId = p.id;           // Ruaj ID-n me te madhe
    }
    fclose(f);
    return maxId + 1;  // Kthe ID e re
}

// Kontrollon nese ekziston nje perdorues me rolin ADMIN ne skedarin binar
int ekzistonAdmin() {
    FILE *file = fopen("perdorues.bin", "rb");  // Hap skedarin per lexim
    Perdorues p;
    while (fread(&p, sizeof(Perdorues), 1, file)) {
        if (p.roli == ADMIN) {  // Nese gjendet nje admin
            fclose(file);
            return 1;  // Admin ekziston
        }
    }
    fclose(file);
    return 0;  // Admin nuk ekziston
}

// Autentifikon perdoruesin duke krahasuar username dhe password me te dhenat ne skedar
bool login(const char* username, const char* password, Perdorues* result) {
    FILE* f = fopen("perdorues.bin", "rb");
    if (!f) return false;

    Perdorues temp;
        while (fread(&temp, sizeof(Perdorues), 1, f)) {

        // Krahaso kredencialet
        if (strcmp(temp.username, username) == 0 &&
            strcmp(temp.password, password) == 0) {
            *result = temp;  // Ruaj perdoruesin qe u logua
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

// Regjistron nje perdorues te ri ne sistem me ID, username, password dhe rol
void regjistroPerdorues() {
	system("cls");
    Perdorues p;

    printf("Emri i perdoruesit: ");
    scanf("%49s", p.username);
    printf("Fjalekalimi: ");
    scanf("%49s", p.password);

    // Kontrollo nese ka admin; nese jo, ky do jete i pari
    if (!ekzistonAdmin()) {
        printf("Ky perdorues do te jete ADMIN i pare i sistemit.\n");
        p.roli = ADMIN;
    } else {
        printf("Zgjidh rolin (1=Mesues, 2=Nxenes): ");
        int zgjedhje;
        scanf("%d", &zgjedhje);
        p.roli = (zgjedhje == 1) ? MESUES : NXENES;
    }

    FILE *file = fopen("perdorues.bin", "ab");  // Hap per shtim ne fund te skedarit
    if (!file) {
        printf("Gabim ne hapjen e skedarit!\n");
        return;
    }

    p.id = gjeneroID();  // Gjenero ID unike
    fwrite(&p, sizeof(Perdorues), 1, file);
    fclose(file);
    printf("Perdoruesi u regjistrua me sukses!\n");
}
// Lexon te gjithe perdoruesit nga skedari dhe i ruan ne nje array
int lexoPerdoruesit(Perdorues perdoruesit[], int max) {
	system("cls");
    FILE *f = fopen("perdorues.bin", "rb");
    if (!f) return 0;
    int count = fread(perdoruesit, sizeof(Perdorues), max, f);
    fclose(f);
    return count;  // Kthen numrin e perdoruesve te lexuar
}

// Ruaj array-in e perdoruesve ne skedar, duke i mbishkruar te dhenat ekzistuese
void shkruajPerdoruesit(Perdorues perdoruesit[], int count) {
	system("cls");
    FILE *f = fopen("perdorues.bin", "wb");  // Hap per shkrim (fshin te vjetrat)
    if (!f) return;
    fwrite(perdoruesit, sizeof(Perdorues), count, f);
    fclose(f);
}
// Shton nje perdorues te ri duke e futur ne fund te array-it ekzistues
void shtoPerdorues() {
	system("cls");
    Perdorues perdoruesit[100];
    int count = lexoPerdoruesit(perdoruesit, 100);  // Lexo perdoruesit ekzistues
    if (count >= 100) {
        printf("Nuk mund te shtohen perdorues te tjere: lista eshte plot.\n");
        return;
    }

    Perdorues p;
    printf("Username: ");
    scanf("%49s", p.username);
    printf("Password: ");
    scanf("%49s", p.password);

    int roli;
    printf("Roli (1 - Mesues, 2 - Nxenes): ");
    scanf("%d", &roli);

    if (roli == 1) p.roli = MESUES;
    else if (roli == 2) p.roli = NXENES;
    else {
        printf("Roli i pavlefshem!\n");
        return;
    }

    p.id = gjeneroID();  // Gjenero ID unike
    perdoruesit[count++] = p;  // Shto ne array
    shkruajPerdoruesit(perdoruesit, count);  // Ruaj te dhenat
    printf("Perdoruesi u shtua me sukses.\n");
}
// Modifikon t� dh�nat e nj� p�rdoruesi ekzistues (username, password, rol)
void modifikoPerdorues() {
	system("cls");
    Perdorues perdoruesit[100];
    int count = lexoPerdoruesit(perdoruesit, 100);

    char username[50];
    printf("Jep username-n e perdoruesit qe do modifikosh: ");
    scanf("%49s", username);

    for (int i = 0; i < count; i++) {

        if (strcmp(perdoruesit[i].username, username) == 0) {
            printf("Username i ri: ");
            scanf("%49s", perdoruesit[i].username);
            printf("Password i ri: ");
            scanf("%49s", perdoruesit[i].password);
            int roli;
            printf("Roli i ri (1 - Mesues, 2 - Nxenes): ");
            scanf("%d", &roli);
            perdoruesit[i].roli = (roli == 1) ? MESUES : NXENES;
            shkruajPerdoruesit(perdoruesit, count);
            printf("Perdoruesi u modifikua me sukses.\n");
            return;
        }
    }
    printf("Perdoruesi nuk u gjet.\n");
}

// Fshin nj� p�rdorues nga lista sipas emrit t� p�rdoruesit (username)
// Pas gjetjes, element�t e tjer� zhvendosen majtas ne vektor p�r t� mbushur boshll�kun
void fshiPerdorues() {
	system("cls");
    Perdorues perdoruesit[100];
    int count = lexoPerdoruesit(perdoruesit, 100);

    char username[50];
    printf("Jep username-n e perdoruesit qe do fshish: ");
    scanf("%49s", username);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(perdoruesit[i].username, username) == 0) {
            for (int j = i; j < count - 1; j++) {
                perdoruesit[j] = perdoruesit[j + 1];
            }
            count--;
            found = 1;
            break;
        }
    }

    if (found) {
        shkruajPerdoruesit(perdoruesit, count);
        printf("Perdoruesi u fshi me sukses.\n");
    } else {
        printf("Perdoruesi nuk u gjet.\n");
    }
}

// Shfaq t� gjith� p�rdoruesit ekzistues n� skedarin "perdorues.bin"
// Paraqet rolin n� form� tekstuale: ADMIN, MESUES, NXENES
void shfaqPerdoruesit() {
	system("cls");
    Perdorues perdoruesit[100];
    int count = lexoPerdoruesit(perdoruesit, 100);

    printf("\n--- Lista e Perdoruesve ---\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", perdoruesit[i].username,
               perdoruesit[i].roli == ADMIN ? "ADMIN" :
               perdoruesit[i].roli == MESUES ? "MESUES" : "NXENES");
    }
}

// Lexon l�nd�t nga skedari "lendet.dat" dhe i ruan n� array-n e dh�n�
// Kthen numrin e l�nd�ve t� lexuara
int lexoLendet(Lenda lendet[], int max) {
	system("cls");
    FILE *f = fopen("lendet.dat", "rb");
    if (!f) return 0;
    int count = fread(lendet, sizeof(Lenda), max, f);
    fclose(f);
    return count;
}

// Shkruan l�nd�t nga array n� skedarin "lendet.dat", duke i mbishkruar ato ekzistuese
void shkruajLendet(Lenda lendet[], int count) {
	system("cls");
    FILE *f = fopen("lendet.dat", "wb");
    if (!f) return;
    fwrite(lendet, sizeof(Lenda), count, f);
    fclose(f);
}

// Shton nj� l�nd� t� re n� sistem
// Kontrollon q� ID t� mos jet� e p�rs�ritur p�r t� ruajtur unik�sin�
void shtoLende() {
	system("cls");
    Lenda lendet[100];
    int count = lexoLendet(lendet, 100);

    Lenda l;
    printf("ID: ");
    scanf("%d", &l.id);

    for (int i = 0; i < count; i++) {
        if (lendet[i].id == l.id) {
            printf("Lenda me kete ID ekziston.\n");
            return;
        }
    }

    printf("Titulli: ");
    scanf(" %99[^\n]", l.titulli);
    printf("Pershkrimi: ");
    scanf(" %199[^\n]", l.pershkrimi);

    lendet[count++] = l;
    shkruajLendet(lendet, count);
    printf("Lenda u shtua me sukses.\n");
}

// Modifikon nj� l�nd� ekzistuese bazuar n� ID
// P�rdoruesi jep titullin dhe p�rshkrimin e ri p�r l�nd�n
void modifikoLende() {
	system("cls");
    Lenda lendet[100];
    int count = lexoLendet(lendet, 100);

    int id;
    printf("Jep ID e lendes qe do modifikosh: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (lendet[i].id == id) {
            printf("Titulli i ri: ");
            scanf(" %[^\n]", lendet[i].titulli);
            printf("Pershkrimi i ri: ");
            scanf(" %[^\n]", lendet[i].pershkrimi);
            shkruajLendet(lendet, count);
            printf("Lenda u modifikua me sukses.\n");
            return;
        }
    }
    printf("Lenda nuk u gjet.\n");
}

// Fshin nj� l�nd� nga lista sipas ID-s�
// N�se gjendet, zhvendos pjes�n tjet�r t� array-t p�r t� mbushur boshll�kun dhe e p�rdit�son skedarin
void fshiLende() {
	system("cls");
    Lenda lendet[100];
    int count = lexoLendet(lendet, 100);

    int id;
    printf("Jep ID e lendes qe do fshish: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (lendet[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                lendet[j] = lendet[j + 1];
            }
            count--;
            found = 1;
            break;
        }
    }

    if (found) {
        shkruajLendet(lendet, count);
        printf("Lenda u fshi me sukses.\n");
    } else {
        printf("Lenda nuk u gjet.\n");
    }
}

// Ky funksion shfaq t� gjitha l�nd�t e ruajtura n� skedarin "lendet.dat"
void shfaqLendet() {
	system("cls");
    Lenda lendet[100];
    int count = lexoLendet(lendet, 100);

    printf("\n--- Lista e Lendeve ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Titulli: %s | Pershkrimi: %s\n",
               lendet[i].id, lendet[i].titulli, lendet[i].pershkrimi);
    }
}

// Ky funksion lexon t� dh�nat e kurseve nga skedari "kurset.dat" dhe i ruan n� nj� array.
// Kthen numrin e kurseve t� lexuar.
int lexoKurset(Kurs kurset[], int max) {
	system("cls");
    FILE *f = fopen("kurset.dat", "rb");
    if (!f) return 0;
    int count = fread(kurset, sizeof(Kurs), max, f);
    fclose(f);
    return count;
}

// Ky funksion shkruan t� dh�nat e kurseve n� skedarin "kurset.dat"
void shkruajKurset(Kurs kurset[], int count) {
	system("cls");
    FILE *f = fopen("kurset.dat", "wb");
    if (!f) return;
    fwrite(kurset, sizeof(Kurs), count, f);
    fclose(f);
}

// Ky funksion lejon shtimin e nj� kursi t� ri, s� bashku me ID-t� e l�nd�ve t� lidhura me t�.
// Kontrollon n�se ID-t� ekzistojn� dhe ruan t� dh�nat n� skedar.
void shtoKurs() {
	system("cls");
    Kurs kurset[100];
    int count = lexoKurset(kurset, 100);

    Kurs k;
    printf("ID e kursit: ");
    scanf("%d", &k.id);

    // Kontrollo nese ekziston
    for (int i = 0; i < count; i++) {
        if (kurset[i].id == k.id) {
            printf("Kurs me kete ID ekziston.\n");
            return;
        }
    }

    printf("Titulli: ");
    scanf(" %99[^\n]", k.titulli);
    printf("Pershkrimi: ");
    scanf(" %199[^\n]", k.pershkrimi);

    // Shtimi i lendeve te lidhura me kursin
    Lenda lendet[100];
    int nrL = lexoLendet(lendet, 100);

    printf("Numri i lendeve ne kete kurs: ");
    scanf("%d", &k.nrLendeve);

    if (k.nrLendeve > 100 || k.nrLendeve > nrL) {
        printf("Numer i pavlefshem i lendeve.\n");
        return;
    }

    for (int i = 0; i < k.nrLendeve; i++) {
        printf("Jep ID e lendes #%d: ", i + 1);
        scanf("%d", &k.lendetId[i]);
        int ekziston = 0;
        for (int j = 0; j < nrL; j++) {
            if (lendet[j].id == k.lendetId[i]) {
                ekziston = 1;
                break;
            }
        }
        if (!ekziston) {
            printf("Lenda me kete ID nuk ekziston.\n");
            return;
        }
    }

    kurset[count++] = k;
    shkruajKurset(kurset, count);
    printf("Kursi u shtua me sukses.\n");
}

// Ky funksion modifikon t� dh�nat e nj� kursi ekzistues duke lejuar ndryshimin e titullit,
// p�rshkrimit dhe list�s s� l�nd�ve q� i p�rkasin kursit.
void modifikoKurs() {
	system("cls");
    Kurs kurset[100];
    int count = lexoKurset(kurset, 100);

    int id;
    printf("Jep ID e kursit qe do modifikosh: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (kurset[i].id == id) {
            printf("Titulli i ri: ");
            scanf(" %[^\n]", kurset[i].titulli);
            printf("Pershkrimi i ri: ");
            scanf(" %[^\n]", kurset[i].pershkrimi);

            // Modifiko lendet e kursit
            Lenda lendet[100];
            int nrL = lexoLendet(lendet, 100);
            printf("Numri i lendeve te reja: ");
            scanf("%d", &kurset[i].nrLendeve);

            for (int j = 0; j < kurset[i].nrLendeve; j++) {
                printf("ID e lendes #%d: ", j + 1);
                scanf("%d", &kurset[i].lendetId[j]);
            }

            shkruajKurset(kurset, count);
            printf("Kursi u modifikua me sukses.\n");
            return;
        }
    }

    printf("Kursi nuk u gjet.\n");
}

// Ky funksion fshin nj� kurs nga lista bazuar n� ID-n� e dh�n� nga p�rdoruesi.
void fshiKurs() {
	system("cls");
    Kurs kurset[100];
    int count = lexoKurset(kurset, 100);

    int id;
    printf("Jep ID e kursit qe do fshish: ");
    scanf("%d", &id);

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (kurset[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                kurset[j] = kurset[j + 1];
            }
            count--;
            found = 1;
            break;
        }
    }

    if (found) {
        shkruajKurset(kurset, count);
        printf("Kursi u fshi me sukses.\n");
    } else {
        printf("Kursi nuk u gjet.\n");
    }
}

// Ky funksion shfaq list�n e t� gjith� kurseve ekzistuese, s� bashku me ID-t� e l�nd�ve t� p�rfshira n� secilin kurs.
void shfaqKurset() {
	system("cls");
    Kurs kurset[100];
    int count = lexoKurset(kurset, 100);

    printf("\n--- Lista e Kurseve ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Titulli: %s | Pershkrimi: %s\n", kurset[i].id, kurset[i].titulli, kurset[i].pershkrimi);
        printf("Lendet ne kurs: ");
        for (int j = 0; j < kurset[i].nrLendeve; j++) {
            printf("%d ", kurset[i].lendetId[j]);
        }
        printf("\n");
    }
}

// Lexon t� gjith� progresin e ruajtur nga skedari "progresi.dat" n� nj� array.
int lexoProgresin(Progres progresi[], int max) {
	system("cls");
    FILE *f = fopen("progresi.dat", "rb");
    if (!f) return 0;
    int count = fread(progresi, sizeof(Progres), max, f);
    fclose(f);
    return count;
}

// Shkruan t� gjith� progresin e dh�n� n� skedarin "progresi.dat".
void shkruajProgresin(Progres progresi[], int count) {
	system("cls");
    FILE *f = fopen("progresi.dat", "wb");
    if (!f) return;
    fwrite(progresi, sizeof(Progres), count, f);
    fclose(f);
}

// P�rdit�son p�rqindjen e progresit t� nj� p�rdoruesi p�r nj� kurs specifik.
void perditesoProgresin(int idPerdoruesi, int idKursi, float progresi) {
	system("cls");
    Progres progresiArray[100];
    int countProgres = lexoProgresin(progresiArray, 100);

    for (int i = 0; i < countProgres; i++) {
        if (progresiArray[i].idPerdoruesi == idPerdoruesi && progresiArray[i].idKursi == idKursi) {
            progresiArray[i].progresi = progresi;
            shkruajProgresin(progresiArray, countProgres);
            printf("Progresi i perdoruesit u perditesua.\n");
            return;
        }
    }

    printf("Perdoruesi nuk eshte i regjistruar ne kete kurs.\n");
}

// Shfaq progresin p�r t� gjith� kurset p�r nj� p�rdorues t� caktuar.
void shfaqProgresin(int idPerdoruesi) {
	system("cls");
    Progres progresi[100];
    int countProgres = lexoProgresin(progresi, 100);

    printf("\n--- Progresi i Perdoruesit ---\n");
    for (int i = 0; i < countProgres; i++) {
        if (progresi[i].idPerdoruesi == idPerdoruesi) {
            printf("Kursi ID: %d | Progresi: %.2f%%\n", progresi[i].idKursi, progresi[i].progresi);
        }
    }
}

// Lejon nj� p�rdorues t� filloj� nj� leksion dhe t� vendos� progresin e tij.
void filloLeksionin(int idPerdoruesi, int idKursi) {
    // Perdoruesi fillon leksionin (0% ne fillim)
    printf("Pergatitja per te filluar leksionin...\n");

    // Perdoruesi mund te perfundoje leksionin dhe te perditesoje progresin
    float progresi;
    printf("Jepni progresin (ne perqindje): ");
    scanf("%f", &progresi);

    perditesoProgresin(idPerdoruesi, idKursi, progresi);
}

// Regjistron nj� p�rdorues n� nj� kurs t� caktuar n�se nuk �sht� i regjistruar m� par�.
void regjistrohuNeKurs(int idPerdoruesi) {
    Kurs kurse[100];
    int countKurset = lexoKurset(kurse, 100);

    if (countKurset == 0) {
        printf("Nuk ka kurse te disponueshme.\n");
        return;
    }

    printf("\n--- Kurset e disponueshme ---\n");
    for (int i = 0; i < countKurset; i++) {
        printf("%d. %s\n", kurse[i].id, kurse[i].titulli);
    }

    int idZgjedhur;
    printf("Zgjidh ID e kursit: ");
    scanf("%d", &idZgjedhur);

    // Lexo progresin ekzistues
    Progres progresi[100];
    int countProgres = lexoProgresin(progresi, 100);

    for (int i = 0; i < countProgres; i++) {
        if (progresi[i].idPerdoruesi == idPerdoruesi && progresi[i].idKursi == idZgjedhur) {
            printf("Jeni tashme i regjistruar ne kete kurs.\n");
            return;
        }
    }

    // Regjistro perdoruesin
    progresi[countProgres].idPerdoruesi = idPerdoruesi;
    progresi[countProgres].idKursi = idZgjedhur;
    progresi[countProgres].progresi = 0.0;

    shkruajProgresin(progresi, countProgres + 1);
    printf("Regjistrimi ne kurs u krye me sukses.\n");
}

// Menuja per menaxhimin e lendeve
void menaxhoLendet() {
    int zgjedhje;

    do {
        printf("\n--- MENAXHO LENDET ---\n");
        printf("1. Shto lende\n");
        printf("2. Modifiko lende\n");
        printf("3. Fshi lende\n");
        printf("4. Shfaq lendet\n");
        printf("0. Kthehu ne menu kryesore\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
                // Shto lende
                shtoLende();
                break;
            case 2:
                // Modifiko lende
                modifikoLende();
                break;
            case 3:
                // Fshi lende
                fshiLende();
                break;
            case 4:
                // Shfaq lendet
                shfaqLendet();
                break;
        }
    } while (zgjedhje != 0);
}

// Menuja per menaxhimin e kurseve
void menaxhoKurset() {
    int zgjedhje;
    do {
        printf("\n--- MENAXHO KURSET ---\n");
        printf("1. Shto kurs\n");
        printf("2. Modifiko kurs\n");
        printf("3. Fshi kurs\n");
        printf("4. Shfaq kurset\n");
        printf("0. Kthehu ne menu kryesore\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
                // Shto kurs
                shtoKurs();
                break;
            case 2:
                // Modifiko kurs
                modifikoKurs();
                break;
            case 3:
                // Fshi kurs
                fshiKurs();
                break;
            case 4:
                // Shfaq kurset
                shfaqKurset();
                break;
        }
    } while (zgjedhje != 0);
}

// Menuja e Admin
void menuAdmin() {
    int zgjedhje;
    do {
        //  // Pastro ekranin
        printf("\n--- MENU ADMIN ---\n");
        printf("1. Menaxho perdoruesit\n");
        printf("2. Menaxho lendet\n");
        printf("3. Menaxho kurset\n");
        printf("0. Logout\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
           case 1:
		   system("cls");
				printf("\n1. Shto perdorues\n2. Modifiko perdorues\n3. Fshi perdorues\n4. Shfaq perdoruesit\nZgjedhja: ");
				int z;
				scanf("%d", &z);
				switch (z) {
					case 1: shtoPerdorues(); break;
					case 2: modifikoPerdorues(); break;
					case 3: fshiPerdorues(); break;
					case 4: shfaqPerdoruesit(); break;
				}
				break;
            case 2:
                // Menaxho lendet
                menaxhoLendet();
                break;
            case 3:
                // Menaxho kurset
                menaxhoKurset();
                break;
        }
    } while (zgjedhje != 0);
}

// Menuja e Mesuesit
void menuMesues() {
    int zgjedhje;
    do {
		system("cls");
        printf("\n--- MENU MESUES ---\n");
        printf("1. Menaxho lendet\n");
        printf("2. Menaxho kurset\n");
        printf("0. Logout\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
                menaxhoLendet();
                break;
            case 2:
                menaxhoKurset();
                break;
        }
    } while (zgjedhje != 0);
}

// Menuja e Nxenesit
void menuNxenes(int idPerdoruesi) {
    int zgjedhje;
    do {
        system("cls");
        printf("\n--- MENU NXENES ---\n");
        printf("1. Regjistrohu ne kurs\n");
        printf("2. Fillo leksion\n");
        printf("3. Shiko progresin\n");
        printf("0. Logout\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
                regjistrohuNeKurs(idPerdoruesi);  // funksioni qe te dhash me siper
                break;

            case 2: {
                int idKursi;
                printf("Jep ID e kursit ku do te fillosh leksionin: ");
                scanf("%d", &idKursi);
                filloLeksionin(idPerdoruesi, idKursi);  // funksioni yt
                break;
            }

            case 3:
                shfaqProgresin(idPerdoruesi);  // funksioni yt
                break;

            case 0:
                printf("Duke dal nga llogaria...\n");
                break;

            default:
                printf("Zgjedhje e pavlefshme. Provo perseri.\n");
        }

        if (zgjedhje != 0) {
            printf("\nShtypni nje buton per te vazhduar...\n");
            system("pause");
        }

    } while (zgjedhje != 0);
}

void menuKryesore() {
    int zgjedhje;
    do {
		system("cls");

        printf("\n--- MyCSFirst ---\n");
        printf("1. Login\n");
        printf("2. Regjistrohu\n");
        printf("0. Dil\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        if (zgjedhje == 1) {
            char username[50], password[50];
            printf("Username: "); scanf("%49s", username);
            printf("Password: "); scanf("%49s", password);
            Perdorues p;
			if (login(username, password, &p)) {
				printf("Sukses! Miresevini, %s!\n", username);
				switch (p.roli) {
					case ADMIN: menuAdmin(); break;
					case MESUES: menuMesues(); break;
					case NXENES: menuNxenes(p.id); break;
				}
			} else {
				printf("Gabim: Kredenciale te pasakta.\n");
			}
        } else if (zgjedhje == 2) {
            regjistroPerdorues();
        }
    } while (zgjedhje != 0);
}

int main() {

    menuKryesore();
    return 0;
}
