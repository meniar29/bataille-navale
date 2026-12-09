# Bataille Navale Stratégique (langage C)

Mini-projet en langage C : jeu de bataille navale en mode console, jouable
contre l'ordinateur ou à deux joueurs, avec sauvegarde et reprise de partie.

**Établissement :** [ENSI / 2026]
**Groupe :** [Groupe Numero 2 "Les ondes positives"]

## Membres de l'équipe

| Membre | Rôle | Fichiers |
|---|---|---|
| Emna Akeri | Données, placement, historique (liste chaînée) | structures.h, grille.c/.h, historique.c/.h |
| Mariem Benchrifia | Tirs, suivi de l'état, annulation (pile) | tirs.c/.h, pile.c/.h |
| Meniar Ammeri | Boucle de jeu, IA (file) | jeu.c/.h, ordinateur.c/.h, file.c/.h |
| Eya Garrach | Interface console, sauvegarde, menu | interface.c/.h, sauvegarde.c/.h, main.c |

## Fonctionnalités

### Modules obligatoires
1. **Grilles et flottes** : grille 10x10 par joueur, flotte de 5 bateaux
   (porte-avions 5, croiseur 4, contre-torpilleur 3, sous-marin 3, torpilleur 2).
2. **Placement** : manuel ou aléatoire, avec vérification (hors grille, chevauchement).
3. **Tirs** : résultat manqué, touché ou coulé ; tir sur une case déjà visée refusé.
4. **Tours et fin de partie** : alternance des joueurs, détection du vainqueur.
5. **Suivi de l'état** : bateaux touchés/coulés, cases déjà attaquées, bateaux restants.
6. **Sauvegarde et reprise** : enregistrement dans un fichier texte et rechargement.

### Modules complémentaires
1. **IA intelligente (file)** : après un touché, l'ordinateur enfile les cases voisines
   et les teste dans l'ordre ; sinon il tire au hasard.
2. **Historique et annulation (liste chaînée + pile)** : journal de tous les tirs et
   possibilité d'annuler les derniers coups (touche U).

## Structures de données avancées et justification

| Structure | Rôle dans le programme | Pourquoi ce choix |
|---|---|---|
| **Liste chaînée** (Historique) | Journal de tous les coups (affichage, sauvegarde) | Nombre de tirs inconnu à l'avance, insertion en tête en O(1) |
| **Pile** (Pile) | Annulation des coups | LIFO : le dernier coup joué est le premier annulé |
| **File** (File) | Cibles de l'IA après un touché | FIFO : les cases sont testées dans l'ordre de découverte |

Les trois structures sont implémentées en listes chaînées avec `malloc`/`free`,
sans taille maximale. Elles contiennent des données typées (Coup, cases)
plutôt que des `void *`, ce qui simplifie le code et limite les erreurs.

## Organisation du dépôt

```
bataille-navale/
├── README.md
├── Makefile
├── src/
│   ├── main.c              menu principal
│   ├── structures.h        types communs (Bateau, Joueur, Coup, Partie...)
│   ├── grille.c/.h         grilles, flottes, placement
│   ├── historique.c/.h     liste chaînée des coups
│   ├── tirs.c/.h           tirs, état, annulation
│   ├── pile.c/.h           pile (annulation)
│   ├── file.c/.h           file (cibles de l'IA)
│   ├── ordinateur.c/.h     intelligence de l'ordinateur
│   ├── jeu.c/.h            boucle de jeu
│   ├── interface.c/.h      affichage et saisies console
│   └── sauvegarde.c/.h     sauvegarde et chargement
└── data/
    └── sauvegarde_test.txt partie à moitié jouée pour tester le chargement
```

## Compilation et exécution

Prérequis : un compilateur C (gcc) et, de préférence, make.

```bash
git clone https://github.com/meniar29/bataille-navale.git
cd bataille-navale
make
./bataille
```

Sans make :

```bash
gcc -Wall -Wextra -std=c99 src/*.c -o bataille
./bataille
```

Sous Windows (MSYS2 / Git Bash), l'exécutable est `bataille.exe`.
Nettoyage : `make clean`.

### Tester sans Git (téléchargement du ZIP)

Il n'est pas nécessaire d'utiliser Git pour tester le projet.

1. Sur la page GitHub du dépôt, cliquer sur le bouton vert **Code**, puis sur **Download ZIP**.
2. Décompresser le fichier (clic droit puis « Extraire tout » sous Windows). Le dossier obtenu s'appelle `bataille-navale-main` (ou `bataille-navale-master`).
3. Ouvrir un terminal dans ce dossier et vérifier qu'il contient `Makefile` et `src` :

```bash
cd chemin/vers/bataille-navale-main
ls
```

4. Compiler et lancer le jeu :

```bash
make
./bataille
```

Sans `make`, une seule commande suffit :

```bash
gcc -Wall -Wextra -std=c99 src/*.c -o bataille
./bataille
```

### Sous Windows

Il faut un compilateur C. La solution la plus simple est d'installer [MSYS2](https://www.msys2.org), puis, dans le terminal « MSYS2 MinGW64 » :

```bash
pacman -S mingw-w64-x86_64-gcc make
cd /c/Users/NOM/Downloads/bataille-navale-main
make
./bataille.exe
```

Sans `make` : `gcc -Wall -Wextra -std=c99 src/*.c -o bataille.exe`

### Sans rien installer

Sur la page GitHub du dépôt : **Code**, onglet **Codespaces**, **Create codespace**. Un terminal s'ouvre dans le navigateur avec `gcc` et `make` déjà installés, puis :

```bash
make
./bataille
```
## Comment jouer

Menu principal :

1. Jouer contre l'ordinateur
2. Jouer à deux joueurs
3. Charger une partie
4. Quitter

À chaque tour, saisir une case (lettre = ligne, nombre = colonne) :

| Saisie | Effet |
|---|---|
| `B5` (ou `b5`, `B 5`) | Tirer sur la case B5 |
| `U` | Annuler (1 coup à deux joueurs, 2 coups contre l'ordinateur) |
| `S` | Sauvegarder dans `sauvegarde.txt` |
| `Q` | Quitter la partie |

Légende : `B` bateau, `X` touché, `O` manqué, `~` inconnu.
En mode deux joueurs, l'écran est effacé entre les tours pour cacher les grilles.

## Persistance des données

- **Fichier :** `sauvegarde.txt` (créé dans le dossier où le jeu est lancé).
- **Format :** texte lisible : en-tête de version `BATAILLE_NAVALE_V1`, mode, tour,
  flottes et grilles de tirs des deux joueurs, cibles de l'IA, historique et pile.
- **Justification :** un format texte est facile à vérifier et à déboguer à la main.
  L'historique et la pile sont sauvegardés, donc l'annulation fonctionne après
  rechargement.
- **Jeu de données :** pour tester le chargement, copier
  `data/sauvegarde_test.txt` à la racine sous le nom `sauvegarde.txt`, puis choisir
  « Charger une partie ».

## Fiabilité

- Saisies contrôlées (`fgets` + analyse) : entrées vides, hors grille, caractères
  parasites refusés sans plantage.
- Tir sur une case déjà visée refusé.
- Sauvegarde sûre : écriture dans un fichier temporaire puis renommage.
- Chargement vérifié : en-tête, bornes, cohérence des données ; en cas de fichier
  invalide, retour au menu avec un message clair.
- Mémoire : chaque `malloc` est testé et chaque liste, pile et file est libérée en
  fin de partie (`partie_liberer`).

## Choix de conception

- **Séparation affichage / logique** : toute l'interface est dans `interface.c`.
- **Deux grilles par joueur** : les bateaux (cachés) et les tirs reçus ; la grille
  adverse affichée n'utilise que les tirs, donc aucune fuite d'information.
- **`Coup` contient `bateau_idx`** : permet d'inverser exactement l'effet d'un tir
  lors d'une annulation.
- **`Partie` regroupe tout l'état** : pas de variables globales, sauvegarde simplifiée.

## Auteurs

EmnaAkeri MariemBenchrifia MeniarAmmeri EyaGarrach : 2026/2027
