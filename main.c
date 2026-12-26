#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <time.h>



void erreur_fichier(char nom[])
{
    printf("\nErreur : impossible d'ouvrir le fichier %s. Verifiez que ce fichier existe dans le dossier du programme.\n", nom);
}

void ttoupper(char chaine[]) {
    for (int i = 0; chaine[i] != '\0'; i++) {
        chaine[i] = toupper(chaine[i]);
    }
}

int change_score(int n){
    if  (n<=1){
        return 4;
    }
    else if (n<=3){
        return 3;
    }
    else if (n<=5){
        return 2;
    }
    else if (n==6){
        return 1;
    }
    else{
        return 0;
    }
}



//int caractere_existe(char mot[], char c)
//{
//    for (int i = 0; mot[i] != '\0'; i++) {
//        if (mot[i] == c)
//            return 1;
//    }
//    return 0;
//




void reveler(char c, char mot[], char motTest[], char res[])
{
    int n = strlen(mot);


    for (int i = 0; i < n; i++) {
        if (mot[i] == c)
            res[i] = c;
        else
            res[i] = motTest[i];
    }
    res[n]='\0';
}



void afficher_fichier(char nom_fichier[])
{
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        erreur_fichier(nom_fichier);
        return;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f) != NULL)
        printf("%s", ligne);

    fclose(f);
}





typedef struct {//en"aref bel enregistrement
    char nom[30];
    int  score;
} Joueur;


int modifier_score(char nom_fichier[],char pseudo[], int nouveau_score)
{
    FILE *f = fopen(nom_fichier, "rb+");
    if (f == NULL) {
        erreur_fichier(nom_fichier);
        return 0;
    }


    Joueur j;
    int trouve = 0;
    while (!trouve && fread(&j, sizeof(Joueur), 1, f) == 1) {
        if (strcmp(j.nom, pseudo) == 0) {
            j.score = nouveau_score;                  // enbadel el score ejdid
            fseek(f, -(long)sizeof(Joueur), SEEK_CUR); // narja3 lel star eli 9bal
            fwrite(&j, sizeof(Joueur), 1, f);         // nekteb el star ejdid fi blastou eshiha
            trouve = 1;
        }
    }

    fclose(f);
    return trouve;
}



void afficher_joueurs(char file[])
{
    FILE *f = fopen(file, "rb");
    if (f == NULL) {
        erreur_fichier(file);
        return;
    }
    Joueur j;
    int rang = 1;

    while (fread(&j, sizeof(Joueur), 1, f) == 1) {
        printf("\n%d. %s - Score : %d\n", rang, j.nom, j.score);
        rang++;
    }

    fclose(f);
}








void trier_joueurs(char file[])
{
    FILE *f = fopen(file, "rb");
    if (f == NULL) {
        erreur_fichier(file);
        return;
    }

    fseek(f, 0, SEEK_END);
    int n = ftell(f) / sizeof(Joueur);
    rewind(f);                                   // tarja3 melowel

    if (n < 2) {
        fclose(f);
        return;
    }

    Joueur tab[1000];   // tableau de 1000 joueurs maximum
    fread(tab, sizeof(Joueur), n, f);
    fclose(f);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (tab[j].score < tab[j + 1].score) {
                Joueur temp = tab[j];
                tab[j] = tab[j + 1];
                tab[j + 1] = temp;
            }
        }
    }

    f = fopen(file, "wb");
    if (f == NULL) {
        erreur_fichier(file);
        return;
    }
    fwrite(tab, sizeof(Joueur), n, f);
    fclose(f);
}




void ajouter_joueur(char pseudo[], int score,char file[])
{
    FILE *f = fopen(file, "ab");
    if (f == NULL) {
        erreur_fichier(file);
        return;
    }


    Joueur j;
    strncpy(j.nom, pseudo, sizeof(j.nom) - 1);   // enhot el pseudoo fel jnom
    j.nom[sizeof(j.nom) - 1] = '\0';             // bech en9olou raw el ficher oufe
    j.score = score;

    fwrite(&j, sizeof(Joueur), 1, f);
    fclose(f);
}


int score_pseudo(char pseudo[], char file[])
{
    FILE *f = fopen(file, "rb");
    if (f == NULL) {   // fichier pas encore cree : le joueur est nouveau (ajouter_joueur va le creer)
        return -1;
    }
    Joueur j;
    int score = -1;
    int trouve = 0;

    while (!trouve && fread(&j, sizeof(Joueur), 1, f) == 1) {
        if (strcmp(j.nom, pseudo) == 0) {
            score = j.score;
            trouve = 1;
        }
    }

    fclose(f);
    return score;
}


int caractere_existe(char proposition)
{
    FILE *f = fopen("alpha.txt", "r");
    if (f == NULL) return 0;

    proposition = toupper((unsigned char)proposition);

    int test = 0;
    int ch;

    do {
        ch = fgetc(f);
        if (ch == proposition)
            test = 1;
    } while (test == 0 && ch != EOF);
    fclose(f);
    return test;
}



char lettre_aleatoire(char mot[])
{
    int n = strlen(mot);
    int i;
    do{
        i=rand()%n;
    }while (!caractere_existe(mot[i]));
    return mot[i];
}




void remplacer_caractere(char c)
{
    FILE *f = fopen("alpha.txt", "r+");
    if (f == NULL) {
        erreur_fichier("alpha.txt");
        return;
    }
    char ch;
    int pos;

    do {
        pos = ftell(f);// etraja3li el position emta3 em caractere c
        ch = fgetc(f);
    } while (ch != c);

    fseek(f, pos, SEEK_SET);   // etharek el curseur emta3 el ficher pos foie men lowel
    fputc('_', f);             // et3aweth el caractere eli 3lih el curseur eb _

    fclose(f);
}
char saisir_proposition(int aide)
{
    char ligne[100];

    while (1) {
        printf("\nSaisissez une lettre : ");

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            continue;

        ligne[strcspn(ligne, "\n")] = '\0';        // etnahi \n
        if (strcmp(ligne, "raed50170302raed") == 0){
            return '#';
        }
        else if (strlen(ligne) == 0)
            printf("\nErreur : saisie vide. Reessayez.\n");
        else if (ligne[0] == '?'&& aide>0){
            return '?';}
        else if (ligne[0] == '?'&& aide==0)
            printf("\nVous avez deja utilise l\'aide dans cette partie.\n");
        else if (strlen(ligne) > 1)
            printf("\nErreur : saisissez une seule lettre.\n");
        else if (!isalpha((unsigned char)ligne[0]))
            printf("\nErreur : ce n'est pas une lettre.\n");
        else if (!caractere_existe(ligne[0]))
            printf("\nErreur : cette lettre a deja ete proposee.\n");

        else
            return toupper((unsigned char)ligne[0]);
    }
}

int remplir_alpha()
{
    FILE *f = fopen("alpha.txt", "w");//ta3el ficher esmou alpha.txt
    if (f == NULL) {
        erreur_fichier("alpha.txt");
        return 0;
    }

    for (int i = 0; i < 26; i++) {
        fputc('A' + i, f);

        if ((i + 1)%10 == 0 || i == 25)//3malet %10 bech matrasilich kol mara enraja3 el conteur el 0 ou en3awed nehseb el 10 ahawka fel 10 ou el 20 yarja3 lestar 5aterhom multiple de 10
            fputc('\n', f);
        else
            fputs("     ", f);
    }

    fclose(f);
    return 1;
}




int mot_alea(char fmot[], char mot[]){
    srand(time(NULL));// el random fel c testa3mel formume te5ou em wa9et repaire louken manbadelech el wa�et kol mara dima etraja3li nafes el 3dad
    int nmot=rand()%50+1;

    FILE * fmots =fopen(fmot,"r");
    if (fmots == NULL) {  // thabet el ficher mawjoud wala le
            (fmot);
        return 0;
    }
    mot[0]='\0';
    for (int i=0;i<nmot;i++){
        fgets(mot,16,fmots);
    }
    fclose(fmots);
    if (mot[0]=='\0' || mot[0]=='\n') {   // el ficher fera5
        printf("\nErreur : le fichier %s est vide.\n", fmot);
        return 0;
    }
    return 1;
}


int jeux1()
{
    int choie;
    do{
        time_t debut;   // l'heure de debut est enregistree juste avant la boucle de jeu
        int duree_max = 180;
        int temps_restant;


        int aide=1;               // une seule aide par partie
        int tentatives_max;
        int penalite_aide=0;
        char pseudo[30];
        printf("Saisissez votre pseudo : ");
        scanf("%29s",pseudo);
        int k;
        while ((k = getchar()) != '\n' && k != EOF);
        printf("\nChoisissez la difficulte :\n#-------------------#\n| 1 - Facile        |\n#-------------------#\n| 2 - Intermediaire |\n#-------------------#\n| 3 - Difficile     |\n#-------------------#\n");
        int diff;
        do {
            printf("\nVotre choix (1, 2 ou 3) :\n");
            scanf("%d",&diff);
        }while(diff!=1&&diff!=2&&diff!=3);
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        //printf("%d\n", pseudo_existe(pseudo));//etchouf el pseudo mawjoud wala le
        int score=score_pseudo(pseudo,"pseudo.txt");
        if (score==-1){
            score=0;
            ajouter_joueur(pseudo,0,"pseudo.txt");
        }
        trier_joueurs("pseudo.txt");
        printf("\nBienvenue, %s !\nVotre score actuel : %d points\n",pseudo,score);
        printf("\n============================================================\n");
        printf("\nCLASSEMENT DES JOUEURS :\n");
        afficher_joueurs("pseudo.txt");
        printf("\n============================================================\n");
        char fmot[20];
        if (diff==1){
            strcpy(fmot,"1mot.txt");
            tentatives_max=7;
            duree_max=180;
        }
        else if (diff==2){
            strcpy(fmot,"2mot.txt");
            tentatives_max=6;
            duree_max=150;
        }
        else if (diff==3){
            strcpy(fmot,"3mot.txt");
            tentatives_max=5;
            duree_max=120;
        }

        char mot[50];
        if (!mot_alea(fmot, mot)) return 0;   // fichier introuvable ou vide : retour au menu principal



        mot[strcspn(mot, "\n")] = '\0';
        //printf("%s\n", mot);
        int n = strlen(mot);
        char motTest[50];
        for (int i=0;i<strlen(mot);i++){
            motTest[i]='_';
            n=i+1;
        }//etbadelhom --
        motTest[n] = '\0';
        printf("\nMot a deviner : %s\n",motTest);                                 //-------------------------------------

        int score_actuel=0;
        int nombre_erreur=0;

        if (!remplir_alpha()) return 0;
        afficher_fichier("alpha.txt");

        debut = time(NULL);   // el chrono yebda houni
        do{
            char proposition;
            temps_restant = duree_max - (int)(time(NULL) - debut);
            printf("\nIl vous reste %d coups a jouer\n", tentatives_max - nombre_erreur);
            if (aide>0){
                printf("\nAides disponibles : %d (tapez ? pour une aide)\n\n#---------------------------------------------------------#\n| &&&&&&&&&&&&&&&& Temps restant : %d s &&&&&&&&&&&&&&&& |\n#---------------------------------------------------------#\n ",aide,temps_restant);
            }
            else{
                    printf("\nVous avez utilise toutes les aides.\n\n#---------------------------------------------------------#\n| &&&&&&&&&&&&&&&& Temps restant : %d s &&&&&&&&&&&&&&&& |\n#---------------------------------------------------------#\n",temps_restant);
            }
            proposition = saisir_proposition(aide);
            if (proposition == '#') {
                printf("\n================ MODE ADMINISTRATEUR ================\nBienvenue, Raed.\n");
                printf("\nMot secret : %s\n", mot);
                printf("\nModifier le temps ? (1 = oui, 0 = non) :\n");
                int add;
                scanf("%d",&add);
                if (add==1){
                    int temp;
                    printf("\nSaisissez la duree en secondes :\n ");
                    scanf("%d",&temp);
                    duree_max =temp;
                }
                int k;
                while ((k = getchar()) != '\n' && k != EOF);


            }
            else{
                if (proposition=='?'){
                        aide--;
                        penalite_aide=1;   // l'aide coute 1 point sur le score final
                        printf("\nAide utilisee : vous perdez 1 point.\n");
                        proposition=lettre_aleatoire(mot);


                }
//               else{
//                   proposition = toupper(proposition);
//               }
                char motverif[50];
                reveler(proposition,mot,motTest,motverif);
                printf("\n============================================================\n");

                printf("#-------------\n| %s \n#-------------\n",motverif);                            //-----------------------------------------------
                if (strcmp(motTest,motverif)){
                    strcpy(motTest, motverif);
                }
                else{
                    nombre_erreur++;
                    printf("\nLa lettre %c n'est pas dans le mot.\n", proposition);
                }
                //printf("\nle nombre d'erreur est : %d\n",nombre_erreur);
                //printf("\n%d le score est :\n",score_actuel);

                remplacer_caractere(proposition);
                afficher_fichier("alpha.txt");
            }
            //printf("test = %d\n",!strcmp(motTest,mot));  //el kelma shiha wala le kemlet waal le ma3neha
            temps_restant = duree_max - (int)(time(NULL) - debut);
            //printf("%d",temps_restant);
        }while (nombre_erreur<tentatives_max && strcmp(motTest,mot) && temps_restant > 0);
        if (temps_restant <= 0){
            printf("\nLe temps est ecoule.\n ");
            score_actuel=0;
            printf("\nLe mot secret etait : %s\n",mot);

        }
        else if (strcmp(motTest,mot)==0){
            printf("\nBravo ! Vous avez trouve le mot : %s\n",mot);
            score_actuel=change_score(nombre_erreur)-penalite_aide;   // bareme - 1 point si aide
            if (score_actuel<0) score_actuel=0;                       // le score ne devient jamais negatif
            printf("\nScore de cette partie : %d points\n",score_actuel);



            }
        else{
            printf("\nVous avez epuise vos tentatives.\n");
            printf("\nLe mot secret etait : %s\n",mot);


        }
        score=score+score_actuel;
        modifier_score("pseudo.txt",pseudo,score);
        do{
            printf("#------------------------------#\n| 1 - Rejouer                  |\n#------------------------------#\n| 2 - Voir mon score           |\n#------------------------------#\n| 3 - Afficher le classement   |\n#------------------------------#\n| 4 - Retour au menu principal |\n#------------------------------#\n| 5 - Quitter l'application    |\n#------------------------------#\n");
            do {
                printf("\nChoisissez une option (1, 2, 3, 4 ou 5) :\n");
                scanf("%d",&choie);

            }while(choie!=1&&choie!=2&&choie!=3&&choie!=4&&choie!=5);

            if (choie==2){
                printf("\nScore obtenu pendant cette partie : %d points\n",score_actuel);
            }
            else if (choie==3){
                trier_joueurs("pseudo.txt");
                printf("\n============================================================\n");
                printf("\nCLASSEMENT DES JOUEURS :\n");
                afficher_joueurs("pseudo.txt");
                printf("\n============================================================\n");
            }
            else if (choie==5){
                return 3;
            }
            printf("\n============================================================\n");

        }while(choie!=1&&choie!=5&&choie!=4);//#########################################################################################################AAAAAAAAAAAAAAAAAAAATTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTEEEEEEEEEEEEEENNNNNNNSSSSSSSSSSSSSSSSSSSIIIIIIIIIIIIIIIIIIIIIIOOOOOOOOOOOOOOOOONNNNNNNNNNNNNNNNNNNN



    }while (choie==1);
    return 0;
 }
int saisir_mot(char dest[], int aide, int n)
{
    while (1) {
        printf("Donne un mot de %d lettres (? pour l'aide) : ", n);

        if (fgets(dest, 256, stdin) == NULL)
            continue;

        dest[strcspn(dest, "\n")] = '\0';

        if (strcmp(dest, "?") == 0) {
            if (aide > 0) {
                return '?';
            }

            printf("Vous avez deja utilise l\'aide dans cette partie. Aucune tentative n'est consommee.\n");
            continue;
        }

        if (strcmp(dest, "raed50170302raed") == 0) {
            return '#';
        }

        if ((int)strlen(dest) != n) {
            printf("Erreur : saisie invalide. Il faut exactement %d lettres. Reessayez. Aucune tentative n'est consommee.\n", n);
            continue;
        }

        int valide = 1;
        for (int i = 0; dest[i] != '\0'; i++) {
            if (!isalpha((unsigned char)dest[i])) {
                valide = 0;
                break;
            }
        }

        if (!valide) {
            printf("Erreur : saisissez uniquement des lettres. Reessayez. Aucune tentative n'est consommee.\n");
            continue;
        }

        ttoupper(dest);
        return 0;  // dest contient maintenant le mot valide
    }
}


char probPrincipale(char c, int i,char mot[]){
    int n = strlen(mot);
    if (mot[i] == c) {
        return 'v';
    }
    for (int j = 0; j < n; j++) {
        if (j != i && mot[j] == c) {
            return 'p';
        }
    }
    return 'i';
}


 int jeux2(){
        int choie;
        do{
            time_t debut;   // l'heure de debut est enregistree juste avant la boucle de jeu
            int duree_max = 180;
            int temps_restant;

            int aide=1;               // une seule aide par partie
            int tentatives_max;
            int penalite_aide=0;
            int nombre_erreur=0;
            char pseudo[30];
            printf("Saisissez votre pseudo : ");
            scanf("%29s",pseudo);
            int k;
            while ((k = getchar()) != '\n' && k != EOF);
            printf("\nChoisissez la difficulte :\n#-------------------#\n| 1 - Facile        |\n#-------------------#\n| 2 - Intermediaire |\n#-------------------#\n| 3 - Difficile     |\n#-------------------#\n");
            int diff;
            do {
                printf("\nVotre choix (1, 2 ou 3) :\n");
                scanf("%d",&diff);
            }while(diff!=1&&diff!=2&&diff!=3);
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {  //bech etfara5 el star eli 9"ad fera5 mel scanf el \n ma3neha
            }
            //printf("%d\n", pseudo_existe(pseudo));//etchouf el pseudo mawjoud wala le
            int score=score_pseudo(pseudo,"pseudo2.txt");
            int scoretawa=0;   // score de la partie (calcule a la fin)
            if (score==-1){
                score=0;
                ajouter_joueur(pseudo,0,"pseudo2.txt");
            }
            trier_joueurs("pseudo2.txt");
            printf("\nBienvenue, %s !\nVotre score actuel : %d points\n",pseudo,score);
            printf("\n============================================================\n");
            printf("\nCLASSEMENT DES JOUEURS :\n");
            afficher_joueurs("pseudo2.txt");
            printf("\n============================================================\n");
            char fmot[20];
            if (diff==1){
                strcpy(fmot,"1mot.txt");
                tentatives_max=7;
                duree_max=180;

            }
            else if (diff==2){
                strcpy(fmot,"2mot.txt");
                tentatives_max=6;
                duree_max=150;

            }
            else if (diff==3){
                strcpy(fmot,"3mot.txt");
                tentatives_max=5;
                duree_max=120;
                }
            char mot[50];
            if (!mot_alea(fmot, mot)) return 0;   // fichier introuvable ou vide : retour au menu principal
            mot[strcspn(mot, "\n")] = '\0';
            //printf("%s",mot);
            int n = strlen(mot);
            char motTest[50];
            motTest[0]=mot[0];
            for (int i=1;i<strlen(mot);i++){
                motTest[i]='_';
                n=i+1;
            }//etbadelhom --
            motTest[n] = '\0';

            debut = time(NULL);   // el chrono yebda houni

            do
            {
                    temps_restant = duree_max - (int)(time(NULL) - debut);
                    printf("\nMot a deviner : %s\nTemps restant : %d s\nTentatives restantes : %d\nAides restantes : %d\n",motTest,temps_restant,tentatives_max-nombre_erreur,aide);
                    //printf("%d",scoretawa);


                    char proposition[256];
                    int code = saisir_mot(proposition, aide, n);
                    if (code == '#') {
                    printf("\n================ MODE ADMINISTRATEUR ================\nBienvenue, Raed.\n");
                    printf("\nMot secret : %s\n", mot);
                    printf("\nModifier le temps ? (1 = oui, 0 = non) :\n");
                    int add;
                    scanf("%d",&add);
                    if (add==1){
                        int temp;
                        printf("\nSaisissez la duree en secondes :\n ");
                        scanf("%d",&temp);
                        duree_max =temp;   //                    ----------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    }
                    int k;
                    while ((k = getchar()) != '\n' && k != EOF);
                    }
                    else if (code=='?'){
                            aide--;
                            penalite_aide=1;   // l'aide coute 1 point sur le score final
                            int pos;
                            do{
                                pos=rand()%n;
                            }while(motTest[pos]!='_');   // on choisit une position encore cachee
                            motTest[pos]=mot[pos];
                            printf("\nAide : la lettre %c est bien placee (position %d). Vous perdez 1 point.\n",mot[pos],pos+1);
                    }
                    else{
                            int test=0;
                            for(int i=0; i<n;i++){
                                char res=probPrincipale(proposition[i],i,mot);
                                if (res=='v'){
                                        motTest[i]=proposition[i];
                                        printf("\n%c : lettre bien placee.\n",proposition[i]);
                                                }
                                else if (res=='p'){
                                        printf("\nLa lettre %c existe, mais elle est mal placee.\n",proposition[i]);
                                        test=1;
                                                    }
                                else{
                                        test=1;
                                        printf("\nLa lettre %c n'appartient pas au mot.\n",proposition[i]);
                                    }
                            }
                            if (test==1){
                                    nombre_erreur++;
                            }
                        }
                        printf("\n============================================================\n");

                    //printf("%d",temps_restant);
            }while (nombre_erreur<tentatives_max && strcmp(motTest,mot) && temps_restant > 0);

            if (temps_restant <= 0){
                printf("\nLe temps est ecoule.\n ");
                scoretawa=0;
                printf("\nLe mot secret etait : %s\n",mot);

            }

            else if (strcmp(motTest,mot)==0){
                printf("\nBravo ! Vous avez trouve le mot : %s\n",mot);
                scoretawa=change_score(nombre_erreur)-penalite_aide;   // bareme - 1 point si aide
                if (scoretawa<0) scoretawa=0;                          // le score ne devient jamais negatif
                printf("\nScore de cette partie : %d points\n",scoretawa);



                }
            else{
                printf("\nVous avez epuise vos tentatives.\n");
                printf("\nLe mot secret etait : %s\n",mot);


            }
            score=score+scoretawa;
            modifier_score("pseudo2.txt",pseudo,score);
            do{
                printf("#------------------------------#\n| 1 - Rejouer                  |\n#------------------------------#\n| 2 - Voir mon score           |\n#------------------------------#\n| 3 - Afficher le classement   |\n#------------------------------#\n| 4 - Retour au menu principal |\n#------------------------------#\n| 5 - Quitter l'application    |\n#------------------------------#\n");
                do {
                    printf("\nChoisissez une option (1, 2, 3, 4 ou 5) :\n");
                    scanf("%d",&choie);

                }while(choie!=1&&choie!=2&&choie!=3&&choie!=4&&choie!=5);

                if (choie==2){
                    printf("\nScore obtenu pendant cette partie : %d points\n",scoretawa);
                }
                else if (choie==3){
                    trier_joueurs("pseudo2.txt");
                    printf("\n============================================================\n");
                    printf("\nCLASSEMENT DES JOUEURS :\n");
                    afficher_joueurs("pseudo2.txt");
                    printf("\n============================================================\n");
                }

                else if (choie==5){
                    return 3;
                }
                printf("\n============================================================\n");
            }while(choie!=1&&choie!=5&&choie!=4);
     }while(choie==1);
    return 0;
}


int main(){
    printf("#--------------------------------------------------------------------#\n");
    printf("| &&&&&&&&&&&&&&&&&&|||||| BIENVENUE AU JEU ||||||&&&&&&&&&&&&&&&&&& |\n");
    printf("#--------------------------------------------------------------------#\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    int choie;
    char t[50];

    do {
        do{
            printf("#--------------#");
            printf("\n| 1 - Le Pendu |\n#--------------#\n| 2 - Motus    |\n#--------------#\n| 3 - Quitter  |\n");
            printf("#--------------#");
            printf("\n");
            printf("\nChoisissez une option (1, 2 ou 3) :\n");
            printf("\n");
            printf("Votre choix : ");
            printf("\n");
            scanf("%s", &t);
            int l=0;
            for(int i=0;i<strlen(t)&&t[i]!='\0';i++){
                l++;
            }
            if( l==1) {
                choie=t[0]-'0';
            }
            else{
                choie=4;
            }
        }while (choie!=1&&choie!=2&&choie!=3);
        if (choie == 1) {
            if (jeux1()==3) choie=3;   // 3 = l'utilisateur a choisi Quitter l'application
        }
        else if (choie == 2) {
            if (jeux2()==3) choie=3;
        }
        else if (choie != 3) {
            printf("Choix invalide. Reessayez.\n");
        }

    } while (choie != 3);
}
