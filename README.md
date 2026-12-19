# Chess M5Stack Joystick - StickC Plus2 et StickS3

Jeu d'échecs complet pour M5StickC Plus2 et M5StickS3 avec contrôle par joystick externe et intelligence artificielle intégrée.

## Description

Ce projet implémente un jeu d'échecs complet sur le M5StickC Plus2 et le M5StickS3, contrôlé via un joystick I2C externe. Le jeu propose une IA d'échecs puissante basée sur la bibliothèque [mcu-max](https://github.com/Gissio/mcu-max), avec 20 niveaux de difficulté ajustables permettant de s'adapter à tous les niveaux de joueurs.

## Caractéristiques

- ✅ Moteur d'échecs complet avec règles standard
- 🎮 Contrôle intuitif via joystick I2C
- 🤖 Intelligence artificielle avec 20 niveaux de difficulté
- 🎨 Choix de la couleur des pièces (blanc ou noir)
- 📊 Affichage des états de jeu (échec, échec et mat, pat)
- 🔊 Retour sonore pour les actions
- ⚡ Fonctionne sur ESP32 et ESP32-S3
- 🔄 Redémarrage rapide (double-clic sur le bouton A)

## Matériel requis

- **M5StickC Plus2** (ESP32) ou **M5StickS3** (ESP32-S3)
- **[Hat Joystick](https://docs.m5stack.com/en/hat/Hat_Joystick)** (I2C, adresse `0x38`, 100 kHz)

Les broches I2C dépendent de la carte, détectée au démarrage (`src/main.cpp`) :

| Carte | SDA | SCL |
|-------|-----|-----|
| M5StickC Plus2 | GPIO 0 | GPIO 26 |
| M5StickS3 | GPIO 8 | GPIO 0 |

> Le support du StickS3 compile mais n'a pas encore été validé sur le matériel. La page M5Stack du Hat Joystick ne mentionne pas cette carte : son câblage est déduit des connecteurs.

## Installation

### Prérequis

- [PlatformIO](https://platformio.org/) installé

Les bibliothèques sont téléchargées automatiquement.

### Étapes d'installation

1. Cloner le dépôt :
```bash
git clone https://github.com/clementvp/chess-m5stack-joystick-stickcplus2.git
cd chess-m5stack-joystick-stickcplus2
```

2. Compiler et téléverser, selon votre carte :
```bash
pio run -e m5stack-stickc-plus2 -t upload   # StickC Plus2 (environnement par défaut)
pio run -e m5stack-sticks3 -t upload        # StickS3
```

Sur le StickS3, pour passer en mode téléchargement : branchez l'USB, puis maintenez le bouton d'alimentation jusqu'à ce que la LED verte clignote.

3. Monitorer la sortie série (optionnel) :
```bash
pio device monitor
```

## Utilisation

### Contrôles du joystick

- **Haut/Bas** : Choisir le niveau, ou changer la valeur sélectionnée
- **Gauche/Droite** : Choisir la couleur, ou changer de champ pendant la saisie d'un coup
- **Bouton** : Valider
- **Double-clic sur le bouton A** : Redémarrer le jeu

### Déroulement d'une partie

1. **Choix de la couleur** : blanc ou noir
2. **Choix de la difficulté** : un niveau de 1 à 20
3. **Jeu** : saisissez la case de départ puis la case d'arrivée (lettre a-h, puis chiffre 1-8), et validez
4. **Tour de l'IA** : l'IA calcule et joue ; appuyez sur le bouton pour reprendre la main
5. **Fin de partie** : mat ou pat

### Niveaux de difficulté

Le jeu propose 20 niveaux progressifs :

| Niveau | Nœuds max | Profondeur max | Temps estimé |
|--------|-----------|----------------|--------------|
| 1      | 300       | 10             | Très rapide  |
| 5      | 2,500     | 12             | Rapide       |
| 10     | 16,000    | 15             | Moyen        |
| 15     | 75,000    | 17             | Long         |
| 20     | 280,000   | 20             | Très long    |

La force est réglée surtout par le nombre de nœuds. La profondeur est une limite stricte dans mcu-max 2.0.0 : la garder large évite d'affaiblir l'IA.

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
- **Pins** : selon la carte (voir [Matériel requis](#matériel-requis))

### Environnements PlatformIO

- `m5stack-stickc-plus2` : environnement par défaut, téléversement à 1,5 Mbps
- `m5stack-sticks3` : configuration [recommandée par M5Stack](https://docs.m5stack.com/en/core/StickS3)
- Niveau de débogage 5 et moniteur série à 115 200 bauds pour les deux

## Dépendances

- **[mcu-max](https://github.com/Gissio/mcu-max)** 2.0.0 : moteur d'échecs pour microcontrôleurs
- **M5Unified** : bibliothèque M5Stack commune aux deux cartes
- **M5PM1** : puce d'alimentation du StickS3 (recommandée par M5Stack)
- **Wire** et **Arduino Framework**

## Développement

### Compilation

```bash
pio run -e m5stack-stickc-plus2
pio run -e m5stack-sticks3
```

### Téléversement

```bash
pio run -e <environnement> -t upload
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

Développé pour M5StickC Plus2 et M5StickS3 avec PlatformIO

## Licences des composants

Ce projet utilise les composants suivants sous différentes licences :

### Bibliothèques tierces

- **mcu-max** : moteur d'échecs, par Gissio
  - Licence : MIT
  - https://github.com/Gissio/mcu-max

- **M5Unified**, **M5GFX** et **M5PM1** : bibliothèques officielles M5Stack
  - Licence : MIT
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

- Un double-clic sur le bouton A redémarre l'ESP32
- Le jeu affiche les messages d'échec, de mat et de pat
- Les coups invalides déclenchent un message d'erreur avec un délai de 2 secondes
- Le son est activé pour chaque action validée
