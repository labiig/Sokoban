#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//Déclaration des constantes
#define taille 12
#define haut 'z'
#define bas 's'
#define gauche 'q'
#define droite 'd'
#define abandonner 'x'
#define recommencer 'r'
#define zoomPlus '+'
#define zoomMoins '-'
#define back 'u'
#define hautTabSC 'h'
#define basTabSC 'b'
#define gaucheTabSC 'g'
#define droiteTabSC 'd'
#define hautTabAC 'H'
#define basTabAC 'B'
#define gaucheTabAC 'G'
#define droiteTabAC 'D'
typedef char t_plateau[taille][taille];
typedef char t_tabDeplacement[1000];
const char mur = '#';
const char caisse = '$';
const char cible = '.';
const char sokoban = '@';
const char vide = ' ';
const char ssc = '+';
const char csc = '*';
const int minZoom = 1;
const int maxZoom = 3;

//Déclaration des procédures
void charger_partie(t_plateau plateau, char fichier[]);
void enregistrer_partie(t_plateau plateau, char fichier[]);
void afficher_entete(int deplacements, char fichier[]);
void afficher_plateau(t_plateau plateauJ,int zoom, char fichier[]);
void copy_plateau(t_plateau plateau, t_plateau nouveauPlateau);
void deplacer(t_plateau plateau,
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse);
void position_joueur(t_plateau plateauJ, int *ligJ, int *colJ);
bool gagne(t_plateau plateauJ);
void jeu(t_plateau plateau,
     t_plateau plateauJ, int *ligJ, int *colJ, char Niveau[20]);
void abandonner_partie(t_plateau plateauJ, char Niveau[20]);
void deplacer_cible(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse);
void deplacer_vide(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse);
void deplacer_caisse(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse);
void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]);
void annuler_deplacement(t_plateau plateauJ);
void recommencer_partie(t_plateau plateau, 
     t_plateau plateauJ, int ligJ, int colJ, char Niveau[20]);
void undo(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabdeplacements, int *ligJ, int *colJ, int *deplacements);
void remplissage_tableau(t_tabDeplacement tabdeplacements, int x, int y, int deplacements, char touche, bool bougerCaisse);
void deplacer_undo_ac(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, 
     int x, int y, int *ligJ, int *colJ, int *deplacements);
void deplacer_undo_sc(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, 
     int x, int y, int *ligJ, int *colJ, int *deplacements);
void zooming(int *zoom, char touche);

int kbhit(){
	// la fonction retourne :
	// 1 si un caractere est present
	// 0 si pas de caractere présent
	int unCaractere=0;
	struct termios oldt, newt;
	int ch;
	int oldf;

	// mettre le terminal en mode non bloquant
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

	ch = getchar();

	// restaurer le mode du terminal
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	fcntl(STDIN_FILENO, F_SETFL, oldf);

	if(ch != EOF){
		ungetc(ch, stdin);
		unCaractere=1;
	} 
	return unCaractere;
}

int main(){
    //Déclaration des variables
    char Niveau[20];
    t_plateau plateau;
    t_plateau plateauJ;
    int ligJ;
    int colJ;
    //Choix du niveau
    printf("Quel niveau voulez-vous jouer ? (Exemple : 'niveau_.sok') : ");
    scanf("%s", Niveau);
    //Lancement du jeu
    jeu(plateau, plateauJ, &ligJ, &colJ, Niveau);
}

void jeu(t_plateau plateau,
     t_plateau plateauJ, int *ligJ, int *colJ, char Niveau[20]){
    //Déclaration et initialisation des nouvelles variables
    t_tabDeplacement tabDeplacements;
    bool partieGagnee = true;
    char touche = '\0';
    char enregDep = '\0';
    char ficDep[25];
    int deplacements = 0;
    int zoom = 1;
    bool bougerCaisse;
    //Chargement de la partie, copie du plateau et affichage du plateau
    charger_partie(plateau, Niveau);
    copy_plateau(plateau, plateauJ);
    position_joueur(plateauJ, ligJ, colJ);
    system("clear");
    afficher_entete(deplacements, Niveau);
    afficher_plateau(plateauJ, zoom, Niveau);
    //Boucle pour jouer jusqu'à avoir gagné
    while (partieGagnee){
        if (kbhit()){
            touche = getchar();
            //Tests pour savoir quelle touche est tapée
            switch(touche){
                case haut :
                    deplacer(plateau, plateauJ, tabDeplacements, -1, 0, ligJ, colJ, &deplacements, touche, &bougerCaisse);
                    break;
                case bas :
                    deplacer(plateau, plateauJ, tabDeplacements, 1, 0, ligJ, colJ, &deplacements, touche, &bougerCaisse);
                    break;
                case droite :
                    deplacer(plateau, plateauJ, tabDeplacements, 0, 1, ligJ, colJ, &deplacements, touche, &bougerCaisse);
                    break;
                case gauche :
                    deplacer(plateau, plateauJ, tabDeplacements, 0, -1, ligJ, colJ, &deplacements, touche, &bougerCaisse);
                    break;
                case recommencer : 
                    recommencer_partie(plateau, plateauJ, *ligJ, *colJ, Niveau);
                    break;
                case abandonner : 
                    abandonner_partie(plateauJ, Niveau);
                    break;
                case zoomPlus :
                    zooming(&zoom, touche);
                    break;
                case zoomMoins :
                    zooming(&zoom, touche);
                    break;
                case back :
                    undo(plateau, plateauJ, tabDeplacements, ligJ, colJ, &deplacements);
                    break;
            }
            //Affichage du plateau avec les modifications portées par le joueur
            system("clear");
            afficher_entete(deplacements, Niveau);
            afficher_plateau(plateauJ, zoom, Niveau);
            //Test pour savoir si le joueur a gagné
            if (gagne(plateauJ) == true){
                partieGagnee = false;
                printf("Vous avez gagné en %d déplacements, bravo !\n", deplacements);
                printf("Voulez-vous enregistrer vos déplacements ? (o/n)");
                scanf("%s", &enregDep);
                if (enregDep == 'O' || enregDep == 'o'){
                    printf("Entrez le nom du fichier .dep : ");
                    scanf("%s", ficDep);
                    enregistrer_deplacements(tabDeplacements, deplacements, ficDep);
                }
            }
        }
    }
}

void zooming(int *zoom, char touche){
    //test si c'est un zoom + ou un zoom -
    if (touche == zoomPlus){
        //si c'est zoom +, alors incrémentation du zoom
        if (minZoom <= *zoom && *zoom < maxZoom){
            *zoom += 1;
        }
    }
    else {
        //sinon, décrémentation
        if (minZoom < *zoom && *zoom <= maxZoom){
            *zoom -= 1;
        }
    }
    
}

void recommencer_partie(t_plateau plateau, 
    t_plateau plateauJ, int ligJ, int colJ, char Niveau[20]){
    char reco = '\0';
    printf("Voulez-vous vraiment recommencer la partie ? (o/n) : ");
    scanf("%c", &reco);
    if (reco == 'o'){
        jeu(plateau, plateauJ, &ligJ, &colJ, Niveau);
    }
}

void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]){
    FILE * f;

    f = fopen(fic, "w");
    fwrite(t,sizeof(char), nb, f);
    fclose(f);
}

void position_joueur(t_plateau plateauJ, int *ligJ, int *colJ){
    //parcours des différentes lignes et colonnes du plateau pour trouver la position du joueur
    for (int ligne = 0; ligne < taille; ligne++){
        for (int colonne = 0; colonne < taille; colonne++){
            if (plateauJ[ligne][colonne] == sokoban || plateauJ[ligne][colonne] == ssc){
                *ligJ = ligne;
                *colJ = colonne;
            }
        } 
    }
}

void abandonner_partie(t_plateau plateauJ, char Niveau[20]){
    //Déclaration des variables
    char sauvegarder;
    char nvNiveau[50];
    //Demande à l'utilisateur si il veut sauvegarder la partie
    printf("Voulez-vous sauvegarder le niveau ? (o/n) : ");
    scanf("%s", &sauvegarder);
    //si oui, alors on enregistre en demandant un nom de fichier
    if (sauvegarder == 'o'){
        printf("Comment voulez-vous nommer le fichier (.sok) : ");
        scanf("%50s", nvNiveau);
        enregistrer_partie(plateauJ, nvNiveau);
    }
    system("clear");
    //On rappelle le main pour lui demander à quel niveau il veut jouer
    main();
}

void charger_partie(t_plateau plateau, char fichier[]){
    FILE * f;
    char finDeLigne;

    f = fopen(fichier, "r");
    if (f==NULL){
        printf("ERREUR SUR FICHIER\n");
        exit(EXIT_FAILURE);
    } else {
        for (int ligne=0 ; ligne<taille ; ligne++){
            for (int colonne=0 ; colonne<taille ; colonne++){
                fread(&plateau[ligne][colonne], sizeof(char), 1, f);
            }
            fread(&finDeLigne, sizeof(char), 1, f);
        }
        fclose(f);
    }
}

bool gagne(t_plateau plateauJ){
    //Parcours des lignes et caractères du tableau
    for (int ligne = 0; ligne < taille; ligne++){
        for (int colonne = 0; colonne < taille; colonne++){
            //test si le caractère est une cible ou un joueur sur cible
            if (plateauJ[ligne][colonne] == cible || plateauJ[ligne][colonne] == ssc){
                //si c'en est un, return false car il n'a pas gagné
                return false;
            }
        }
    }
    //sinon return true, il a gagné
    return true;
}

void copy_plateau(t_plateau plateau, t_plateau plateauJ){
    //copie du plateau initial en parcourant les caractères et en les transposant dans le plateau de jeu
    for (int ligne = 0; ligne < taille; ligne++){
        for (int colonne = 0; colonne < taille; colonne++){
            plateauJ[ligne][colonne] = plateau[ligne][colonne];
        }
    }
}

void enregistrer_partie(t_plateau plateau, char fichier[]){
    FILE * f;
    char finDeLigne='\n';
    f = fopen(fichier, "w");
    for (int ligne=0 ; ligne<taille ; ligne++){
        for (int colonne=0 ; colonne<taille ; colonne++){
            fwrite(&plateau[ligne][colonne], sizeof(char), 1, f);
        }
        fwrite(&finDeLigne, sizeof(char), 1, f);
    }
    fclose(f);
}

void afficher_entete(int deplacements, char fichier[]){
    //Affichage de l'entête avec les différentes touches
    system("clear");
    printf("Déplacements :\n\tHaut : z\n\tBas : s\n\tGauche : q\n\tDroite : d\nRecommencer : r\nAbandonner : x\n");
    printf("-----------------------------\nNom du niveau : %s\n", fichier);
    printf("-----------------------------\nDéplacements : %d\n-----------------------------\n\n", deplacements);
}

bool ligne_vide(t_plateau plateauJ, int lig){
    //parcours du tableau et test si la ligne est vide
    for (int x = 0; x < taille; x++)
    {
        if (plateauJ[lig][x] != ' '){
            return true;
        }
    }
    return false;
}

void afficher_plateau(t_plateau plateauJ, int zoom, char fichier[]){
    //parcours du plateau
    for(int lig = 0; lig < taille; lig++){
        //multiplication de l'affichage des lignes (zoom)
        for (int j = 0; j < zoom; j++){
            if (ligne_vide(plateauJ, lig) == true){
                for(int col = 0; col < taille; col++){
                    //multiplication de l'affichage des colonnes (zoom)
                    for (int i = 0; i < zoom; i++){
                        //affichage d'une simple caisse si le caractère est une caisse sur cible
                        if (plateauJ[lig][col] == csc){
                            printf("%c", caisse);
                        }
                        //affichage d'un simple sokoban si le caractère est un sokoban sur cible
                        else if (plateauJ[lig][col] == ssc){
                            printf("%c", sokoban);
                        }
                        //sinon affichage du caractère
                        else{
                            printf("%c", plateauJ[lig][col]);
                        }
                    }
                }
            }
            else{
                break;
            }
        //retour à la ligne pour afficher la ligne suivante
        printf("\n");
        }
    }
}

void deplacer(t_plateau plateau,
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, 
     int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse){
    //Déplacements si la case suivante est différente d'un mur
    if (plateauJ[*ligJ + x][*colJ + y] != mur){
        //Déplacements si la case suivante est une caisse ou caisse sur cible
        if (plateauJ[*ligJ + x][*colJ + y] == caisse 
            || plateauJ[*ligJ + x][*colJ + y] == csc){
            deplacer_caisse(plateau, plateauJ, tabDeplacements, x, y, ligJ, colJ, deplacements, touche, bougerCaisse);
        }
        //Déplacements si la case suivante est vide
        else if (plateauJ[*ligJ + x][*colJ + y] == vide){
            deplacer_vide(plateau, plateauJ, tabDeplacements, x, y, ligJ, colJ, deplacements, touche, bougerCaisse);
        }
        //Déplacements si la case suivante est une cible
        else if (plateau[*ligJ + x][*colJ + y] == cible 
            || plateau[*ligJ + x][*colJ + y] == csc){
                    deplacer_cible(plateau, plateauJ, tabDeplacements, x, y, ligJ, colJ, deplacements, touche, bougerCaisse);          
        }
    }
}

void deplacer_cible(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse){
        //test si la case sur laquelle est le joueur est une cible ou une caisse sur cible depuis le plateau initial
        *ligJ += x;
        *colJ += y;
        remplissage_tableau(tabDeplacements, x, y, *deplacements, touche, false);
        (*deplacements)++;
        if (plateau[*ligJ - x][*colJ - y] == cible || plateau[*ligJ - x][*colJ - y] == csc){
            plateauJ[*ligJ][*colJ] = ssc;
            plateauJ[*ligJ - x][*colJ - y] = cible;
        }
        //sinon c'est vide
        else{
            plateauJ[*ligJ][*colJ] = ssc;
            plateauJ[*ligJ - x][*colJ - y] = vide;
        }
}

void deplacer_vide(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse){
        *ligJ += x;
        *colJ += y;
        remplissage_tableau(tabDeplacements, x, y, *deplacements, touche, false);
        (*deplacements)++;
        //test si la case sur laquelle est le joueur est vide depuis le plateau initial
        if (plateau[*ligJ - x][*colJ - y] == cible || plateau[*ligJ - x][*colJ - y] == csc){
            plateauJ[*ligJ][*colJ] = sokoban;
            plateauJ[*ligJ - x][*colJ - y] = cible;
        }
        //sinon, c'est vide
        else {
            plateauJ[*ligJ][*colJ] = sokoban;
            plateauJ[*ligJ - x][*colJ - y] = vide;
        }
}

void deplacer_caisse(t_plateau plateau,
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements, char touche, bool *bougerCaisse){
        if (plateauJ[*ligJ + 2 * x][*colJ + 2 * y] != caisse && 
                plateauJ[*ligJ + 2 * x][*colJ + 2 * y] != csc && plateauJ[*ligJ + 2 * x][*colJ + 2 * y] != mur){
                *ligJ += x;
                *colJ += y;
                remplissage_tableau(tabDeplacements, x, y, *deplacements, touche, true);
                (*deplacements)++;
                //test si la case après la caisse est une cible
                if (plateauJ[*ligJ + x][*colJ + y] == cible){
                    //test si la case suivante est une cible
                    if (plateau[*ligJ][*colJ] == cible){
                        plateauJ[*ligJ][*colJ] = ssc;
                        plateauJ[*ligJ + x][*colJ + y] = csc;
                        //test si la case actuelle est une cible ou caisse sur cible
                        if (plateau[*ligJ - x][*colJ - y] == cible || plateau[*ligJ - x][*colJ - y] == csc){
                            plateauJ[*ligJ - x][*colJ - y] = cible;
                        }
                        else{
                            plateauJ[*ligJ - x][*colJ - y] = vide;
                        }
                    }
                    //test si la case suivante est vide
                    else {
                        plateauJ[*ligJ][*colJ] = sokoban;
                        plateauJ[*ligJ + x][*colJ + y] = csc;
                        //test si la case actuelle est une cible ou caisse sur cible
                        if (plateau[*ligJ - x][*colJ - y] == cible || plateau[*ligJ - x][*colJ - y] == csc){
                            plateauJ[*ligJ - x][*colJ - y] = cible;
                        }
                        else{
                            plateauJ[*ligJ - x][*colJ - y] = vide;
                        }
                    }
                }
                //test si la case après la caisse est vide
                else if (plateauJ[*ligJ + x][*colJ + y] == vide){
                    plateauJ[*ligJ][*colJ] = sokoban;
                    plateauJ[*ligJ + x][*colJ + y] = caisse;
                    //test si la case actuelle est une cible ou caisse sur cible
                    if (plateau[*ligJ - x][*colJ - y] == cible || plateau[*ligJ - x][*colJ - y] == csc){
                        plateauJ[*ligJ - x][*colJ - y] = cible;
                    }
                    else{
                        plateauJ[*ligJ - x][*colJ - y] = vide;
                    }
                }
    }
}

void remplissage_tableau(t_tabDeplacement tabDeplacements, int x, int y, int deplacements, char touche, bool bougerCaisse){
    if (bougerCaisse == false){
        if (touche == haut){
            tabDeplacements[deplacements] = hautTabSC;
        }
        else if (touche == bas){
            tabDeplacements[deplacements] = basTabSC;
        }
        else if (touche == gauche){
            tabDeplacements[deplacements] = gaucheTabSC;
        }
        else if (touche == droite){
            tabDeplacements[deplacements] = droiteTabSC;
        }
    }
    else if(bougerCaisse == true){
        if (touche == haut){
            tabDeplacements[deplacements] = hautTabAC;
        }
        else if (touche == bas){
            tabDeplacements[deplacements] = basTabAC;
        }
        else if (touche == gauche){
            tabDeplacements[deplacements] = gaucheTabAC;
        }
        else if (touche == droite){
            tabDeplacements[deplacements] = droiteTabAC;
        }
    }
}

void undo(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int *ligJ, int *colJ, int *deplacements){
        if (*deplacements > 0){
            (*deplacements)--;
        }
        switch (tabDeplacements[*deplacements])
        {
        case hautTabSC :
            deplacer_undo_sc(plateau, plateauJ, tabDeplacements, -1, 0, ligJ, colJ, deplacements);
            break;
        case basTabSC : 
            deplacer_undo_sc(plateau, plateauJ, tabDeplacements, 1, 0, ligJ, colJ, deplacements);
            break;
        case droiteTabSC :
            deplacer_undo_sc(plateau, plateauJ, tabDeplacements, 0, 1, ligJ, colJ, deplacements);
            break;
        case gaucheTabSC :
            deplacer_undo_sc(plateau, plateauJ, tabDeplacements, 0, -1, ligJ, colJ, deplacements);
            break;
        case hautTabAC :
            deplacer_undo_ac(plateau, plateauJ, tabDeplacements, -1, 0, ligJ, colJ, deplacements);
            break;
        case basTabAC :
            deplacer_undo_ac(plateau, plateauJ, tabDeplacements, 1, 0, ligJ, colJ, deplacements);
            break;
        case droiteTabAC :
            deplacer_undo_ac(plateau, plateauJ, tabDeplacements, 0, 1, ligJ, colJ, deplacements);
            break;
        case gaucheTabAC :
            deplacer_undo_ac(plateau, plateauJ, tabDeplacements, 0, -1, ligJ, colJ, deplacements);
            break;
        default:
            break;
        }
        tabDeplacements[*deplacements] = ' ';
     }

//fonction undo avec une caisse
void deplacer_undo_ac(t_plateau plateau, 
    t_plateau plateauJ, t_tabDeplacement tabDeplacements, 
    int x, int y, int *ligJ, int *colJ, int *deplacements){
        //décrémentation de la position du joueur
        *ligJ -= x;
        *colJ -= y;
        //test si le joueur revient sur une cible
        if (plateau[*ligJ][*colJ] == cible || plateau[*ligJ][*colJ] == ssc 
            || plateau[*ligJ][*colJ] == csc){
            plateauJ[*ligJ][*colJ] = ssc;
            //test si la caisse revient sur une cible
            if (plateau[*ligJ + x][*colJ + y] == cible || plateau[*ligJ + x]
                [*colJ + y] == ssc || plateau[*ligJ + x][*colJ + y] == csc){
                plateauJ[*ligJ + x][*colJ + y] = csc;
                //test sur ce qu'il se trouve après la caisse
                if (plateau[*ligJ + 2 * x][*colJ + 2 * y] == cible || plateau[*ligJ + 2 * x]
                    [*colJ + 2 * y] == ssc || plateau[*ligJ + 2 * x][*colJ + 2 * y] == csc){
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = cible;
                }
                else {
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = vide;
                }
            }
            //sinon, caisse simple
            else {
                plateauJ[*ligJ + x][*colJ + y] = caisse;
                if (plateau[*ligJ + 2 * x][*colJ + 2 * y] == cible || plateau[*ligJ + 2 * x]
                    [*colJ + 2 * y] == ssc || plateau[*ligJ + 2 * x][*colJ + 2 * y] == csc){
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = cible;
                }
                else {
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = vide;
                }
            }
        }
        //sinon, sokoban simple
        else{
            plateauJ[*ligJ][*colJ] = sokoban;
            if (plateau[*ligJ + x][*colJ + y] == cible || plateau[*ligJ + x]
                [*colJ + y] == ssc || plateau[*ligJ + x][*colJ + y] == csc){
                plateauJ[*ligJ + x][*colJ + y] = csc;
                if (plateau[*ligJ + 2 * x][*colJ + 2 * y] == cible || plateau[*ligJ + 2 * x]
                    [*colJ + 2 * y] == ssc || plateau[*ligJ + 2 * x][*colJ + 2 * y] == csc){
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = cible;
                }
                else {
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = vide;
                }
            }
            else {
                plateauJ[*ligJ + x][*colJ + y] = caisse;
                if (plateau[*ligJ + 2 * x][*colJ + 2 * y] == cible || plateau[*ligJ + 2 * x]
                    [*colJ + 2 * y] == ssc || plateau[*ligJ + 2 * x][*colJ + 2 * y] == csc){
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = cible;
                }
                else {
                    plateauJ[*ligJ + 2 * x][*colJ + 2 * y] = vide;
                }
            }
        }
    }

//fonction undo sans caisse
void deplacer_undo_sc(t_plateau plateau, 
     t_plateau plateauJ, t_tabDeplacement tabDeplacements, int x, int y, int *ligJ, int *colJ, int *deplacements){
        //décrémentation de la position du joueur
        *ligJ -= x;
        *colJ -= y;
        //test si le joueur revient sur une cible
        if (plateau[*ligJ][*colJ] == cible || plateau[*ligJ][*colJ] == ssc 
            || plateau[*ligJ][*colJ] == csc){
            plateauJ[*ligJ][*colJ] = ssc;
            //test sur ce qu'il se trouve après la caisse
            if (plateau[*ligJ + x][*colJ + y] == cible || plateau[*ligJ + x]
                [*colJ + y] == ssc || plateau[*ligJ + x][*colJ + y] == csc){
                plateauJ[*ligJ + x][*colJ + y] = cible;
            }
            else {
                plateauJ[*ligJ + x][*colJ + y] = vide;
            }
        }
        //sinon sokoban
        else{
            plateauJ[*ligJ][*colJ] = sokoban;
            if (plateau[*ligJ + x][*colJ + y] == cible || plateau[*ligJ + x]
                [*colJ + y] == ssc || plateau[*ligJ + x][*colJ + y] == csc){
                plateauJ[*ligJ + x][*colJ + y] = cible;
            }
            else {
                plateauJ[*ligJ + x][*colJ + y] = vide;
            }
        }
    }