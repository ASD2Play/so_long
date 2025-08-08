# so_long

Petit jeu 2D inspiré de Pacman, réalisé avec la librairie MLX42 dans le cadre du projet 42.

## 🎮 Principe du jeu

Le but est de collecter toutes les pièces sur la carte, puis d’atteindre la sortie :

- **Pièce argent** : +1 point
- **Pièce or** : +5 points
- La sortie (exit) n’apparaît qu’après avoir collecté toutes les pièces.

## 📦 Installation

Dépendances nécessaires (Linux/WSL) :

```sh
sudo apt update
sudo apt install build-essential cmake git libglfw3-dev libgl1-mesa-dev
```

Clonez et compilez MLX42 :

```sh
git clone https://github.com/codam-coding-college/MLX42.git
cd MLX42
cmake -B build
cmake --build build
```

Compilez ce projet :

```sh
gcc so_long.c -I../MLX42/include -L../MLX42/build -lmlx42 -lglfw -lGL -ldl -lpthread -lm -o so_long
```
_ou_
```sh
make
```

## 🚀 Utilisation

Lancez le jeu avec une map au format `.ber` :

```sh
./so_long maps/map1.ber
```

**Seules les maps valides au format `.ber` sont acceptées.**

Exemple de map valide :

```
11111
1P0C1
1C0E1
11111
```

- `1` : Mur (la carte doit être entièrement entourée)
- `P` : Joueur (1 seul)
- `E` : Sortie (1 seule, apparaît après avoir collecté toutes les pièces)
- `C` : Pièce à collecter (au moins 1 ; argent ou or selon le type)

## 🕹 Contrôles

| Touche  | Action    |
|---------|-----------|
| W / ↑   | Haut      |
| S / ↓   | Bas       |
| A / ←   | Gauche    |
| D / →   | Droite    |
| ESC     | Quitter   |

## 👀 Aperçu

_Ajoutez ici une capture d’écran du jeu :_

```markdown
![Aperçu du jeu](assets/screenshot.png)
```

## ✏️ Auteur

- ASD2Play
