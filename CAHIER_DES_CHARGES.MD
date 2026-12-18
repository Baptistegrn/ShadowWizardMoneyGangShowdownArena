# Presentation
- Titre: Moteur de jeu multijoueur 2d et jeu Shadow Wizard Money Gang Showdown Arena
- Genre: Jeu PVP en multijoueur d'arène
- Plateformes: Ordinateurs (Linux, Windows, Mac, ARM et x86_64), Android (arm32/arm64/x86_64), iOS, Web si possible
# Gameplay principales
On choisit son joueur et on combat les autres en utilisant les spécificités de notre personnage.
Il y a différents modes de jeux, FFA ou capture du drapeau.

# Systèmes
## Réseau avec serveur authoritaire
- Fragmentation des messages en paquets
- Transport au choix (UDP sur natif, WebRTC pour web)
- Envoi des inputs des clients au serveur
- Broadcast de snapshots (serialization delta si possible)
- Réconciliation entre monde du client et snapshots du serveur
- Anticheat basique
## Rendu graphique
- Sprites joueurs qui peuvent regarder dans les 8 directions
- Animations deplacements, attaques corps a corps, attaque distance
## Physique
- Marche avec formes de hitbox de base, rectangles, spheres, ellipses
- Ne ralentit pas trop le jeu, le laisse tourner a 60 FPS
- Pensée pour un nombre d'objet relativement petit $(< 1000)$
## Lobbys
- Possibilité de mettre un mot de passe
- Possibilité d'utiliser une carte custom
- Ecran pour que les joueurs choisisse
- Utiliser une technologie deja faite et déployé quelquepart pour le listage des matchs
## Cartes
- Basé sur des tiles: Une texture et une layer (impassable, passable par projectile, passable par tout)
- Pas de taille max mais pas colossales non plus
- Points de spawns et point des drapeaux marquées
## Editeur de cartes
- Inclut dans le jeu
- Export possible pour les joueurs
- Validation des cartes

# Technologies
- Moteur: Moteur de jeu custom
- Langage: C++
- Système de compilation: CMake
## Bibliothèques
- Gestion inputs, rendus, fenetrage: SDL3
- Transport UDP natif: boost::asio
- Transport WebRTC sur web: libdatachannel
- Type hashmap: boost::unordered
- Fonctions de log: quill
- Types de math: hlslpp
- Framework de tests: Catch2
- Fonctions formattage de text: fmt

# User stories
## Utilisateur (jouer)
1. Ouvrir jeu
2. Choisir et se connecter un lobby (privé avec mot de passe ou public)
3. Choisir un perso
4. Jouer
## Utilisateur (créer serveur et jouer)
1. Ouvrir jeu
2. Créer un lobby (public ou privé avec mot de passe)
3. Choisir carte et mode de jeu (possibilité de mettre carte custom)
4. Lancer partie
5. Attendre que des gens se connectent
6. Jouer
