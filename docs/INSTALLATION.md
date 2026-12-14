# Installation et lancement

## Prérequis

| Outil | Rôle |
|---|---|
| **gcc** (C11) | compilateur |
| **make** | compilation du projet (`mingw32-make` sous Windows) |
| **raylib** | bibliothèque graphique |

### Windows (MSYS2)

1. Installer [MSYS2](https://www.msys2.org/).
2. Dans le terminal **MSYS2 UCRT64**, installer gcc, make et raylib :
   ```sh
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-raylib
   ```
3. Ajouter `C:\msys64\ucrt64\bin` au `PATH` de Windows, pour pouvoir lancer `gcc` et `mingw32-make` depuis PowerShell ou VS Code.
4. Vérifier l'installation :
   ```sh
   gcc --version
   mingw32-make --version
   ```

### Linux

```sh
# Debian / Ubuntu
sudo apt install build-essential libraylib-dev

# Arch
sudo pacman -S base-devel raylib
```

Sous Linux, la commande est `make` au lieu de `mingw32-make`.

## Compiler et lancer

Toutes les commandes se lancent **depuis la racine du projet**, c'est-à-dire le dossier qui contient le `Makefile`.

| Commande | Effet |
|---|---|
| `mingw32-make` | compile le projet dans `build/` |
| `mingw32-make run` | compile si besoin, puis lance le programme |
| `mingw32-make clean` | supprime le dossier `build/` |

Le programme doit être lancé depuis la racine : les fichiers `config.conf` et `saves/` sont cherchés à partir de ce dossier. `mingw32-make run` s'en occupe.

## Configuration : `config.conf`

Le fichier `config.conf` n'est pas fourni : il est **créé à la racine au premier lancement**, avec les valeurs par défaut. Il contient les réglages du jeu au format `clé=valeur`. Les lignes qui commencent par `#` ou `;` sont des commentaires, et les lignes `[section]` servent seulement à organiser le fichier.

| Clé | Rôle | Valeurs acceptées | Défaut |
|---|---|---|---|
| `width`, `height` | taille de la fenêtre | > 0 | 1280, 720 |
| `volume` | volume sonore | entre 0 et 1 | 0.8 |
| `speed_battle` | vitesse des combats | 0 = x1, 1 = x2, 2 = passer | 0 |
| `border_none` … `border_darkness` | multiplicateur de stats de chaque bordure | > 0 | 1, 2, 3, 5, 10, 20 |
| `packs_per_hour` | packs gagnés par heure (recharge passive) | > 0 | 2 |
| `max_packs` | nombre maximum de packs en réserve | > 0 | 10 |

Fonctionnement :
- **Si le fichier est absent**, le programme le recrée avec les valeurs par défaut.
- **Une valeur invalide** (par exemple `width=-50`) est ignorée, et la valeur par défaut est gardée.
- **Une clé inconnue** est ignorée.

Les modifications sont prises en compte au lancement suivant, sans recompiler.

## Ce que fait le programme pour l'instant

`mingw32-make run` enchaîne quatre étapes :

1. **Tests unitaires** (terminal) : fonctions du joueur (création, XP et niveaux, monnaie) et de la configuration (lecture, écriture, valeurs par défaut). Chaque test affiche `OK`.
2. **Configuration** (terminal) : chargement de `config.conf` (ou création s'il est absent), puis affichage des valeurs lues.
3. **Combat simplifié** (terminal) : la feature principale du jeu. Deux camps de 4 cartes s'affrontent automatiquement : une carte contre une, chacun son tour, une carte K.O. est remplacée par la suivante, et le camp qui n'a plus de cartes perd. Chaque attaque est affichée, puis le gagnant.
4. **Fenêtre raylib** (proof of concept graphique) : elle s'ouvre à la taille lue dans `config.conf` et montre le résultat du combat (les 8 cartes avec leur ATK et leurs PV, les cartes K.O. et le gagnant). Fermer avec Échap.

Cette version simplifiée n'a pas encore les capacités, les supports, les bordures en combat ni la collection : les cartes du combat sont écrites dans `src/main.c`.

### Vérifier que la configuration fonctionne

Après un premier lancement, modifier `width=1280` en `width=800` et `height=720` en `height=600` dans `config.conf`, puis relancer avec `mingw32-make run` : la fenêtre s'ouvre plus petite, et le terminal affiche `fenêtre : 800 x 600`. Le résultat du combat est prévu pour une fenêtre d'au moins 800 × 600.

## Problèmes connus

- **`mingw32-make` introuvable** : `C:\msys64\ucrt64\bin` n'est pas dans le `PATH` (étape 3 de l'installation).
- **Accents mal affichés dans le terminal Windows** : `mingw32-make run` passe déjà le terminal en UTF-8. Si le programme est lancé directement, taper d'abord `chcp 65001`.
- **Lancer l'exécutable hors de MSYS2** : `build/cardclash.exe` a besoin de `libraylib.dll` et `glfw3.dll`, qui se trouvent dans `C:\msys64\ucrt64\bin`. Les copier à côté de l'exécutable s'il doit tourner sur une machine sans MSYS2.