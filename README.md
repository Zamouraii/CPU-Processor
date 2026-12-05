# Simulateur de processeur 32 bits

[![Build & tests](https://github.com/Zamouraii/CPU-Processor/actions/workflows/build.yml/badge.svg)](https://github.com/Zamouraii/CPU-Processor/actions/workflows/build.yml)
![Langage C](https://img.shields.io/badge/langage-C11-blue)

Un **assembleur** et un **simulateur de processeur**, écrits en C, pour un processeur RISC 32 bits pédagogique.
Le programme lit un fichier en langage assembleur, vérifie sa syntaxe, le traduit en code machine, puis l'exécute instruction par instruction sur un processeur simulé (32 registres, drapeaux d'état, 64 Kio de mémoire).

> **English** — *A 32-bit CPU simulator and two-pass assembler written in C, built for a computer architecture course. The rest of this page is in French.*

---

## Sommaire

- [Démonstration](#démonstration)
- [Compiler et lancer](#compiler-et-lancer)
- [Fonctionnement](#fonctionnement)
- [Architecture du processeur](#architecture-du-processeur)
- [Jeu d'instructions](#jeu-dinstructions)
- [Écrire un programme](#écrire-un-programme)
- [Exemples fournis](#exemples-fournis)
- [Points techniques](#points-techniques)
- [Limites connues et pistes d'amélioration](#limites-connues-et-pistes-damélioration)
- [Structure du dépôt](#structure-du-dépôt)
- [Auteurs](#auteurs)

---

## Démonstration

Le programme [`examples/factorielle.asm`](examples/factorielle.asm) calcule `n!` :

```asm
        in r1               ; r1 = n
        add r2, r0, #1      ; r2 = 1
boucle: mul r2, r2, r1      ; r2 = r2 * r1
        sub r1, r1, #1      ; r1 = r1 - 1
        jzc boucle          ; tant que r1 != 0
        out r2              ; affiche n!
        hlt
```

```text
$ ./simulateur examples/factorielle.asm
Analyse de la syntaxe...
Succes ! Le programme est valide!

Traduction en cours...
Execution du fichier hexadecimal en cours...
Entrez une valeur : 5
Sortie : 120
hlt atteint, fin du programme
```

Au passage, le simulateur a produit le code machine du programme dans `hexa.txt` (une instruction de 32 bits par ligne) :

```text
E0400000   in  r1
18810001   add r2, r0, #1
28840001   mul r2, r2, r1
20430001   sub r1, r1, #1
B8010008   jzc boucle        (boucle = adresse 8)
E8800000   out r2
F8000000   hlt
```

Si le programme contient une erreur, elle est signalée avec son numéro de ligne :

```text
$ ./simulateur examples/erreur_syntaxe.asm
Analyse de la syntaxe...
Erreur syntaxe ligne 4 : Arguments de OPERATIONS invalides
Echec lors de l'analyse syntaxique
```

---

## Compiler et lancer

Il suffit d'un compilateur C (GCC ou Clang), sans aucune autre dépendance.

**1. Récupérer le projet** : bouton vert **Code → Download ZIP** en haut de cette page, ou bien :

```bash
git clone https://github.com/Zamouraii/CPU-Processor.git
cd CPU-Processor
```

**2. Compiler** :

```bash
gcc -Wall -o simulateur src/*.c
```

**3. Lancer un programme** :

```bash
./simulateur examples/factorielle.asm
```

Le programme demande une valeur : tapez par exemple `5` puis Entrée, il affiche `Sortie : 120`.
Pour essayer votre propre programme, écrivez-le dans un fichier texte en suivant les [règles d'écriture](#écrire-un-programme), puis lancez `./simulateur mon_programme.asm`.

Sous Windows, avec [MinGW / MSYS2](https://www.msys2.org/) : `gcc -Wall -o simulateur.exe src/*.c` puis `simulateur.exe examples\factorielle.asm`.

Avec `make` : `make` compile, et `make test` lance tous les exemples en vérifiant leurs résultats. Ces tests sont aussi relancés automatiquement sous Linux et macOS à chaque modification, via GitHub Actions.

---

## Fonctionnement

Le programme enchaîne trois étapes, chacune dans son propre module :

```mermaid
flowchart TD
    A["programme .asm"] --> B["1. Vérification de la syntaxe<br/>verif_syntaxe.c"]
    B -- "erreur" --> X["message d'erreur<br/>avec numéro de ligne"]
    B -- "programme valide" --> C["2. Traduction en code machine<br/>traducteur.c"]
    C -- "binaire.txt → hexa.txt" --> D["3. Exécution<br/>execution.c"]
    D --> E["sorties du programme"]
```

1. **Vérification de la syntaxe** ([`src/verif_syntaxe.c`](src/verif_syntaxe.c)).
   Un *lexer* découpe le fichier en *tokens* typés (instruction, registre, valeur immédiate, virgule, étiquette, adresse `(rn)S`, fin de ligne). Un analyseur vérifie ensuite que chaque instruction a exactement la forme attendue, que chaque étiquette utilisée par un saut existe, qu'aucune étiquette n'est définie deux fois et que le programme contient un `hlt`.

2. **Traduction en code machine** ([`src/traducteur.c`](src/traducteur.c)).
   Un premier passage relève toutes les étiquettes et leur adresse, ce qui permet de sauter vers une étiquette définie *plus loin* dans le programme. Un second passage encode chaque instruction sur 32 bits (`binaire.txt`), puis le résultat est converti en hexadécimal (`hexa.txt`).

3. **Exécution** ([`src/execution.c`](src/execution.c)).
   Le code hexadécimal est chargé en mémoire à partir de l'adresse 0. Le processeur répète ensuite le cycle *fetch → decode → execute* : il lit les 4 octets pointés par `PC`, extrait les champs de l'instruction, l'exécute, met à jour les drapeaux, et recommence jusqu'à `hlt`.

---

## Architecture du processeur

| Élément | Description |
|---|---|
| Registres | 32 registres de 32 bits, `r0` à `r31`. `r0` vaut toujours 0 (les écritures sont ignorées). |
| Compteur ordinal | `PC`, adresse en octets de l'instruction suivante (+4 à chaque instruction). |
| Drapeaux | `Z` (résultat nul), `N` (résultat négatif), `C` (retenue). |
| Mémoire | 64 Kio adressables à l'octet, rangement *big-endian*. Le programme est chargé à l'adresse 0. |
| Instructions | Taille fixe de 32 bits. |

### Format d'une instruction

```text
 31     27 26    22 21    17  16  15                   0
+---------+--------+--------+-----+----------------------+
| opcode  |   rd   |   rn   | imm |          S           |
| 5 bits  | 5 bits | 5 bits |  1  |       16 bits        |
+---------+--------+--------+-----+----------------------+
```

- `imm = 1` : `S` est une valeur immédiate signée sur 16 bits (complément à deux).
- `imm = 0` : `S` est un numéro de registre.

Exemple : `add r2, r0, #1`

```text
 00011   00010   00000   1   0000000000000001   →   0x18810001
  add     r2      r0     #          1
```

---

## Jeu d'instructions

`rd` = registre de destination, `rn` = registre source, `S` = registre ou valeur immédiate.

| Code | Instruction | Syntaxe | Effet |
|:---:|---|---|---|
| 0 | `or` | `or rd, rn, S` | rd ← rn OU S |
| 1 | `and` | `and rd, rn, S` | rd ← rn ET S |
| 2 | `xor` | `xor rd, rn, S` | rd ← rn OU EXCLUSIF S |
| 3 | `add` | `add rd, rn, S` | rd ← rn + S, `C` = retenue |
| 4 | `sub` | `sub rd, rn, S` | rd ← rn − S, `C` = emprunt |
| 5 | `mul` | `mul rd, rn, S` | rd ← rn × S (sur les 16 bits de poids faible de chaque opérande) |
| 6 | `div` | `div rd, rn, S` | rd ← rn ÷ S (division entière, arrêt si S = 0) |
| 7 | `shr` | `shr rd, rn, S` | décalage logique de rn de S bits vers la droite (vers la gauche si S < 0), `C` = dernier bit sorti |
| 30 | `rnd` | `rnd rd, rn, S` | rd ← entier aléatoire dans [rn, S[ |
| 12 · 13 · 14 | `ldb` · `ldh` · `ldw` | `ldw rd, (rn)S` | rd ← mémoire[rn + S] sur 8 · 16 · 32 bits, avec extension de signe |
| 15 · 16 · 17 | `stb` · `sth` · `stw` | `stw (rd)S, rn` | mémoire[rd + S] ← rn sur 8 · 16 · 32 bits |
| 21 | `jmp` | `jmp S` | saut inconditionnel : PC ← S |
| 22 · 23 | `jzs` · `jzc` | `jzs S` | saut si `Z` = 1 · si `Z` = 0 |
| 24 · 25 | `jcs` · `jcc` | `jcs S` | saut si `C` = 1 · si `C` = 0 |
| 26 · 27 | `jns` · `jnc` | `jns S` | saut si `N` = 1 · si `N` = 0 |
| 28 | `in` | `in rd` | lit un entier au clavier dans rd |
| 29 | `out` | `out rd` | affiche la valeur de rd |
| 31 | `hlt` | `hlt` | arrête le processeur |

Pour les sauts, `S` peut être une étiquette, une adresse immédiate ou un registre.
Après chaque instruction (sauf les sauts), `Z` et `N` sont mis à jour selon le résultat ; `C` est positionné par `add`, `sub` et `shr`, et remis à 0 par la plupart des autres instructions.

---

## Écrire un programme

- Instructions et registres en **minuscules** (`add`, `r12`).
- Opérandes séparés par des **virgules**.
- Valeurs immédiates précédées de **`#`** : décimal (`#42`, `#-7`) ou hexadécimal (`#h1F`), entre −32768 et 32767.
- **Étiquettes** : `nom:` en début de ligne, toujours suivie d'une instruction sur la même ligne (19 caractères maximum, 100 étiquettes maximum).
- **Commentaires** avec `;`.
- **Indentation avec des espaces**, pas de tabulations.
- Le programme doit contenir au moins un **`hlt`**.

Le détail complet est dans le [guide utilisateur](docs/guide-utilisateur.pdf).

---

## Exemples fournis

| Fichier | Ce qu'il illustre | Entrée → sortie |
|---|---|---|
| [`factorielle.asm`](examples/factorielle.asm) | boucle, saut conditionnel sur `Z` | `5` → `120` |
| [`fibonacci.asm`](examples/fibonacci.asm) | plusieurs registres, affichage dans une boucle | `10` → `0 1 1 2 3 5 8 13 21 34` |
| [`maximum.asm`](examples/maximum.asm) | comparaison grâce au drapeau `N` | `3`, `8` → `8` |
| [`carres.asm`](examples/carres.asm) | écriture puis lecture d'un tableau en mémoire (`stw` / `ldw`) | `4` → `30` (1 + 4 + 9 + 16) |
| [`erreur_syntaxe.asm`](examples/erreur_syntaxe.asm) | détection d'une erreur de syntaxe | erreur signalée ligne 4 |

---

## Points techniques

Quelques problèmes rencontrés pendant le projet, et la façon dont ils ont été résolus :

- **Extension de signe des valeurs immédiates.** Une valeur immédiate est stockée sur 16 bits en complément à deux. Lue telle quelle, `#-1` devenait 65535 et les soustractions donnaient des résultats incohérents. Il faut la réinterpréter en `int16_t` avant de l'étendre à 32 bits pour que le bit de signe soit propagé.
- **Détection de la retenue.** `add` est calculé sur 64 bits non signés : si le résultat dépasse `0xFFFFFFFF`, il y a eu une retenue et `C` passe à 1.
- **Reconstitution des mots en mémoire.** Les instructions et les données sont rangées octet par octet (*big-endian*). Pour reconstituer un mot de 32 bits, décaler directement des `char` provoquait des extensions de signe parasites : il a fallu passer par des masques et des conversions en `uint32_t`.
- **Étiquettes utilisées avant d'être définies.** Un saut peut viser une étiquette placée plus bas dans le programme. L'assembleur fait donc deux passages : le premier construit la table des étiquettes, le second encode les instructions.
- **Protection de `r0`.** Les instructions qui n'écrivent dans aucun registre (stores, sauts, `out`) utilisent `r0` comme destination fictive, et toute écriture dans `r0` est ignorée.

La [documentation développeur](docs/documentation-developpeur.pdf) décrit chaque fonction en détail.

---

## Limites connues et pistes d'amélioration

- Le lexer ne reconnaît pas les tabulations : il faut indenter avec des espaces.
- Le premier passage de l'assembleur lit les lignes par blocs de 64 caractères : une ligne plus longue (commentaire compris) peut décaler l'adresse des étiquettes suivantes.
- `in` et `out` remettent `C` à 0 : il ne faut pas les placer entre un calcul et un saut `jcs` / `jcc`.
- L'assembleur ignore silencieusement une ligne qu'il ne sait pas encoder (il s'appuie sur la vérification de syntaxe faite avant) ; il pourrait remonter lui-même ses erreurs.
- Le fichier intermédiaire `binaire.txt` pourrait être supprimé en encodant directement en hexadécimal.

---

## Structure du dépôt

```text
.
├── src/
│   ├── main.c               point d'entrée : enchaîne les trois étapes
│   ├── verif_syntaxe.c/.h   analyse lexicale et syntaxique
│   ├── traducteur.c/.h      assembleur : .asm → binaire → hexadécimal
│   └── execution.c/.h       simulation du processeur
├── examples/                programmes assembleur de démonstration
├── docs/
│   ├── guide-utilisateur.pdf
│   └── documentation-developpeur.pdf
├── Makefile                 make, make test, make clean
└── .github/workflows/       compilation et tests automatiques (Linux, macOS)
```

---

## Auteurs

Projet réalisé en binôme par **Théophile Denis** et **Oscar Français**, dans le cadre du cours d'architecture des ordinateurs.

Contact : [frcsoscar@gmail.com](mailto:frcsoscar@gmail.com)
