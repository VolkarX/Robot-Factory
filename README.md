# Robot-Factory

**⚠️ Avertissement ⚠️**
*Ceci est un projet réalisé dans le cadre du cursus d'Epitech. Il est strictement interdit de copier, de s'approprier, de réutiliser ou de s'inspirer de ce code pour vos propres projets Epitech sous peine de sanction pour triche (Norme Epitech).*

## Description

**Robot-Factory** (ou assembleur) est un programme développé en C dans le cadre du projet Corewar (module G-CPE-200). Son objectif principal est de prendre en entrée un fichier écrit en langage d'assemblage (extension `.s`) représentant un "champion" et de le traduire en bytecode (`.cor`) compréhensible et exécutable par la Machine Virtuelle (Virtual Machine) de Corewar.

## Fonctionnalités

- Analyse lexicale et syntaxique (parsing) du code assembleur Corewar.
- Extraction de l'en-tête du champion (nom de ce dernier ainsi que sa description/commentaire).
- Conversion des instructions (mnémoniques et registres) en opcodes et codage binaire associés (arguments de types Direct, Indirect, Registre).
- Génération d'un fichier exécutable `.cor` correctement structuré et formaté dans les normes 빅-endian.

## Prérequis

- Un compilateur C (le `Makefile` utilise `clang`)
- GNU `make`

## Compilation

Le projet intègre un `Makefile` à sa racine avec différentes règles :

- `make` ou `make all`: Compile le projet et génère le binaire `robot-factory`.
- `make clean` : Nettoie les fichiers objets (`.o`) et les fichiers temporaires.
- `make fclean` : Effectue un `clean` complet et supprime également l'exécutable généré.
- `make re` : Repart d'une base propre (`fclean` puis `all`).
- `make valgrind` : Compile le projet avec les options de debug (`-g3`) et lance le programme via Valgrind pour vérifier les fuites de mémoire.

## Utilisation

```bash
./robot-factory file_name[.s]
```

### Arguments
- `file_name.s` : Le fichier en langage d'assemblage à convertir.

### Options
- `-h` : Affiche l'aide et la description du programme.

### Exemple
```bash
./robot-factory test/G-CPE-200_champions/abel.s
```
*Le programme va alors créer un fichier `abel.cor` contenant le bytecode.*

## Structure du dépôt

```text
.
├── include/           # Fichiers d'en-têtes (.h)
├── src/               # Code source principal (.c)
│   ├── parsing/       # Fichiers gérant l'analyse lexicale/syntaxique du .s
│   ├── main.c         # Point d'entrée
│   ├── op.c           # Table de référence des instructions Corewar
│   ├── write_cor.c    # Fonctions pour générer le fichier .cor binaire
│   └── utils.c        # Utilitaires divers
└── test/              # Exemples de champions, binaires Epitech fournis pour tester
```
