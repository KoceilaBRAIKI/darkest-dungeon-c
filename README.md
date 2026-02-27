# Darkest Dungeon — Jeu Tactique en C

Projet universitaire réalisé en **Licence 2 Informatique** à l'Université Gustave Eiffel (2024-2025).

Un jeu de rôle tactique au tour par tour en ligne de commande, inspiré du jeu *Darkest Dungeon*, développé entièrement en **C** avec gestion dynamique de la mémoire.

---

## Présentation

Le joueur constitue une équipe de héros et affronte 10 ennemis successifs de difficulté croissante. Entre chaque combat, il gère les ressources de son équipe : soins, stress, équipements et achats.

**Mécaniques principales :**
- Combats au tour par tour (attaque, défense, restauration)
- Gestion du stress et des points de vie
- Équipement de personnages via des accessoires
- Sanitarium (soins HP) et Taverne (réduction du stress) avec système de **queue**
- Boutique (la Roulotte) pour acheter des accessoires avec l'or gagné
- **Sauvegarde et chargement** de partie via fichier texte

---

## Structures de données

Le projet repose sur des **listes chaînées dynamiques** pour gérer les personnages, ennemis et accessoires :

- `Personnage` — nom, classe, HP, stress, accessoires équipés
- `Ennemi` — niveau, attaque physique, attaque de stress
- `Accessoire` — bonus d'attaque, défense, HP, restauration, réduction de stress
- `Classe` — Furie, Vestale, Chasseur de primes, Maître chien

---

## Compilation & Exécution

**Prérequis :** GCC ou Clang

```bash
# Avec GCC
gcc -std=c17 -Wall braiki_koceila.c -o darkest_dungeon

# Avec Clang
clang -std=c17 -Wall braiki_koceila.c -o darkest_dungeon

# Lancement
./darkest_dungeon
```

---

## Fonctionnalités

| Fonctionnalité | Description |
|---|---|
| Sélection des combattants | 1-2 personnages (niveaux 1-5), puis 1-3 (niveaux 6-10) |
| Accessoires | Jusqu'à 2 par personnage, retirés après le combat |
| Récompenses | Or + accessoire aléatoire après chaque victoire |
| Nouveaux personnages | Débloqués aux niveaux 2, 4, 6 et 8 |
| Sanitarium | Soins HP entre les combats (queue FIFO) |
| Taverne | Réduction du stress (queue FIFO, sortie automatique) |
| Roulotte | Achat d'accessoires avec l'or |
| Sauvegarde | Persistance complète de l'état du jeu dans un fichier |

---

## Architecture du code

```
braiki_koceila.c
├── Structures        → Classe, Personnage, Ennemi, Accessoire + listes chaînées
├── Gestion équipe    → Création, sélection, affichage des personnages
├── Combat            → Tours, actions, calcul des dégâts, fin de combat
├── Entre-combats     → Sanitarium, Taverne, Roulotte
└── Sauvegarde        → Lecture/écriture fichier texte
```

---

## Auteur

**BRAIKI Koceila** — Licence 2 Informatique, Université Gustave Eiffel  
TD/TP 1 — Janvier 2025
