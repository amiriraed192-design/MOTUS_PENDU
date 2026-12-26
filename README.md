# Le Pendu & Motus

Deux jeux de lettres en langage C, jouables dans la console. Le joueur choisit un pseudo et un niveau de difficulté, puis tente de découvrir un mot tiré d’un dictionnaire.

## Les jeux

- **Le Pendu** : proposez une lettre à la fois. Les lettres présentes dans le mot sont dévoilées et les erreurs consomment des tentatives.
- **Motus** : proposez un mot entier. Le programme indique les lettres bien placées, mal placées ou absentes.

Les deux jeux proposent des niveaux de difficulté, un chronomètre, une aide et un classement des joueurs avec sauvegarde des scores.

## Fichiers du projet

| Fichier | Rôle |
| --- | --- |
| `main.c` | Code source du programme |
| `1mot.txt` | Dictionnaire du niveau facile |
| `2mot.txt` | Dictionnaire du niveau intermédiaire |
| `3mot.txt` | Dictionnaire du niveau difficile |
| `rapport_detaille_pendu_motus.pdf` | Rapport expliquant le projet et les fonctions |
| `alpha.txt` | Alphabet utilisé par le Pendu, créé pendant la partie |
| `pseudo.txt` et `pseudo2.txt` | Scores des joueurs, enregistrés au format binaire |

## Compiler et lancer

Avec GCC, ouvrez un terminal dans le dossier qui contient `main.c` et les trois dictionnaires.

Sous Windows avec GCC

```sh
gcc -std=c99 main.c -o jeux.exe
./jeux.exe
```

Sous Linux ou macOS

```sh
gcc -std=c99 main.c -o jeux
./jeux
```

Vous pouvez aussi ouvrir le fichier `main.c` dans Code::Blocks et lancer la compilation. Exécutez le programme depuis le dossier contenant les dictionnaires pour qu’il puisse les retrouver.

## Utilisation

1. Choisissez `1` pour le Pendu, `2` pour Motus ou `3` pour quitter.
2. Saisissez votre pseudo et choisissez la difficulté.
3. Proposez une lettre ou un mot selon le jeu. Tapez `?` pour demander l’aide disponible.
4. À la fin, consultez le score ou le classement, rejouez ou revenez au menu.

## À propos

Le projet a été réalisé dans le cadre du module ASD1 en C. Le rapport décrit la démarche, les fonctions et les règles des deux jeux.

##Utilisation de l’IA

J’ai conçu et développé ce projet. J’ai utilisé l’IA pour m’aider à corriger certains bugs et à comprendre de nouveaux concepts en C. Il s’agit de mon premier projet dans ce langage.
