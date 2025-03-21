# 🎴 Projet Jeu de Cartes

## 📌 Description

Ce projet implémente un jeu de cartes interactif où plusieurs joueurs s'affrontent selon des règles définies.  
Il inclut la gestion des cartes, des joueurs, du plateau et une interface pour les interactions.  

## 📂 Structure du projet

- `card.h` : Gestion des cartes (création, manipulation, identification).
- `player.h` : Gestion des joueurs (création, gestion des mains et des cartes jouées).
- `board.h` : Gestion du plateau de jeu (organisation des cartes et des joueurs).
- `interface.h` : Interface utilisateur pour les interactions et l'affichage.
- `main.c` : Point d’entrée du programme.

## 🚀 Fonctionnalités principales

✅ Gestion complète des cartes et des joueurs.  
✅ Système de tours de jeu et règles associées.  
✅ Affichage du plateau et interactions via l’interface.  
✅ Gestion des stratégies et actions des joueurs.  
✅ Mécanisme de fin de partie et annonce du gagnant.  

## ⚙️ Compilation et exécution

### 🔨 Compilation

Pour compiler le projet, exécutez la commande suivante dans le terminal :  
```sh``
make
### 🎮 Jouer au jeu
Une fois le projet compilé, exécutez l'exécutable du jeu en utilisant cette commande :
```./bin/projet```

## 📖 Générer la documentation
La documentation du projet est générée avec Doxygen. Pour la créer, exécutez la commande suivante dans le terminal :
```make doc```

## 🧹 Nettoyage
Pour supprimer les fichiers compilés et l’exécutable, utilisez :
```make clean```