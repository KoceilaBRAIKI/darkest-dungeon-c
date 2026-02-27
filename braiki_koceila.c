#include <stdio.h>  // Pour printf, scanf, fgets, FILE, fopen, fclose...
#include <stdlib.h> // Pour malloc, free
#include <string.h> // Pour strcpy, strcmp, strlen, memcmp...
#include <strings.h>
#include <time.h> // Pour rand, srand

#define nb_classes 4    // Nombre de classes de personnages

// Structure pour les classes de personnages
typedef struct {
    char* nom;
    int att;      // Points d'attaque
    int def;      // Points de défense
    int HPmax;      // Points de vie maximum
    int rest; // Points de restauration
} Classe;

// Structure pour les personnages
typedef struct Personnage {
    char* nom;
    Classe classe;           // Classe du personnage
    int HP;        // Points de vie actuels
    int str;              // Niveau de stress
    int nbcomb;          // Nombre de combats effectués
    struct Accessoire* acc1; // Premier accessoire
    struct Accessoire* acc2; // Deuxième accessoire
} Personnage;

// Pour la liste chaînée des personnages
typedef struct prs{
    Personnage* personnage; 
    struct prs* suivant;    
} prs,*MesPersonnages, *PersonnageDispo, *taverne, *sanitarium;

// Structure pour les ennemis
typedef struct {
    char* nom;         // Nom de l'ennemi
    int niveau;       // Niveau de l'ennemi
    int attenn;       // Points d'attaque physique
    int defenn;       // Points de défense
    int HPenn;  // Points de vie actuels
    int attstrenn; // Points d'attaque de stress
} Ennemi;

// Pour la liste chaînée des ennemis
typedef struct EnnemiDispo {
    Ennemi* ennemi;
    struct EnnemiDispo* suivant;
} EnnemiDispo, *ennemiDispo;

// Pour la liste chaînée des accessoires
typedef struct Accessoire {
    char* nom;       // Nom de l'accessoire
    int attbonus;  // Bonus d'attaque
    int defbonus;   // Bonus de défense
    int HPbonus;    // Bonus de points de vie
    int restbonus;  // Bonus de restauration
    int prix; // prix d'achat
    int strred; // Réduction des attaques de stress
} Accessoire;

// Pour la liste chaînée des accessoires
typedef struct AccessoireDispo {
    Accessoire* accessoire;
    struct AccessoireDispo* suivant;
} AccessoireDispo, *roulotte;

// fonction pour créer un personnage
Personnage* creer_personnage(const char* nom, Classe classe){
    Personnage* nouveau = malloc(sizeof(Personnage));
    if (nouveau == NULL) { // Si l'allocation échoue
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        printf("Erreur d'allocation mémoire1\n");
        //exit(1);
    }
    nouveau->nom = malloc(strlen(nom) + 1); // +1 pour le caractère nul"\0"
    if (nouveau->nom == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour le nom\n");
        free(nouveau);
        return NULL;
    }
    strcpy(nouveau->nom, nom);   // Copie du nom
    nouveau->classe = classe;   // Initialisation de la classe
    nouveau->HP = classe.HPmax; // Initialisation des points de vie
    nouveau->str = 0;        // Initialisation du stress
    nouveau->nbcomb = 0;    // Initialisation du nombre de combats
    nouveau->acc1 = NULL;   // Initialisation des accessoires
    nouveau->acc2 = NULL;       // Initialisation des accessoires
    return nouveau; // Retourne le personnage créé
};

// Fonction pour ajouter un personnage à une liste chaînée
void ajouter_personnage_liste(prs** tete, Personnage* nouveau){
    prs* courant = *tete;
    prs* precedent = NULL;
    prs* element = malloc(sizeof(prs));
    if (element == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }
    element->personnage = nouveau;  
    element->suivant = NULL;
    if (courant == NULL) {
        *tete = element;
    } else {    // Parcours de la liste jusqu'à la fin
        while (courant != NULL) {
            precedent = courant;
            courant = courant->suivant;
        }   // Ajout du nouvel élément à la fin de la liste
        precedent->suivant = element;
    }
}

//créer tous les personnages
PersonnageDispo creer_tout_persoannage(PersonnageDispo personnages_disponibles,  const Classe* classes){
    const char* noms[] = {"Boudicca", "Junia", "Dismas", "Reynauld", "Barristan", "Audrey", "Paracelsus", "Baldwin"};   // Noms des personnages
    const int nb_personnages = sizeof(noms) / sizeof(noms[0]);  // Nombre de personnages

    for (int i = 0; i < nb_personnages; i++) {  
        int classe_index = i % nb_classes;  
        Personnage* nouveau_personnage = creer_personnage(noms[i], classes[classe_index]);
        ajouter_personnage_liste(&personnages_disponibles, nouveau_personnage);
    }
    return personnages_disponibles;
}

// Fonction pour choisir un élément aléatoire dans une liste chaînée   
prs* random_element(prs* list) {    
    int count = 0;
    prs* current = list;
    while (current) {   // Comptage du nombre d'éléments dans la liste
        count++;
        current = current->suivant;
    }
    if (count == 0) return NULL;
    int index = rand() % count; // Génération d'un index aléatoire
    current = list;
    for (int i = 0; i < index; i++) {   // Parcours de la liste jusqu'à l'élément choisi
        current = current->suivant;
    }
    return current;
    }

// Fonction pour afficher les personnages
void afficher_personnages(prs* tete) {
    int num = 1;
    printf("+-----+--------------+-----------------+-----+-----+---------+------+--------+-----------+\n");
    printf("| Num | Nom          | Classe          | Att | Def | HP/HPmax| Rest | Stress | NbCombats |\n");
    printf("+-----+--------------+-----------------+-----+-----+---------+------+--------+-----------+\n");

    prs* courant = tete;    
    while (courant != NULL) {
        Personnage* p = courant->personnage;
        printf("| %-3d | %-12s | %-15s | %-3d | %-3d | %-2d/%-2d   | %-4d | %-6d | %-9d |\n",
               num, p->nom, p->classe.nom, p->classe.att, p->classe.def, p->HP,
               p->classe.HPmax, p->classe.rest, p->str, p->nbcomb);
        courant = courant->suivant;
        num++;
    }
    printf("+-----+--------------+-----------------+-----+-----+---------+------+--------+-----------+\n");
    printf("\n");
}

// Fonction pour choisir les personnages de départ aléatoirement
void initialiser_equipe_de_depart(prs* source, prs** destination) {
        while (1) {
            prs* choix1 = random_element(source);   // Choix aléatoire d'un personnage
            prs* choix2 = random_element(source);
            if (!choix1 || !choix2) break;
            if (strcmp(choix1->personnage->classe.nom, choix2->personnage->classe.nom) != 0) {  // Vérification de la classe!!
                ajouter_personnage_liste(destination, choix1->personnage);
                ajouter_personnage_liste(destination, choix2->personnage);
                break;
            }
        }
    }


// Fonction pour afficher les classes
void afficher_classes(const Classe* classes, int nb_classe) {
    printf("Classes disponibles :\n");
    printf("+----+--------------------+-----+-----+-------+------+\n");
    printf("| No | Nom                | Att | Def | HPmax | Rest |\n");
    printf("+----+--------------------+-----+-----+-------+------+\n");
    for (int i = 0; i < nb_classes; i++) {
        printf("| %-2d | %-18s | %-3d | %-3d | %-5d | %-4d |\n",
               i + 1, classes[i].nom, classes[i].att, classes[i].def, classes[i].HPmax, classes[i].rest);
    }
    printf("+----+--------------------+-----+-----+-------+------+\n");
    printf("\n");
}

// Fonction pour ajouter un accessoire à une liste chaînée
void ajouter_accessoire_liste(AccessoireDispo** tete, Accessoire* nouvel_accessoire){
    AccessoireDispo* courant = *tete;
    AccessoireDispo* precedent = NULL;
    AccessoireDispo* element = malloc(sizeof(AccessoireDispo));
    if (element == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }
    element->accessoire = nouvel_accessoire;
    element->suivant = NULL;
    if (courant == NULL) {  // Si la liste est vide
        *tete = element;        // Le nouvel élément est le premier
    } else {    
        while (courant != NULL) {
            precedent = courant;
            courant = courant->suivant;
        }
        precedent->suivant = element;   // Ajout du nouvel élément à la fin de la liste
    }
}
// Fonction pour creer la liste d'ennemis (tout les ennemis)
ennemiDispo creerListeEnnemis(void) {   
    static Ennemi LEnnemis[] = {    //
        {"Brigand", 1, 5, 2, 15, 0},
        {"Squelette", 2, 6, 3, 20, 5},
        {"Goule", 3, 8, 4, 25, 10},
        {"Gargouille", 4, 10, 5, 30, 15},
        {"Zombie", 5, 12, 6, 40, 20},
        {"Bandit", 6, 15, 8, 50, 25},
        {"Orque", 7, 17, 10, 60, 30},
        {"Harpie", 8, 18, 12, 70, 35},
        {"Liche", 9, 20, 15, 90, 40},
        {"Dragonnet", 10, 25, 20, 120, 50}
    };
    const size_t nb = sizeof(LEnnemis) / sizeof(LEnnemis[0]);   // Nombre d'ennemis
    ennemiDispo tete = NULL, dernier = NULL;    

    for (size_t i = 0; i < nb; i++) {   // Parcours de la liste des ennemis
        EnnemiDispo* nouv = malloc(sizeof(EnnemiDispo));
        if (!nouv) return tete;   // En cas d'erreur d'allocation
        nouv->ennemi = &LEnnemis[i];
        nouv->suivant = NULL;
        if (!tete) {    // Si la liste est vide
            tete = nouv;
            dernier = nouv;
        } else {    // Ajout du nouvel élément à la fin de la liste
            dernier->suivant = nouv;
            dernier = nouv;
        }
    }
    return tete;
}

// Fonction pour afficher les ennemis
void afficher_ennemi(EnnemiDispo* enn) {
    int num = 1;
    printf("Liste des ennemis:\n");
    printf("+----+--------------------+--------+-----+-----+-----+\n");
    printf("| No | Nom                | Niveau | Att | Def | HP  |\n");
    printf("+----+--------------------+--------+-----+-----+-----+\n");
    EnnemiDispo* courant = enn;
    while (courant != NULL) {
        Ennemi* e = courant->ennemi;
        printf("| %-2d | %-18s | %-6d | %-3d | %-3d | %-3d |\n",
               num, e->nom, e->niveau, e->attenn, e->defenn, e->HPenn);
        courant = courant->suivant;
        num++;
    }
    printf("+----+--------------------+--------+-----+-----+-----+\n");
    printf("\n");
}

// Fonction pour afficher les accessoires
void afficher_accessoires(AccessoireDispo* tete){
    int num = 1;
    printf("Accessoires disponibles :\n");
    printf("+----+--------------------+-----+-----+----+------+------+\n");
    printf("| No | Nom                | Att | Def | HP | Rest | Prix | Red  |\n");
    printf("+----+--------------------+-----+-----+----+------+------+\n");

    AccessoireDispo* courant = tete;
    while (courant != NULL) {
        Accessoire* a = courant->accessoire;
        printf("| %-2d | %-18s | %-3d | %-3d | %-2d | %-4d | %-4d | %-3d |\n",
               num, a->nom, a->attbonus, a->defbonus, a->HPbonus, a->restbonus, a->prix, a->strred);
        courant = courant->suivant;
        num++;
    }
    printf("+----+--------------------+-----+-----+----+------+------+\n");
    printf("\n");
}

// Fonction pour choisir les combattants
void selectionner_combattants(prs** personnages_disponibles, prs** combattants, int max_combattants) {
    int choix;  // Choix de l'utilisateur
    int count = 0;
    prs* courant;
    while (count < max_combattants) {   // Tant que le nombre de combattants choisis est inférieur au maximum
        if (*personnages_disponibles == NULL) {
            printf("Aucun personnage disponible pour la sélection.\n");
            break;
        }
        afficher_personnages(*personnages_disponibles);
        printf("Choix du combattant %d (N pour terminer la sélection) : ", count + 1);
        char input[10];
        fgets(input, sizeof(input), stdin);  // Lecture de l'entrée utilisateur
        if (input[0] == 'N' || input[0] == 'n') {
            if (count == 0) {
                printf("Vous devez sélectionner au moins un combattant.\n");
                continue;
            }
            break;
        }
        choix = atoi(input);    // Conversion de la chaîne en entier
        if (choix <= 0) {   
            printf("Choix invalide. Veuillez réessayer.\n");
            continue;
        }
        courant = *personnages_disponibles;
        prs* precedent = NULL;
        int num = 1;
        while (courant != NULL && num < choix) {    // Parcours de la liste jusqu'à l'élément choisi
            precedent = courant;
            courant = courant->suivant;
            num++;
        }
        if (courant == NULL) {  // Si l'élément choisi n'existe pas
            printf("Choix invalide. Veuillez réessayer.\n");
            continue;
        }
        if (precedent == NULL) {    // Si l'élément choisi est le premier
            *personnages_disponibles = courant->suivant;
        } else {
            precedent->suivant = courant->suivant;
        }
        courant->suivant = NULL;    
        ajouter_personnage_liste(combattants, courant->personnage);  // Ajout du combattant à la liste des combattants
        free(courant);  
        count++;
    }
}

// Fonction pour équiper les accessoires (et appliquer les bonus)
void equiper_accessoires(Personnage* personnage, AccessoireDispo* accessoires) {
    while (accessoires != NULL) {
        Accessoire* a = accessoires->accessoire;    
        // Ajout des bonus de l'accessoire aux caractéristiques du personnage
        personnage->classe.att += a->attbonus;  
        personnage->classe.def += a->defbonus;  
        personnage->classe.HPmax += a->HPbonus;
        personnage->HP += a->HPbonus;
        personnage->classe.rest += a->restbonus;
        accessoires = accessoires->suivant;
    }
}

// Fonction pour choisir les accessoires (et les équiper)
void selectionner_accessoires(AccessoireDispo** disponibles, AccessoireDispo** equipe, prs* personnages) {
    prs* courant2 = personnages;
    while (courant2 != NULL) {  // Parcours de la liste des personnages
        for (int i = 0; i < 2; i++) {   // Pour chaque personnage, choix de deux accessoires
            if (*disponibles == NULL) { // Si aucun accessoire n'est disponible
                printf("Aucun accessoire disponible.\n");
                return;
            }
            afficher_accessoires(*disponibles);   // Affichage des accessoires disponibles
            printf("Choix de l'accessoire %d pour %s (N pour terminer la sélection):\n", i + 1, courant2->personnage->nom);

            char input[10];
            fgets(input, sizeof(input), stdin); // Lecture de l'entrée utilisateur
            if (input[0] == 'N' || input[0] == 'n') {
                break;
            }
            int choix = atoi(input);    // Conversion de la chaîne en entier
            if (choix <= 0) {
                printf("Choix invalide. Veuillez réessayer.\n");
                i--;
                continue;
            }
            AccessoireDispo* courant = *disponibles;
            AccessoireDispo* precedent = NULL;
            int num = 1;
            while (courant != NULL && num < choix) {    // Parcours de la liste jusqu'à l'élément choisi
                precedent = courant;
                courant = courant->suivant;
                num++;
            }
            if (courant == NULL) {
                printf("Choix invalide. Veuillez réessayer.\n");
                i--;
                continue;
            }
            if (precedent == NULL) {
                *disponibles = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            courant->suivant = NULL;
            if (i == 0) {   
                courant2->personnage->acc1 = courant->accessoire;   
            } else {
                courant2->personnage->acc2 = courant->accessoire;   
            }
            equiper_accessoires(courant2->personnage, courant);   // Équipement de l'accessoire
            free(courant);
        }
        courant2 = courant2->suivant;
    }
}


// Fonction pour déséquiper les accessoires (et retirer les bonus)
void desequiper_accessoires(Personnage* personnage,const Classe classes[]) {
    for (int i = 0; i < nb_classes; i++) {  // Parcours des classes pour trouver la classe du personnage
        if (strcmp(personnage->classe.nom, classes[i].nom) == 0) {  
            int diff_att = personnage->classe.att - classes[i].att; // Calcul des différences de caractéristiques de personnage avec accessoires avec la classe de base
            int diff_def = personnage->classe.def - classes[i].def;
            int diff_HPmax = personnage->classe.HPmax - classes[i].HPmax;
            int diff_rest = personnage->classe.rest - classes[i].rest;

            personnage->classe.att = classes[i].att;    // Réinitialisation des caractéristiques
            personnage->classe.def = classes[i].def;
            personnage->classe.HPmax = classes[i].HPmax;
            personnage->classe.rest = classes[i].rest;

            personnage->HP -= diff_HPmax;   // Réduction des points de vie si nécessaire
            personnage->str -= diff_att + diff_def + diff_rest;
            break;
        }
    }
    if (personnage->HP < 1) personnage->HP = 1; // Les points de vie ne peuvent pas être négatifs
    if (personnage->str < 0) personnage->str = 0; // Le stress ne peut pas être négatif
}

// Fonction gestion de l'attaque et des dommages causés à l'ennemi
void effectuer_attaque(Personnage* personnage, Ennemi* ennemi) {
    int atttotal = personnage->classe.att;  
    if (personnage->acc1) atttotal += personnage->acc1->attbonus;
    if (personnage->acc2) atttotal += personnage->acc2->attbonus;
    int dommages = (atttotal - ennemi->defenn) > 0 ? (atttotal - ennemi->defenn) * ((rand() % 41 + 80) / 100.0) : 1;    // Calcul des dommages
    ennemi->HPenn -= dommages;  // Réduction des points de vie de l'ennemi
    printf("Dommages à l'ennemi : %d HP, %d HP restants\n", dommages, ennemi->HPenn);   // Affichage des dommages
}

// Fonction pour effectuer une action de restauration pour soi ou un allié
void effectuer_restauration(Personnage* soigneur, Personnage* cible) {  
    int resttotal = soigneur->classe.rest;
    if (soigneur->acc1) resttotal += soigneur->acc1->restbonus;
    if (soigneur->acc2) resttotal += soigneur->acc2->restbonus;     
    cible->HP += resttotal; 
    if (cible->HP > cible->classe.HPmax) cible->HP = cible->classe.HPmax;   // Les points de vie ne peuvent pas dépasser le maximum
    printf("%d HP restaurés à %s, %d HP sur %d max\n", resttotal, cible->nom, cible->HP, cible->classe.HPmax);  
}   

// Fonction pour effectuer une action de défense( réduction des dommages subis)
void effectuer_defense(Personnage* personnage) {
    printf("%s se défend.\n", personnage->nom); 
}

// Fonction pour gérer l'action de l'ennemi (action aléatoire et choix de la cible aléatoire)
void action_ennemi(Ennemi* ennemi, prs* personnages) {
    int choix = rand() % 2;   // Choix aléatoire de l'action de l'ennemi
    prs* cible_prs = random_element(personnages);   // Choix aléatoire de la cible
    Personnage* cible = cible_prs->personnage;  
    if (choix == 0) {   // Attaque physique
        int dommages = (ennemi->attenn - cible->classe.def) > 0 ? (ennemi->attenn - cible->classe.def) * ((rand() % 41 + 80) / 100.0) : 1;
        cible->HP -= dommages;
        printf("L'ennemi attaque %s pour %d HP. %s descend à %d HP.\n", cible->nom, dommages, cible->nom, cible->HP);
    } else {    // Attaque de stress
        int strred_total = 0;
        if (cible->acc1) strred_total += cible->acc1->strred;
        if (cible->acc2) strred_total += cible->acc2->strred;
        int stress = (ennemi->attstrenn - strred_total) > 0 ? (ennemi->attstrenn - strred_total) * ((rand() % 41 + 80) / 100.0) : 1;
        cible->str += stress;   
        printf("L'ennemi attaque %s pour %d stress. %s monte à %d stress.\n", cible->nom, stress, cible->nom, cible->str);
    }
}

// Fonction pour vérifier si un personnage est déjà présent dans une liste
int personnage_deja_present(prs* liste, const char* nom) {  
    prs* courant = liste;
    while (courant != NULL) {   
        if (strcmp(courant->personnage->nom, nom) == 0) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

// Fonction pour vérifier si une classe est déjà présente dans une liste
int classe_deja_presente(prs* liste, const char* classe_nom) {
    prs* courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->personnage->classe.nom, classe_nom) == 0) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

// Fonction pour gérer la victoire (récompenses)
void gerer_recompenses(int* or_joueur, Accessoire* TtAccessoires, int nb_accessoires, AccessoireDispo** accessoires_joueur, PersonnageDispo* personnages_disponibles, prs** personnages, int niveau_actuel, prs** personnageAjouter) {
    printf("Victoire ! Vous gagnez 10 or.\n");
    *or_joueur += 10;   // Ajout de l'or
    printf("Vous avez %d or.\n", *or_joueur);

    // Ajouter un accessoire aléatoire à la liste des accessoires du joueur
    int accessoire_index = rand() % nb_accessoires;
    Accessoire* accessoire_gagne = &TtAccessoires[accessoire_index];
    Accessoire* nouvel_accessoire = malloc(sizeof(Accessoire));
    if (nouvel_accessoire == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour l'accessoire\n");
        return;
    }
    memcpy(nouvel_accessoire, accessoire_gagne, sizeof(Accessoire));    // Copie de l'accessoire
    ajouter_accessoire_liste(accessoires_joueur, nouvel_accessoire);    // Ajout de l'accessoire à la liste des accessoires du joueur
    printf("Vous avez gagné un accessoire : %s\n", nouvel_accessoire->nom);

    // Ajouter un nouveau personnage aux niveaux 2, 4, 6, 8
    if (niveau_actuel == 2 || niveau_actuel == 4 || niveau_actuel == 6 || niveau_actuel == 8) { // Niveaux pour lesquels un nouveau personnage est ajouté
        prs* nouveau_personnage_prs = random_element(*personnages_disponibles);
        // Vérification que le personnage n'est pas déjà présent dans la liste des personnages
        while (nouveau_personnage_prs && (personnage_deja_present(*personnages, nouveau_personnage_prs->personnage->nom) || classe_deja_presente(*personnageAjouter, nouveau_personnage_prs->personnage->classe.nom))) {
            nouveau_personnage_prs = random_element(*personnages_disponibles);  // Choix d'un personnage aléatoire
        }
        if (nouveau_personnage_prs) {   // Si un personnage est disponible
            Personnage* nouveau_personnage = creer_personnage(nouveau_personnage_prs->personnage->nom, nouveau_personnage_prs->personnage->classe);
            ajouter_personnage_liste(personnages, nouveau_personnage);
            ajouter_personnage_liste(personnageAjouter, nouveau_personnage);
            printf("Nouveau personnage disponible : %s\n", nouveau_personnage->nom);
            printf("Nom : %s, Classe : %s, Att : %d, Def : %d, HPmax : %d, Rest : %d\n",
                   nouveau_personnage->nom, nouveau_personnage->classe.nom,
                   nouveau_personnage->classe.att, nouveau_personnage->classe.def,
                   nouveau_personnage->classe.HPmax, nouveau_personnage->classe.rest);
        }
    }
}

// Fonction pour afficher l'état du combat (après chaque tour)
void afficher_etat_combat(prs* combattants, Ennemi* ennemi) {
    prs* courant = combattants; 
    while (courant) {   
        Personnage* p = courant->personnage;
        printf("%s : %d HP, %d str\n", p->nom,p->HP, p->str);
        courant = courant->suivant;
    }
    printf("Ennemi : %d HP\n", ennemi->HPenn);
    printf("Niveau de l'ennemi : %d\n", ennemi->niveau);
}

// Fonction pour gérer le tour d'un personnage
void tour_personnage(prs* combattants, Ennemi* ennemi) {
    prs* courant = combattants;
    //afficher_personnages(combattants);  //TESTER L'AJOUT DE BONUS D'ACCESSOIRES
    while (courant) {
        Personnage* p = courant->personnage;
        if (p->HP > 0 && p->str < 100) {
            printf("Action de %s (A, D, R) : ", p->nom);
            char action;
            scanf(" %c", &action);
            while (action != 'A' && action != 'D' && action != 'R') {
                printf("Action invalide. Veuillez réessayer (A, D, R) : ");
                scanf(" %c", &action);
            }
            // lire le choix de l'action
            switch (action) {
                case 'A':
                    effectuer_attaque(p, ennemi);
                    break;
                case 'D':
                    effectuer_defense(p);
                    break;
                case 'R':
                    printf("Quel personnage voulez-vous restaurer (1, 2, 3) ? ");
                    int cible;
                    scanf("%d", &cible);
                    prs* cible_prs = combattants;
                    for (int i = 1; i < cible && cible_prs; i++) {
                        cible_prs = cible_prs->suivant;
                    }
                    if (cible_prs) {
                        effectuer_restauration(p, cible_prs->personnage);
                    }
                    break;
            }
        }
        courant = courant->suivant; // Passage au personnage suivant
    }
}

// Fonction pour gérer le tour d'un ennemi
void verifier_morts(prs** combattants) {
    prs* precedent = NULL;
    prs* courant = *combattants;
    while (courant) {
        if (courant->personnage->HP <= 0) { // Si le personnage est mort
            printf("%s est mort.\n  Il atteint les profondeurs du dongeon,\n mais nous entendrons ses souffrances pour l'éternité\n", courant->personnage->nom);
            // Suppression du personnage de la liste
            if (precedent == NULL) {
                *combattants = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            prs* temp = courant;
            courant = courant->suivant;
            free(temp->personnage->nom);
            free(temp->personnage);
            free(temp);
        } else {    
            precedent = courant;
            courant = courant->suivant;
        }
    }
}

// Fonction pour vérifier si un personnage est déjà présent dans une liste
void verifier_stress(prs** combattants, prs** taverne) {
    prs* precedent = NULL;  
    prs* courant = *combattants;
    while (courant) {
        if (courant->personnage->str >= 100) {  // Si le personnage est trop stressé
            printf("%s est trop stressé et devient inutilisable.\n", courant->personnage->nom);
            if (precedent == NULL) {
                *combattants = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            prs* temp = courant;
            courant = courant->suivant;
            ajouter_personnage_liste(taverne, temp->personnage);    // Ajout du personnage à la taverne automatiquement
            free(temp);
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }
}

// Fonction pour gérer le tour d'un ennemi
void gerer_fin_combat(prs* combattants, int ennemi_vivant, int* or_joueur, Accessoire* TtAccessoires, AccessoireDispo** accessoires_joueur, PersonnageDispo* personnages_disponibles, prs** MesPersonnages, int niveau_actuel, prs** personnageAjouter, const Classe* classes) {
    if (!ennemi_vivant) {   // Si l'ennemi est mort
        int nb_accessoires = 13;
        gerer_recompenses(or_joueur, TtAccessoires, nb_accessoires, accessoires_joueur, personnages_disponibles, MesPersonnages, niveau_actuel, personnageAjouter);
    } else {
        printf("Défaite... Tous vos personnages sont morts.\n");
        exit(0); // Arrêter le jeu si tous les personnages sont morts
    }

    prs* courant = combattants;

    while (courant) {   
        if (courant->personnage->acc1) {
            ajouter_accessoire_liste(accessoires_joueur, courant->personnage->acc1);
            courant->personnage->acc1 = NULL;
        }
        if (courant->personnage->acc2) {
            ajouter_accessoire_liste(accessoires_joueur, courant->personnage->acc2);
            courant->personnage->acc2 = NULL;
        }
        courant = courant->suivant;
    }    
    courant = combattants;
    while (courant) {   
        desequiper_accessoires(courant->personnage, classes);
        courant = courant->suivant;
    }
    courant = combattants;
    while (courant) {   
        ajouter_personnage_liste(MesPersonnages, courant->personnage);
        courant = courant->suivant;
    }
}

// fonction pour envoyer au sanitarium avec une queue
void envoyer_au_sanitarium(prs** sanitarium, prs** queue, Personnage* personnage) {
    prs* element = malloc(sizeof(prs));
    if (element == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }
    element->personnage = personnage;       
    element->suivant = NULL;

    if (*sanitarium == NULL) {  // Si le sanitarium est vide
        *sanitarium = element;  
    } else {
        prs* courant = *sanitarium; 
        while (courant->suivant != NULL) {      // Parcours de la liste jusqu'à la fin
            courant = courant->suivant;
        }
        courant->suivant = element; // Ajout du personnage à la fin de la liste
    }
}

// Fonction pour afficher les personnages
void afficher_sanitarium(prs* sanitarium) {
    printf("Personnages au sanitarium :\n");
    afficher_personnages(sanitarium);
}

// Fonction pour gérer le sanitarium avec une queue 
void gerer_sanitarium(prs** sanitarium, prs** sanitariumQ, prs** personnages_disponibles) {
    prs* courant = *sanitarium;
    prs* precedent = NULL;

    while (courant != NULL) {   // Parcours de la liste des personnages au sanitarium pour demander si on veut les faire sortir
        printf("Voulez-vous faire sortir %s du sanitarium ? (Y/N) ", courant->personnage->nom);
        char choix;
        scanf(" %c", &choix);
        if (choix == 'Y' || choix == 'y') {
            if (precedent == NULL) {
                *sanitarium = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            prs* temp = courant;
            courant = courant->suivant;
            ajouter_personnage_liste(personnages_disponibles, temp->personnage);
            free(temp);
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }

    afficher_personnages(*personnages_disponibles); 
    if (*personnages_disponibles == NULL || (*personnages_disponibles)->suivant == NULL) {
        printf("Vous devez laisser au moins un personnage dans la liste des personnages disponibles.\n");
        return;
    }
    printf("Indiquez les numéros des personnages que vous souhaitez envoyer au sanitarium (séparés par des espaces, 0 pour terminer) : ");
    int num;
    while (scanf("%d", &num) && num != 0) { 
        prs* courant = *personnages_disponibles;
        prs* precedent = NULL;
        int count = 1;
        while (courant != NULL && count < num) {    // Parcours de la liste jusqu'à l'élément choisi
            precedent = courant;
            courant = courant->suivant;
            count++;
        }
        if (courant != NULL) {
            if (precedent == NULL) {
                *personnages_disponibles = courant->suivant;    // Suppression du personnage de la liste des personnages disponibles
            } else {
                precedent->suivant = courant->suivant;
            }
            courant->suivant = NULL;
            if (*sanitarium == NULL || (*sanitarium)->suivant == NULL) {    // Si le sanitarium est vide ou contient un seul personnage
                envoyer_au_sanitarium(sanitarium, sanitariumQ, courant->personnage);    // Envoi du personnage au sanitarium
            } else {
                ajouter_personnage_liste(sanitariumQ, courant->personnage);   // Ajout du personnage à la queue du sanitarium
            }
            free(courant);
        }
        if (*personnages_disponibles == NULL || (*personnages_disponibles)->suivant == NULL) { // Si la liste des personnages disponibles est vide ou contient un seul personnage
            printf("Vous devez laisser au moins un personnage dans la liste des personnages disponibles.\n");
            break;
        }
    }
}


// Fonction pour traiter le sanitarium avec une queue et une sortie automatique pour les personnages guéris
void traiter_sanitarium(prs** sanitarium, prs** sanitariumQ, prs** MesPersonnages) {
    prs* courant = *sanitarium;
    prs* precedent = NULL;

    while (courant != NULL) {
        courant->personnage->HP += 7;
        if (courant->personnage->HP >= courant->personnage->classe.HPmax) {  // Si le personnage a tous ses points de vie
            courant->personnage->HP = courant->personnage->classe.HPmax;
            printf("%s a recouvré tous ses HP et sort du sanitarium.\n", courant->personnage->nom);   

            if (precedent == NULL) {    // Suppression du personnage de la liste du sanitarium
                *sanitarium = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }

            prs* temp = courant;
            courant = courant->suivant;
            ajouter_personnage_liste(MesPersonnages, temp->personnage);   // Ajout du personnage à la liste des personnages
            free(temp);

            if (*sanitariumQ != NULL) { // Si la queue du sanitarium n'est pas vide
                prs* premier_en_attente = *sanitariumQ; 
                *sanitariumQ = (*sanitariumQ)->suivant; 
                premier_en_attente->suivant = NULL; 
                envoyer_au_sanitarium(sanitarium, sanitariumQ, premier_en_attente->personnage);   // Envoi du premier personnage de la queue au sanitarium
                free(premier_en_attente);
            }
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }
}

// fonction pour envoyer à la taverne avec une queue
void envoyer_a_la_taverne(prs** taverne, prs** queue, Personnage* personnage) {
    prs* element = malloc(sizeof(prs));
    if (element == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }
    element->personnage = personnage;
    element->suivant = NULL;

    if (*taverne == NULL) { 
        *taverne = element; // Si la taverne est vide on ajoute le personnage
    } else {
        prs* courant = *taverne;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = element;
    }

}

// Fonction pour afficher les personnages
void afficher_taverne(prs* taverne) {
    printf("Personnages à la taverne :\n");
    afficher_personnages(taverne);  // Affichage des personnages à la taverne
}

// Fonction pour gérer la taverne avec une queue
void gerer_taverne(prs** taverne, prs** queue, prs** personnages_disponibles) {
    prs* courant = *taverne;
    prs* precedent = NULL;

    while (courant != NULL) {
        printf("Voulez-vous faire sortir %s de la taverne ? (Y/N) ", courant->personnage->nom);
        char choix;
        scanf(" %c", &choix);
        if (choix == 'Y' || choix == 'y') {
            if (precedent == NULL) {
                *taverne = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            prs* temp = courant;
            courant = courant->suivant;
            ajouter_personnage_liste(personnages_disponibles, temp->personnage);
            free(temp);
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }

    afficher_personnages(*personnages_disponibles);
    if (*personnages_disponibles == NULL || (*personnages_disponibles)->suivant == NULL) {
        printf("Vous devez laisser au moins un personnage dans la liste des personnages disponibles.\n");
        return;
    }
    printf("Indiquez les numéros des personnages que vous souhaitez envoyer à la taverne (séparés par des espaces, 0 pour terminer) : ");
    int num;
    while (scanf("%d", &num) && num != 0) {
        prs* courant = *personnages_disponibles;
        prs* precedent = NULL;
        int count = 1;
        while (courant != NULL && count < num) {
            precedent = courant;
            courant = courant->suivant;
            count++;
        }
        if (courant != NULL) {
            if (precedent == NULL) {
                *personnages_disponibles = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            courant->suivant = NULL;
            envoyer_a_la_taverne(taverne, queue, courant->personnage);
            free(courant);
        }
        if (*personnages_disponibles == NULL || (*personnages_disponibles)->suivant == NULL) {
            printf("Vous devez laisser au moins un personnage dans la liste des personnages disponibles.\n");
            break;
        }
    }
}

// Fonction pour traiter la taverne avec une queue et une sortie automatique pour les personnages guéris
void traiter_taverne(prs** taverne, prs** queue, prs** MesPersonnages) {
    prs* courant = *taverne;
    prs* precedent = NULL;

    while (courant != NULL) {
        courant->personnage->str -= 25;
        if (courant->personnage->str <= 0) {    // Si le personnage a un stress nul
            courant->personnage->str = 0;
            printf("%s a recouvré tout son stress et sort de la taverne.\n", courant->personnage->nom);

            if (precedent == NULL) {
                *taverne = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }

            prs* temp = courant;
            courant = courant->suivant;
            ajouter_personnage_liste(MesPersonnages, temp->personnage);  // Ajout du personnage à la liste des personnages
            free(temp);

            if (*queue != NULL) {   // Si la queue de la taverne n'est pas vide on envoie le premier personnage
                prs* premier_en_attente = *queue;
                *queue = (*queue)->suivant;
                premier_en_attente->suivant = NULL;
                envoyer_a_la_taverne(taverne, queue, premier_en_attente->personnage);
                free(premier_en_attente);
            }
        } else {
            precedent = courant;
            courant = courant->suivant;
        }
    }
}
// Fonction pour afficher les accessoires
void afficher_roulotte(AccessoireDispo* roulotte) {
    printf("Accessoires en vente à la roulotte :\n");
    afficher_accessoires(roulotte);
}

// Fonction pour gérer les achats à la roulotte 
void gerer_achats(AccessoireDispo** roulotte, AccessoireDispo** accessoires_joueur, int* or_joueur) {
    char choix[10];
    while (1) {
        afficher_roulotte(*roulotte);   // Affichage des accessoires disponibles
        printf("Vous avez %d or.\n", *or_joueur);   // Affichage de l'or du joueur
        printf("Entrez le numéro de l'accessoire que vous souhaitez acheter (ou Q pour quitter) : ");
        fgets(choix, sizeof(choix), stdin);
        if (choix[0] == 'Q' || choix[0] == 'q') {   // Si le joueur veut quitter
            printf("Achat terminé.\n");
            break;
        }
        if (choix[0] == '\n') { 
            printf("Choix invalide. Veuillez réessayer.\n");
            continue;
        }
        int num_choix = atoi(choix);
        if (num_choix <= 0) {
            printf("Choix invalide. Veuillez réessayer.\n");
            continue;
        }

        AccessoireDispo* courant = *roulotte;
        AccessoireDispo* precedent = NULL;
        int num = 1;
        while (courant != NULL && num < num_choix) {    // Parcours de la liste jusqu'à l'élément choisi
            precedent = courant;
            courant = courant->suivant;
            num++;
        }

        if (courant == NULL) {
            printf("Choix invalide. Veuillez réessayer.\n");
            continue;
        }

        Accessoire* accessoire = courant->accessoire;
        if (*or_joueur < accessoire->prix) {    // Si le joueur n'a pas assez d'or
            printf("Vous n'avez pas assez d'or pour acheter cet accessoire.\n");
            continue;
        }

        *or_joueur -= accessoire->prix;
        printf("Vous avez acheté : %s pour %d or.\n", accessoire->nom, accessoire->prix);

        if (precedent == NULL) {
            *roulotte = courant->suivant;
        } else {
            precedent->suivant = courant->suivant;
        }

        ajouter_accessoire_liste(accessoires_joueur, accessoire);
        free(courant);
    }
}

// Fonction pour initialiser la roulotte avec les accessoires disponibles
void initialiser_roulotte(AccessoireDispo** roulotte, Accessoire* TtAccessoires, int nb_accessoires) {
    for (int i = 0; i < nb_accessoires; i++) {
        Accessoire* nouvel_accessoire = malloc(sizeof(Accessoire)); 
        if (nouvel_accessoire == NULL) {    
            fprintf(stderr, "Erreur d'allocation mémoire pour l'accessoire\n");
            return;
        }
        memcpy(nouvel_accessoire, &TtAccessoires[i], sizeof(Accessoire));   // Copie de l'accessoire
        ajouter_accessoire_liste(roulotte, nouvel_accessoire);  // Ajout de l'accessoire à la roulotte
    }
}

// Fonction pour sauvegarder la partie dans un fichier texte 
void sauvegarder_partie(char* nom_fichier, int niveau_actuel, int or_joueur, prs* personnages_disponibles, prs* sanitarium, prs* taverne, AccessoireDispo* accessoires_joueur, AccessoireDispo* roulotte) {
    FILE* fichier = fopen(nom_fichier, "w");    // Ouverture du fichier en écriture
    if (!fichier) {
        fprintf(stderr, "Erreur d'ouverture du fichier de sauvegarde\n");
        return;
    }

    fprintf(fichier, "Niveau:%d\n", niveau_actuel);   // Écriture du niveau actuel
    fprintf(fichier, "Or:%d\n", or_joueur);  // Écriture de l'or du joueur

    fprintf(fichier, "PersonnagesDisponibles:\n");
    prs* courant = personnages_disponibles;
    while (courant) {   // Parcours et écriture de la liste des personnages disponibles
        Personnage* p = courant->personnage;
        fprintf(fichier, "%s,%s,%d,%d,%d\n", p->nom, p->classe.nom, p->HP, p->str, p->nbcomb);
        courant = courant->suivant;
    }
    fprintf(fichier, "\n");
    fprintf(fichier, "Sanitarium:\n");  
    courant = sanitarium;
    while (courant) {   // Parcours et écriture de la liste des personnages au sanitarium
        Personnage* p = courant->personnage;
        fprintf(fichier, "%s,%s,%d,%d,%d\n", p->nom, p->classe.nom, p->HP, p->str, p->nbcomb);
        courant = courant->suivant;
    }
    fprintf(fichier, "\n");
    fprintf(fichier, "Taverne:\n");
    courant = taverne;
    while (courant) {   // Parcours et écriture de la liste des personnages à la taverne
        Personnage* p = courant->personnage;
        fprintf(fichier, "%s,%s,%d,%d,%d\n", p->nom, p->classe.nom, p->HP, p->str, p->nbcomb);
        courant = courant->suivant;
    }
    fprintf(fichier, "\n");
    fprintf(fichier, "AccessoiresJoueur:\n");
    AccessoireDispo* courant_acc = accessoires_joueur;
    while (courant_acc) {   // Parcours et écriture de la liste des accessoires du joueur
        Accessoire* a = courant_acc->accessoire;
        fprintf(fichier, "%s\n", a->nom);
        courant_acc = courant_acc->suivant;
    }
    fprintf(fichier, "\n");
    fprintf(fichier, "Roulotte:\n");
    courant_acc = roulotte;
    while (courant_acc) {   // Parcours et écriture de la liste des accessoires de la roulotte
        Accessoire* a = courant_acc->accessoire;
        fprintf(fichier, "%s\n", a->nom);
        courant_acc = courant_acc->suivant;
    }

    fclose(fichier);    // Fermeture du fichier
}

// Fonction pour charger une partie à partir d'un fichier texte
void charger_partie(char* nom_fichier, int* niveau_actuel, int* or_joueur, prs** personnages_disponibles, prs** sanitarium, prs** taverne, AccessoireDispo** accessoires_joueur, AccessoireDispo** roulotte, const Classe* classes, Accessoire TtAccessoires[],  int nb_accessoires) {
    FILE* fichier = fopen(nom_fichier, "r");    // Ouverture du fichier en lecture
    if (!fichier) {
        fprintf(stderr, "Erreur d'ouverture du fichier de sauvegarde\n");
        return;
    }
    char ligne[256];
    while (fgets(ligne, sizeof(ligne), fichier)) {  // Lecture du fichier ligne par ligne
        if (strncmp(ligne, "Niveau:", 7) == 0) {    // Lecture du niveau actuel
            sscanf(ligne, "Niveau:%d", niveau_actuel);  // Récupération du niveau actuel
        } else if (strncmp(ligne, "Or:", 3) == 0) {  // Lecture de l'or du joueur
            sscanf(ligne, "Or:%d", or_joueur);  // Récupération de l'or du joueur
        } else if (strncmp(ligne, "PersonnagesDisponibles:", 23) == 0) {    // Lecture des personnages disponibles
            while (fgets(ligne, sizeof(ligne), fichier) && ligne[0] != '\n') {
                Personnage* p = malloc(sizeof(Personnage));
                char nom[50];
                char classe_nom[50];
                sscanf(ligne, "%[^,],%[^,],%d,%d,%d", nom, classe_nom, &p->HP, &p->str, &p->nbcomb);    // Lecture des caractéristiques du personnage
                p->nom = malloc(strlen(nom) + 1);
                if (p->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom\n");
                    free(p);    // Libération de la mémoire allouée
                    continue;
                }
                strcpy(p->nom, nom);    // Copie du nom
                for (int i = 0; i < nb_classes; i++) {
                    if (strcmp(classes[i].nom, classe_nom) == 0) {  // Recherche de la classe correspondante
                        p->classe = classes[i];   // caractéristiques du joueur en fonction de la classe
                        break;
                    }
                }
                p->acc1 = NULL;
                p->acc2 = NULL;
                ajouter_personnage_liste(personnages_disponibles, p);   // Ajout du personnage à la liste des personnages disponibles
            }
        } else if (strncmp(ligne, "Sanitarium:", 11) == 0) {
            while (fgets(ligne, sizeof(ligne), fichier) && ligne[0] != '\n') {  // Lecture des personnages au sanitarium
                Personnage* p = malloc(sizeof(Personnage));
                char nom[50];
                char classe_nom[50];
                sscanf(ligne, "%[^,],%[^,],%d,%d,%d", nom, classe_nom, &p->HP, &p->str, &p->nbcomb);    // Lecture des caractéristiques du personnage
                p->nom = malloc(strlen(nom) + 1);
                if (p->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom\n");
                    free(p);    // Libération de la mémoire allouée
                    continue;
                }
                strcpy(p->nom, nom);    // Copie du nom
                for (int i = 0; i < nb_classes; i++) {
                    if (strcmp(classes[i].nom, classe_nom) == 0) {  // Recherche de la classe correspondante
                        p->classe = classes[i];  // caractéristiques du joueur en fonction de la classe
                        break;
                    }
                }
                p->acc1 = NULL;
                p->acc2 = NULL;
                ajouter_personnage_liste(sanitarium, p);    // Ajout du personnage à la liste du sanitarium
            }
        } else if (strncmp(ligne, "Taverne:", 8) == 0) {
            while (fgets(ligne, sizeof(ligne), fichier) && ligne[0] != '\n') {  // Lecture des personnages à la taverne
                Personnage* p = malloc(sizeof(Personnage));
                char nom[50];
                p->nom = malloc(strlen(ligne) + 1);
                if (p->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom de l'accessoire\n");   
                    free(p);
                    continue;
                }
                char classe_nom[50];
                sscanf(ligne, "%[^,],%[^,],%d,%d,%d", nom, classe_nom, &p->HP, &p->str, &p->nbcomb);    // Lecture des caractéristiques du personnage
                p->nom = malloc(strlen(nom) + 1);
                if (p->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom\n");   
                    free(p);
                    continue;
                }
                strcpy(p->nom, nom);
                for (int i = 0; i < nb_classes; i++) {  // Recherche de la classe correspondante
                    if (strcmp(classes[i].nom, classe_nom) == 0) {  // caractéristiques du joueur en fonction de la classe
                        p->classe = classes[i];
                        break;
                    }
                }
                p->acc1 = NULL;
                p->acc2 = NULL;                
                ajouter_personnage_liste(taverne, p);   // Ajout du personnage à la liste de la taverne
            }
        } else if (strncmp(ligne, "AccessoiresJoueur:", 18) == 0) {
            while (fgets(ligne, sizeof(ligne), fichier) && ligne[0] != '\n') {  // Lecture des accessoires du joueur
                Accessoire* a = malloc(sizeof(Accessoire));
                a->nom = malloc(strlen(ligne) + 1);
                if (a->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom de l'accessoire\n");
                    free(a);
                    continue;
                }
                sscanf(ligne, "%[^\n]", a->nom);
                for (int i = 0; i < nb_accessoires; i++) {
                    if (strcmp(TtAccessoires[i].nom, a->nom) == 0) {    // Recherche de l'accessoire correspondant 
                        a->attbonus = TtAccessoires[i].attbonus;    // caractéristiques de l'accessoire
                        a->defbonus = TtAccessoires[i].defbonus;
                        a->HPbonus = TtAccessoires[i].HPbonus;
                        a->restbonus = TtAccessoires[i].restbonus;
                        a->prix = TtAccessoires[i].prix;
                        a->strred = TtAccessoires[i].strred;
                        break;
                    }
                }
                ajouter_accessoire_liste(accessoires_joueur, a);
            }
        } else if (strncmp(ligne, "Roulotte:", 9) == 0) {   // Lecture des accessoires dispo dans la roulotte
            *roulotte = NULL;
            while (fgets(ligne, sizeof(ligne), fichier) && ligne[0] != '\n') {
                Accessoire* a = malloc(sizeof(Accessoire));
                a->nom = malloc(strlen(ligne) + 1);
                if (a->nom == NULL) {
                    fprintf(stderr, "Erreur d'allocation mémoire pour le nom de l'accessoire\n");
                    free(a);
                    continue;
                }
                sscanf(ligne, "%[^\n]", a->nom);
                for (int i = 0; i < nb_accessoires; i++) {  // Recherche de l'accessoire correspondant
                    if (strcmp(TtAccessoires[i].nom, a->nom) == 0) {    // caractéristiques de l'accessoire
                        a->attbonus = TtAccessoires[i].attbonus;
                        a->defbonus = TtAccessoires[i].defbonus;    
                        a->HPbonus = TtAccessoires[i].HPbonus;
                        a->restbonus = TtAccessoires[i].restbonus;
                        a->prix = TtAccessoires[i].prix;
                        a->strred = TtAccessoires[i].strred;
                        break;
                    }
                }
                ajouter_accessoire_liste(roulotte, a);  // Ajout de l'accessoire à la roulotte
            }
        }
    }
    fclose(fichier);
}
    
//fonction de gestion de combat 
void demarrer_combat(prs* personnages, Ennemi* ennemi, int* or_joueur, Accessoire* TtAccessoires, AccessoireDispo** accessoires_joueur, PersonnageDispo* personnages_disponibles, prs** MesPersonnages, int niveau_actuel, prs** personnageAjouter, prs** taverne, prs** Sanitarium, AccessoireDispo** Roulotte, prs** TaverneQ, prs** SanitariumQ, const Classe* classes) {
    srand(time(NULL));  // Initialisation du générateur de nombres aléatoires
    int tour_joueur = rand() % 2;   // Détermination du premier à jouer aléatoirement entre le joueur et l'ennemi
    int ennemi_vivant = 1;
    prs* combattants = personnages;
    if (tour_joueur) {  
        printf("Les personnages commencent le combat.\n");
    } else {
        printf("L'ennemi commence le combat.\n");
    }

    
    while (combattants && ennemi_vivant) {  // Tant qu'il reste des combattants et que l'ennemi est vivant
        afficher_etat_combat(combattants, ennemi);  

        if (tour_joueur) {  
            tour_personnage(combattants, ennemi);
            tour_joueur = 0;
        } else {
            action_ennemi(ennemi, combattants);
            tour_joueur = 1;
        }

        if (ennemi->HPenn <= 0) {
            ennemi_vivant = 0;
            printf("L'ennemi est vaincu !\n");
        }

        verifier_morts(&combattants);   // Vérification des personnages morts
        verifier_stress(&combattants, taverne);  // Vérification du stress des personnages
        
    }
    // verifier de la fin du combat
    gerer_fin_combat(combattants, ennemi_vivant, or_joueur, TtAccessoires, accessoires_joueur, personnages_disponibles, MesPersonnages, niveau_actuel, personnageAjouter, classes);
    }


 // main (fonction principale)
int main() {

    printf("████████▄     ▄████████    ▄████████    ▄█   ▄█▄    ▄████████    ▄████████     ███         ████████▄  ███    █▄  ███▄▄▄▄      ▄██████▄     ▄████████  ▄██████▄  ███▄▄▄▄   \n");
    printf("███   ▀███   ███    ███   ███    ███   ███ ▄███▀   ███    ███   ███    ███ ▀█████████▄     ███   ▀███ ███    ███ ███▀▀▀██▄   ███    ███   ███    ███ ███    ███ ███▀▀▀██▄ \n");
    printf("███    ███   ███    ███   ███    ███   ███▐██▀     ███    █▀    ███    █▀     ▀███▀▀██     ███    ███ ███    ███ ███   ███   ███    █▀    ███    █▀  ███    ███ ███   ███ \n");
    printf("███    ███   ███    ███  ▄███▄▄▄▄██▀  ▄█████▀     ▄███▄▄▄       ███            ███   ▀     ███    ███ ███    ███ ███   ███  ▄███         ▄███▄▄▄     ███    ███ ███   ███ \n");
    printf("███    ███ ▀███████████ ▀▀███▀▀▀▀▀   ▀▀█████▄    ▀▀███▀▀▀     ▀███████████     ███         ███    ███ ███    ███ ███   ███ ▀▀███ ████▄  ▀▀███▀▀▀     ███    ███ ███   ███ \n");
    printf("███    ███   ███    ███ ▀███████████   ███▐██▄     ███    █▄           ███     ███         ███    ███ ███    ███ ███   ███   ███    ███   ███    █▄  ███    ███ ███   ███ \n");
    printf("███   ▄███   ███    ███   ███    ███   ███ ▀███▄   ███    ███    ▄█    ███     ███         ███   ▄███ ███    ███ ███   ███   ███    ███   ███    ███ ███    ███ ███   ███ \n");
    printf("████████▀    ███    █▀    ███    ███   ███   ▀█▀   ██████████  ▄████████▀     ▄████▀       ████████▀  ████████▀   ▀█   █▀    ████████▀    ██████████  ▀██████▀   ▀█   █▀  \n");
    printf("                          ███    ███   ▀                                                                                                                            \n");

    printf("▗▄▄▖  ▗▄▖ ▗▄▄▖     ▗▄▄▖ ▗▄▄▖  ▗▄▖ ▗▄▄▄▖▗▖ ▗▖▗▄▄▄▖    ▗▖ ▗▖ ▗▄▖  ▗▄▄▖▗▄▄▄▖▗▄▄▄▖▗▖    ▗▄▖ \n");
    printf("▐▌ ▐▌▐▌ ▐▌▐▌ ▐▌    ▐▌ ▐▌▐▌ ▐▌▐▌ ▐▌  █  ▐▌▗▞▘  █      ▐▌▗▞▘▐▌ ▐▌▐▌   ▐▌     █  ▐▌   ▐▌ ▐▌\n");
    printf("▐▛▀▘ ▐▛▀▜▌▐▛▀▚▖    ▐▛▀▚▖▐▛▀▚▖▐▛▀▜▌  █  ▐▛▚▖   █      ▐▛▚▖ ▐▌ ▐▌▐▌   ▐▛▀▀▘  █  ▐▌   ▐▛▀▜▌\n");
    printf("▐▌   ▐▌ ▐▌▐▌ ▐▌    ▐▙▄▞▘▐▌ ▐▌▐▌ ▐▌▗▄█▄▖▐▌ ▐▌▗▄█▄▖    ▐▌ ▐▌▝▚▄▞▘▝▚▄▄▖▐▙▄▄▖▗▄█▄▖▐▙▄▄▖▐▌ ▐▌\n");
    printf("\n");
    printf("\n");

    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires
    
    int or_joueur = 50; // Initialiser l'or du joueur au début du jeu
    int niveau_actuel = 1; // Initialiser le niveau actuel

    const Classe classes[] = {  // Initialiser les classes de personnages imposées 
        {"Furie", 13, 0, 20, 0},
        {"Vestale", 3, 0, 20, 10},
        {"Chasseur de primes", 7, 3, 25, 3},
        {"Maître chien", 10, 6, 17, 5}
    };

    prs* personnageAjouter = NULL;  //  liste des personnages à ajouter (utiliser pour éviter l'ajout des personnage de meme classe )
    prs* Taverne = NULL;    // liste des personnages à la taverne
    prs* TaverneQ = NULL;   // liste des personnages en attente à la taverne
    prs* Sanitarium = NULL; // liste des personnages au sanitarium
    prs* SanitariumQ = NULL;    // liste des personnages en attente au sanitarium

    // Ajouter  de tous les accessoires 
    Accessoire TtAccessoires[] = {
        {"Chaudron Démon", 10, 0, 0, -5, 100, 0},
        {"Soif de Sang", 3, 0, 0, 0, 80, 0},
        {"Plume Magique", 0, 0, 0, -2, 90, 5},
        {"Sceau Mystique", 0, 0, 0, -7, 75, 0},
        {"Rouleau Ancien", 0, 0, 5, 0, 120, -1},
        {"Gants de Guerre", 3, 0, 0, -3, 70, 0},
        {"Sceau de Défense", 0, 5, 0, 0, 85, 0},
        {"Plume Noire", 0, 0, 0, 0, 60, 2},
        {"Collier Acéré", 8, 0, 0, 0, 110, 0},
        {"Pendentif Tranchant", 5, 1, 0, 0, 100, 0},
        {"Calice de Jeunesse", 0, 3, 5, 0, 130, 5},
        {"Bague de Vie", 0, 0, 0, 5, 150, 0},
        {"Bouclier de l'Ombre", 0, 10, 0, 0, 200, 0},
    };

    // Créer les personnages disponibles
    PersonnageDispo personnages_disponibles = NULL;
    personnages_disponibles = creer_tout_persoannage(personnages_disponibles, classes);

    // liste personnages de départ
    prs* MesPersonnages = NULL;
    // liste accessoir de départ
    AccessoireDispo* accessoires_joueur = NULL;
    

    // Initialiser les ennemis
    EnnemiDispo* Listennemis = creerListeEnnemis();

    // Initialiser la roulotte
    AccessoireDispo* Roulotte = NULL;
    initialiser_roulotte(&Roulotte, TtAccessoires, 13);

    // Demander si le joueur veut charger une partie
    printf("Voulez-vous charger une partie sauvegardée ? (Y/N) : ");
    char choix;
    scanf(" %c", &choix);
    if (choix == 'Y' || choix == 'y') { // Si le joueur veut charger une partie
        char nom_fichier[256];
        printf("Entrez le nom du fichier de sauvegarde : ");
        scanf("%s", nom_fichier);   // Lecture du nom du fichier
        charger_partie(nom_fichier, &niveau_actuel, &or_joueur, &MesPersonnages, &Sanitarium, &Taverne, &accessoires_joueur, &Roulotte, classes, TtAccessoires, 13);
        if (MesPersonnages == NULL || accessoires_joueur == NULL || Roulotte == NULL) {
            printf("Erreur de chargement ou fichier vide. Démarrage d'une nouvelle partie.\n");
            // Créer les personnages de départ
            initialiser_equipe_de_depart(personnages_disponibles, &MesPersonnages); 

            // Ajouter les accessoires de départ
            ajouter_accessoire_liste(&accessoires_joueur, &TtAccessoires[9]);   // Ajout de l'accessoire "Bague de Vie"
            ajouter_accessoire_liste(&accessoires_joueur, &TtAccessoires[10]);  // Ajout de l'accessoire "Calice de Jeunesse"
        }
    }
    else {
        // Créer les personnages de départ
        initialiser_equipe_de_depart(personnages_disponibles, &MesPersonnages); 

        // Ajouter les accessoires de départ
    
        ajouter_accessoire_liste(&accessoires_joueur, &TtAccessoires[9]);   // Ajout de l'accessoire "Bague de Vie"
        ajouter_accessoire_liste(&accessoires_joueur, &TtAccessoires[10]);  // Ajout de l'accessoire "Calice de Jeunesse"
    }

    

    char nom_fichier[256];
    printf("Entrez le nom du fichier où sauvegarde : ");
    scanf("%s", nom_fichier);   // Lecture du nom du fichier de sauvegarde
    printf("\n");

    while (niveau_actuel <= 10) {
        printf("█████████████████████████████████████████████████████████████████████████████████████████████████████████████████████ \n");
        printf("\n");
        printf("Niveau actuel : %d\n", niveau_actuel);  // Affichage du niveau actuel
        printf("Or du joueur : %d\n", or_joueur);   // Affichage de l'or du joueur
        int max_combattants;    // Nombre maximum de combattants
        if (niveau_actuel <= 5) {   
            max_combattants = 2;    // 2 combattants pour les 5 premiers niveaux
        } else {
            max_combattants = 3;    // 3 combattants pour les niveaux suivants
        }

        prs* combattants = NULL;
        selectionner_combattants(&MesPersonnages, &combattants, max_combattants);   // Sélection des combattants

        AccessoireDispo* accessoires_equipe = NULL;
        selectionner_accessoires(&accessoires_joueur, &accessoires_equipe, combattants);    // Sélection des accessoires

        prs* courant = combattants; 
        while (courant) {
            courant = courant->suivant;
        }

        EnnemiDispo* ennemi_courant = Listennemis;
        for (int i = 1; i < niveau_actuel; i++) {
            ennemi_courant = ennemi_courant->suivant;   // Sélection de l'ennemi en fonction du niveau
        }
        // Démarrer le combat
        demarrer_combat(combattants, ennemi_courant->ennemi, &or_joueur, TtAccessoires, &accessoires_joueur, &personnages_disponibles, &MesPersonnages, niveau_actuel, &personnageAjouter, &Taverne, &Sanitarium, &Roulotte, &TaverneQ, &SanitariumQ, classes);


        // Traiter les personnages au sanitarium
        traiter_sanitarium(&Sanitarium, &SanitariumQ, &MesPersonnages);
        // Gérer le sanitarium
        gerer_sanitarium(&Sanitarium, &SanitariumQ, &MesPersonnages);

        // Traiter les personnages à la taverne
        traiter_taverne(&Taverne, &TaverneQ, &MesPersonnages);
        
        // Gérer la taverne
        gerer_taverne(&Taverne, &TaverneQ, &MesPersonnages);

        // Proposer au joueur de passer à la roulotte
        gerer_achats(&Roulotte, &accessoires_joueur, &or_joueur);
        // Afficher le personnage ajouté 
        if (personnageAjouter != NULL) {
            printf("Personnage ajouté :\n");
            afficher_personnages(personnageAjouter);
        }
        niveau_actuel++;

        // Sauvegarder l'état après chaque tour
        sauvegarder_partie(nom_fichier, niveau_actuel, or_joueur, MesPersonnages, Sanitarium, Taverne, accessoires_joueur, Roulotte);
    }
    // Fin du jeu en cas de victoire ou de défaite
    printf("La partie est terminée.\n");
    return 0;
}

