# Chess M5Stack Joystick - StickCPlus2

Jeu d'échecs complet pour M5StickC Plus2 avec contrôle par joystick externe et intelligence artificielle intégrée.

## Description

Ce projet implémente un jeu d'échecs complet sur le M5StickC Plus2, contrôlé via un joystick I2C externe. Le jeu propose une IA d'échecs puissante basée sur la bibliothèque mcu-max, avec 20 niveaux de difficulté ajustables permettant de s'adapter à tous les niveaux de joueurs.

## Caractéristiques

- ✅ Moteur d'échecs complet avec règles standard
- 🎮 Contrôle intuitif via joystick I2C
- 🤖 Intelligence artificielle avec 20 niveaux de difficulté
- 🎨 Choix de la couleur des pièces (blanc ou noir)
- 📊 Affichage des états de jeu (échec, échec et mat, pat)
- 🔊 Retour sonore pour les actions
- ⚡ Optimisé pour ESP32 avec support PSRAM
- 🔄 Redémarrage rapide (double-clic sur le bouton A)

## Matériel requis

- **M5StickC Plus2** (ESP32-PICO)
- **Joystick I2C** connecté à l'adresse `0x38`
  - SDA: GPIO 0
  - SCL: GPIO 26
  - Fréquence I2C: 100 kHz

## Installation

### Prérequis

- [PlatformIO](https://platformio.org/) installé
- Accès à la bibliothèque privée [mcu-max](https://github.com/clementvp/mcu-max)

### Étapes d'installation

1. Cloner le dépôt :
```bash
git clone <url-du-repo>
cd chess-m5stack-joystick-stickcplus2
```

2. Compiler et téléverser :
```bash
pio run --target upload
```

3. Monitorer la sortie série (optionnel) :
```bash
pio device monitor
```

## Utilisation

### Contrôles du joystick

- **Haut/Bas** : Navigation dans les menus et sélection de ligne
- **Gauche/Droite** : Sélection de colonne ou choix de couleur
- **Bouton** : Valider la sélection
- **Double-clic bouton A (M5StickC)** : Redémarrer le jeu

### Déroulement d'une partie

1. **Choix de la couleur** : Sélectionnez blanc ou noir
2. **Choix de la difficulté** : Choisissez un niveau de 1 à 20
3. **Jeu** :
   - Sélectionnez la ligne de départ (FROM ROW)
   - Sélectionnez la colonne de départ (FROM COL)
   - Sélectionnez la ligne d'arrivée (TO ROW)
   - Sélectionnez la colonne d'arrivée (TO COL)
   - Validez le coup
4. **Tour de l'IA** : L'IA calcule et joue automatiquement
5. **Fin de partie** : Affichage du résultat (mat, pat, abandon)

### Niveaux de difficulté

Le jeu propose 20 niveaux progressifs :

| Niveau | Nœuds max | Profondeur | Temps estimé |
|--------|-----------|------------|--------------|
| 1      | 300       | 2          | Très rapide  |
| 5      | 2,500     | 3          | Rapide       |
| 10     | 16,000    | 5          | Moyen        |
| 15     | 75,000    | 6          | Long         |
| 20     | 280,000   | 9          | Très long    |

Les niveaux supérieurs à 15 peuvent nécessiter plusieurs secondes de calcul par coup.

## Structure du projet

```
├── include/              # Fichiers d'en-tête
│   ├── ai_move.h        # Gestion des coups de l'IA
│   ├── chooseColor.h    # Sélection de couleur
│   ├── chooseDifficulty.h # Sélection de difficulté
│   ├── constants.h      # Constantes globales
│   ├── gameover.h       # Écran de fin de partie
│   ├── inGame.h         # Interface de jeu principale
│   ├── initGame.h       # Initialisation du jeu
│   ├── joystick_utils.h # Utilitaires joystick
│   ├── move_utils.h     # Utilitaires de mouvement
│   ├── player_move.h    # Gestion des coups du joueur
│   ├── square_utils.h   # Utilitaires d'échiquier
│   └── state.h          # Machine à états
├── src/                 # Fichiers source (.cpp)
├── platformio.ini       # Configuration PlatformIO
└── README.md           # Ce fichier
```

## Machine à états

Le jeu utilise une machine à états pour gérer le flux du jeu :

```
INIT → CHOOSECOLOR → CHOOSEDIFFICULTY → INGAME ⇄ PLAYERMOVE ⇄ AIMOVE → GAMEOVER
                                                      ↓
                                                  (boucle de jeu)
```

## Configuration technique

### Paramètres I2C

- **Adresse joystick** : `0x38`
- **Seuil de détection** : 80 (sur une échelle de -127 à 127)
- **Pins** : SDA=0, SCL=26

### Optimisations

- Support PSRAM activé
- Correction du bug de cache PSRAM ESP32
- Niveau de débogage maximum (niveau 5)
- Vitesse de téléversement : 1,5 Mbps
- Vitesse du moniteur série : 115,200 bauds

## Dépendances

- **M5StickCPlus2** (v1.0.2) : Bibliothèque officielle M5Stack
- **mcu-max** : Moteur d'échecs optimisé pour microcontrôleurs
- **Wire** : Communication I2C
- **Arduino Framework** : Framework de base

## Développement

### Compilation

```bash
pio run
```

### Téléversement

```bash
pio run --target upload
```

### Nettoyage

```bash
pio run --target clean
```

### Moniteur série

```bash
pio device monitor -b 115200
```

## Débogage

Le projet inclut un niveau de débogage élevé (`CORE_DEBUG_LEVEL=5`). Les messages de débogage sont disponibles via le moniteur série.

## Auteur

Clément Van Peuter

Développé pour M5StickC Plus2 avec PlatformIO

## Licences des composants

Ce projet utilise les composants suivants sous différentes licences :

### Bibliothèques tierces

- **mcu-max** : Moteur d'échecs optimisé pour microcontrôleurs
  - Licence : MIT License
  - Fork de : https://github.com/Gissio/mcu-max
  - Repository du fork : https://github.com/clementvp/mcu-max
  - La licence MIT permet l'utilisation libre, y compris dans ce projet

- **M5StickCPlus2** : Bibliothèque officielle M5Stack
  - Licence : MIT License
  - Copyright (c) M5Stack

### Projet global

Le code source de ce projet (hors bibliothèques tierces) est sous licence CC BY-NC-SA 4.0.

## Licence

**CC BY-NC-SA 4.0** (Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International)

Ce projet est sous licence Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International.

Vous êtes libre de :
- ✅ **Partager** : copier et redistribuer le matériel sous n'importe quel format
- ✅ **Adapter** : remixer, transformer et créer à partir du matériel

Selon les conditions suivantes :
- 📝 **Attribution** : Vous devez créditer l'œuvre, fournir un lien vers la licence et indiquer si des modifications ont été effectuées
- 🚫 **Pas d'utilisation commerciale** : Vous ne pouvez pas utiliser le matériel à des fins commerciales
- 🔄 **Partage dans les mêmes conditions** : Si vous remixez, transformez ou créez à partir du matériel, vous devez diffuser vos contributions sous la même licence que l'original

Pour plus d'informations : https://creativecommons.org/licenses/by-nc-sa/4.0/

## Contributions

Les contributions sont les bienvenues ! N'hésitez pas à ouvrir une issue ou une pull request.

## Notes

- Un double-clic sur le bouton A du M5StickC redémarre l'ESP32
- Le jeu affiche les messages d'échec et d'échec et mat
- Les coups invalides déclenchent un message d'erreur avec un délai de 2 secondes
- Le son est activé pour chaque action validée
