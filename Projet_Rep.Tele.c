#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#define MAX 100

typedef struct {
    char nom[30];
    char prenom[30];
    char tel[15];
    char cin[15];
    char email[50];
    char date_naissance[15];
    char departement[30];
} Contact;

Contact contacts[MAX];
int totalContacts = 0;

//fonctions pour la décoration

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void pause() {
    setColor(7);
    printf("\nAppuyez sur une touche pour continuer...");
    getch();
}

void animation() {
    setColor(10);
    printf("Chargement");
    for (int i = 0; i < 5; i++) {
        printf(".");
        Sleep(300);
    }
    printf("\n");
    setColor(7);
}

void messageBienvenue() {
    system("cls");
    setColor(9);
    char *message[] = {
        "*  *  *  *  *  *  *  *  *  *  *  *  *  *  *",
        "*          BIENVENUE DANS LE PROJET       *",
        "*                                         *",
        "*          REPERTOIRE TELEPHONIQUE        *",
        "*                                         *",
        "*  Fait par:                              *",
        "*    Ayman FATEH                          *",
        "*    Wassim LACHGAR                       *",
        "*    Anass ELJAMALI                       *",
        "*                                         *",
        "*  Encadre par:                           *",
        "*    Prof Tarik AHAJJAM                   *",
        "*  *  *  *  *  *  *  *  *  *  *  *  *  *  *"
    };
    for (int i = 0; i < 13; i++) {
        gotoxy(10, 5 + i);
        printf("%s\n", message[i]);
        Sleep(150);
    }

    setColor(7);
    printf("\nChargement du programme en cours...\n");
    animation();
    Sleep(1000);
}

// GESTION FICHIER 

void chargerContactsDepuisFichier() {
    FILE *fichier = fopen("contacts.txt", "r");

    if (!fichier) {
        setColor(12);
        printf("Aucun fichier existant, repertoire vide.\n");
        Sleep(1000);
        return;
    }

    totalContacts = 0;
    while (fscanf(fichier, "%29[^;];%29[^;];%14[^;];%14[^;];%49[^;];%14[^;];%29[^\n]\n",
                  contacts[totalContacts].nom, contacts[totalContacts].prenom, contacts[totalContacts].tel,
                  contacts[totalContacts].cin, contacts[totalContacts].email,
                  contacts[totalContacts].date_naissance, contacts[totalContacts].departement) == 7) {
        totalContacts++;
    }

    fclose(fichier);
    setColor(10);
    printf("Contacts charges avec succes !\n");
    Sleep(1000);
}

void sauvegarderContactsDansFichier() {
    FILE *fichier = fopen("contacts.txt", "w");

    if (!fichier) {
        setColor(12);
        printf("Erreur lors de la sauvegarde !\n");
        return;
    }

    for (int i = 0; i < totalContacts; i++) {
        fprintf(fichier, "%s;%s;%s;%s;%s;%s;%s\n",
                contacts[i].nom, contacts[i].prenom, contacts[i].tel,
                contacts[i].cin, contacts[i].email,
                contacts[i].date_naissance, contacts[i].departement);
    }

    fclose(fichier);
    setColor(10);
    printf("Sauvegarde terminee.\n");
    Sleep(800);
}
//Les fonctions 
// ajouter un contact
void ajouter(Contact *contact) {
    printf("Entrez le nom : ");
    fgets(contact->nom, sizeof(contact->nom), stdin);
    contact->nom[strcspn(contact->nom, "\n")] = '\0';

    printf("Entrez le prenom : ");
    fgets(contact->prenom, sizeof(contact->prenom), stdin);
    contact->prenom[strcspn(contact->prenom, "\n")] = '\0';

    printf("Entrez le numero de telephone : ");
    fgets(contact->tel, sizeof(contact->tel), stdin);
    contact->tel[strcspn(contact->tel, "\n")] = '\0';

    printf("Entrez le CIN : ");
    fgets(contact->cin, sizeof(contact->cin), stdin);
    contact->cin[strcspn(contact->cin, "\n")] = '\0';

    printf("Entrez l'email : ");
    fgets(contact->email, sizeof(contact->email), stdin);
    contact->email[strcspn(contact->email, "\n")] = '\0';

    printf("Entrez la date de naissance (jj/mm/aaaa) : ");
    fgets(contact->date_naissance, sizeof(contact->date_naissance), stdin);
    contact->date_naissance[strcspn(contact->date_naissance, "\n")] = '\0';

    printf("Entrez le departement : ");
    fgets(contact->departement, sizeof(contact->departement), stdin);
    contact->departement[strcspn(contact->departement, "\n")] = '\0';

    contacts[totalContacts] = *contact;
    totalContacts++;

    setColor(10);
    printf("Contact ajoute avec succes !\n");
    setColor(7);
}
// afficher tous les contacts
void afficher() {
    if (totalContacts == 0) {
        setColor(12);
        printf("Aucun contact enregistre.\n");
        setColor(7);
        return;
    }

    setColor(14);
    printf("\n=== Liste des contacts ===\n");
    for (int i = 0; i < totalContacts; i++) {
        setColor(11);
        printf("\nContact %d :\n", i + 1);
        setColor(10);
        printf("Nom : %s\n", contacts[i].nom);
        printf("Prenom : %s\n", contacts[i].prenom);
        printf("Telephone : %s\n", contacts[i].tel);
        printf("CIN : %s\n", contacts[i].cin);
        printf("Email : %s\n", contacts[i].email);
        printf("Date de naissance : %s\n", contacts[i].date_naissance);
        printf("Departement : %s\n", contacts[i].departement);
    }
    setColor(7);
}
// fonction auxiliaire pour la modification
int rechercherIndexParTelephone(char *tel) {
    for (int i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].tel, tel) == 0)
            return i;
    }
    return -1;
}
// modifier un contact par numero 
void modifierParTelephone() {
    char tel[15];
    int index;

    printf("Entrez le numero de telephone du contact a modifier : ");
    scanf("%s", tel);

    index = rechercherIndexParTelephone(tel);

    if (index == -1) {
        setColor(12);
        printf("Aucun contact trouve avec ce numero.\n");
        setColor(7);
        return;
    }

    printf("\n--- Modifier les informations du contact ---\n");
    printf("Nouveau nom : ");
    scanf("%s", contacts[index].nom);
    printf("Nouveau prenom : ");
    scanf("%s", contacts[index].prenom);
    printf("Nouveau numero de telephone : ");
    scanf("%s", contacts[index].tel);
    printf("Nouveau CIN : ");
    scanf("%s", contacts[index].cin);
    printf("Nouvel email : ");
    scanf("%s", contacts[index].email);
    printf("Nouvelle date de naissance : ");
    scanf("%s", contacts[index].date_naissance);
    printf("Nouveau departement : ");
    scanf("%s", contacts[index].departement);

    setColor(10);
    printf("Contact modifie avec succes !\n");
    setColor(7);
}
// verifier si un contact existe dans un departement
void verifierExistenceNomDept() {
    char nom[50], dept[50];
    int existe = 0;

    printf("Entrez le nom a verifier : ");
    scanf("%s", nom);
    printf("Entrez le departement : ");
    scanf("%s", dept);

    for (int i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].nom, nom) == 0 && strcmp(contacts[i].departement, dept) == 0) {
            existe = 1;
            setColor(10);
            printf("Ce contact existe dans le departement, voici ses informations :\n");
            printf("Nom : %s\nPrenom : %s\nTelephone : %s\nCIN : %s\nEmail : %s\nDate de naissance : %s\nDepartement : %s\n",
                   contacts[i].nom, contacts[i].prenom, contacts[i].tel, contacts[i].cin, contacts[i].email,
                   contacts[i].date_naissance, contacts[i].departement);
            setColor(7);
        }
    }

    if (!existe) {
        setColor(12);
        printf("Aucun contact avec ce nom dans ce departement.\n");
        setColor(7);
    }
}
// rechercher un contact par numero 
void rechercherParTelephone() {
    char numeroRecherche[20];
    int trouve = 0;

    getchar(); // pour nettoyer le buffer
    printf("Entrez le numero de telephone a rechercher : ");
    fgets(numeroRecherche, sizeof(numeroRecherche), stdin);
    numeroRecherche[strcspn(numeroRecherche, "\n")] = '\0';

    for (int i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].tel, numeroRecherche) == 0) {
            setColor(10);
            printf("Contact trouve :\nNom : %s\nDepartement : %s\n",
                   contacts[i].nom, contacts[i].departement);
            setColor(7);
            trouve = 1;
            break;
        }
    }

    if (!trouve) {
        setColor(12);
        printf("Aucun contact trouve avec le numero '%s'.\n", numeroRecherche);
        setColor(7);
    }
}
// rechercher un contact par nom
void rechercherParNom() {
    char nom[30];
    int trouve = 0;

    printf("Entrez le nom a rechercher : ");
    scanf("%s", nom);

    for (int i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].nom, nom) == 0) {
            setColor(10);
            printf("Nom: %s Prenom: %s Telephone: %s CIN: %s Email: %s Naissance: %s Departement: %s\n",
                   contacts[i].nom, contacts[i].prenom, contacts[i].tel,
                   contacts[i].cin, contacts[i].email, contacts[i].date_naissance, contacts[i].departement);
            setColor(7);
            trouve = 1;
        }
    }

    if (!trouve) {
        setColor(12);
        printf("Aucun contact trouve avec le nom '%s'.\n", nom);
        setColor(7);
    }
}
// enlever un contact par numero
void enlever() {
    int i, j;
    char numero[20];
    getchar();
    printf("Entrez le numero de telephone a supprimer : ");
    fgets(numero, sizeof(numero), stdin);
    numero[strcspn(numero, "\n")] = '\0';

    for (i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].tel, numero) == 0) {
            for (j = i; j < totalContacts - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            totalContacts--;
            setColor(10);
            printf("Le contact avec le numero %s a ete supprime.\n", numero);
            setColor(7);
            return;
        }
    }
    setColor(12);
    printf("Aucun contact trouve avec ce numero.\n");
    setColor(7);
}
// enlever un contact par nom et departement
void supprimerParNomEtDept() {
    char nom[30], dept[30];
    int i, trouve = 0;

    printf("Entrez le nom a supprimer : ");
    scanf("%s", nom);
    printf("Entrez le departement : ");
    scanf("%s", dept);

    for (i = 0; i < totalContacts; i++) {
        if (strcmp(contacts[i].nom, nom) == 0 && strcmp(contacts[i].departement, dept) == 0) {
            trouve = 1;
            break;
        }
    }

    if (!trouve) {
        setColor(12);
        printf("Aucun contact trouve avec ce nom et ce departement.\n");
        setColor(7);
        return;
    }

    for (int j = i; j < totalContacts - 1; j++) {
        contacts[j] = contacts[j + 1];
    }
    totalContacts--;

    setColor(10);
    printf("Le contact avec le nom %s et le departement %s a ete supprime.\n", nom, dept);
    setColor(7);
}
// trier les contacts par nom, departement et numero 
void trierEtAfficher() {
    Contact temp;

    for (int i = 0; i < totalContacts - 1; i++) {
        for (int j = i + 1; j < totalContacts; j++) {
            int cmpNom = strcmp(contacts[i].nom, contacts[j].nom);
            int cmpDept = strcmp(contacts[i].departement, contacts[j].departement);
            int cmpTel = strcmp(contacts[i].tel, contacts[j].tel);

            if (cmpNom > 0 || (cmpNom == 0 && cmpDept > 0) || (cmpNom == 0 && cmpDept == 0 && cmpTel > 0)) {
                temp = contacts[i];
                contacts[i] = contacts[j];
                contacts[j] = temp;
            }
        }
    }

    setColor(14);
    printf("\n--- Repertoire trie ---\n");
    setColor(7);
    afficher();
}
// programme principal
int main() {
    Contact contact;
    int choix , choix2;
    char numero[20];
    // Affiche un message de bienvenue 
    messageBienvenue();

    // Charge les contacts existants
    chargerContactsDepuisFichier();
 while (1) {
    system("cls"); 
    gotoxy(20, 2); setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("--- MENU REPERTOIRE TELEPHONIQUE ---");

    gotoxy(15, 4); setColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("1. Ajouter un contact");
    gotoxy(15, 5); setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
    printf("2. Afficher tous les contacts");
    gotoxy(15, 6); setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("3. Modifier un contact");
    gotoxy(15, 7); setColor(FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("4. Verifier une personne dans un departement");
    gotoxy(15, 8); setColor(FOREGROUND_RED | FOREGROUND_GREEN);
    printf("5. Trouver un contact");
    gotoxy(15, 9); setColor(FOREGROUND_BLUE | FOREGROUND_GREEN);
    printf("6. Enlever un contact");
    gotoxy(15, 10); setColor(FOREGROUND_RED | FOREGROUND_BLUE);
    printf("7. Trier les contacts");
    gotoxy(15, 11); setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
    printf("8. Quitter");

    gotoxy(15, 14); setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("Votre choix : ");
    scanf("%d", &choix);
    getchar(); 

    switch (choix) {
        case 1:
            setColor(14);
            printf("\n--- Ajouter un nouveau contact ---\n");
            setColor(7);
            ajouter(&contact);
            sauvegarderContactsDansFichier();
            pause(); 
            break;
        case 2:
            afficher();
            pause(); 
            break;
        case 3:
            setColor(14);
            printf("\n--- Modifier un contact par telephone ---\n");
            modifierParTelephone();
            sauvegarderContactsDansFichier(); 
            pause();
            pause(); 
            break;
        case 4:
            setColor(14);
            printf("\n--- Verifier l'existence d'un contact ---\n");
            setColor(7);
            verifierExistenceNomDept();
            pause(); 
            break;
        case 5:
            setColor(11);
            printf("\n1. Trouver par nom\n");
            printf("2. Trouver par numero\n");
            setColor(14);
            printf("Choisissez une option : ");
            setColor(7);
            scanf("%d", &choix2);
            getchar();
            switch (choix2) {
                case 1:
                    rechercherParNom();
                    break;
                case 2:
                    rechercherParTelephone();
                    break;
                default:
                    setColor(12);
                    printf("Option invalide.\n");
                    setColor(7);
                    break;
            }
            pause(); 
            break;
        case 6:
            setColor(11);
            printf("\n1. Enlever par numero\n");
            printf("2. Enlever par nom et departement\n");
            setColor(14);
            printf("Choisissez une option : ");
            setColor(7);
            scanf("%d", &choix2);
            getchar();
            switch (choix2) {
                case 1:
                    enlever();
                    sauvegarderContactsDansFichier(); 
                    break;
                case 2:
                    supprimerParNomEtDept();
                    sauvegarderContactsDansFichier(); 
                    break;
                default:
                    setColor(12);
                    printf("Option invalide.\n");
                    setColor(7);
                    break;
            }
            pause(); 
            break;
        case 7:
            trierEtAfficher();
            pause(); 
            break;
        case 8:
            setColor(10);
            printf("\nMerci d'avoir utilise le repertoire telephonique. A bientot !\n");
            setColor(7);
            pause();
            return 0; 
        default:
            setColor(12);
            printf("Option invalide, veuillez reessayer.\n");
            setColor(7);
            pause(); 
    }
    } 
    // Sauvegarder les contacts avant de quitter
    sauvegarderContactsDansFichier();
    return 0;
}
