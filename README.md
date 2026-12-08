# Musou 2D

Un jeu **musou en 2D** façon *Vampire Survivors*, dans un style visuel inspiré de **moomoo.io**, réalisé en C++ avec **raylib**.
Le projet sert aussi de vitrine technique pour le **multithreading** (mise à jour des entités) et le **Data-Oriented Design** (SoA).

> 🎯 Objectif de performance : **30 FPS minimum**, sans limite haute.

---

## Sommaire

- [Musou 2D](#musou-2d)
  - [Sommaire](#sommaire)
  - [Gameplay](#gameplay)
  - [Contenu minimum attendu](#contenu-minimum-attendu)
    - [Joueur](#joueur)
    - [Ennemis](#ennemis)
  - [Architecture](#architecture)
    - [Engine](#engine)
    - [Render](#render)
    - [State Machine des ennemis](#state-machine-des-ennemis)
    - [Multithreading](#multithreading)
    - [Données en SoA](#données-en-soa)
  - [Outils](#outils)
  - [Compilation](#compilation)
  - [Roadmap](#roadmap)
    - [🗓️ Lundi 07/12](#️-lundi-0712)
    - [🗓️ Vendredi 11/12](#️-vendredi-1112)
    - [🗓️ Jeudi 17/12](#️-jeudi-1712)
  - [Auteur](#auteur)

---

## Gameplay

- **Genre** : musou / survivor-like (vagues d'ennemis nombreuses, le joueur survit et nettoie la carte).
- **Inspiration gameplay** : *Vampire Survivors*.
- **Direction artistique** : formes simples et lisibles, style *moomoo.io*.

## Contenu minimum attendu

### Joueur
| Capacité | Description |
|---|---|
| Attaque au corps à corps | Attaque de base au CàC |
| Compétence de zone | Attaque CàC en rayon autour du joueur (style *Valkyrie*) |

### Ennemis
| Type | Comportement |
|---|---|
| Ennemi CàC | Se dirige vers le joueur puis attaque au contact |
| Ennemi à distance | Se rapproche, attaque à distance, puis recharge |

---

## Architecture

```
┌──────────── Engine ────────────┐     ┌──────────── Render ────────────┐
│ Input (raylib)                 │     │ Draw (monothread, raylib)      │
│ Update (multithread)           │ ──► │ Frustum-culling (multithread)  │
│   ├─ Enemy  → State Machine    │     └────────────────────────────────┘
│   ├─ Spawn                     │
│   └─ Player → Déplacements,    │
│               Collisions,      │
│               Attaques         │
└────────────────────────────────┘
```

### Engine

| Module | Rôle | Thread |
|---|---|---|
| **Input** | Lecture clavier / souris via raylib | Principal |
| **Update** | Mise à jour du jeu : ennemis (state machine), spawn, joueur (déplacements, collisions, attaques) | **Multithread** |

### Render

| Module | Rôle | Thread |
|---|---|---|
| **Draw** | Affichage des entités via raylib | **Monothread** (raylib n'est pas thread-safe) |
| **Frustum-culling** | Ne garde que les entités visibles à l'écran avant le Draw | **Multithread** |

### State Machine des ennemis

Chaque ennemi possède un état qui détermine son comportement à chaque frame :

| État | Action |
|---|---|
| `EnnemiMove` | `GoToPlayer()` — se déplace vers le joueur |
| `EnnemiAttack` | `UseAttack()` — attaque lorsque le joueur est à portée |
| `Reload` | `GoToPlayer()` + `Reload()` — recharge (ennemi à distance) tout en continuant d'avancer |
| `EnnemiDead` | `DeleteEnnemi()` — suppression de l'ennemi |

```
        ┌──────────┐  à portée   ┌─────────────┐
        │   Move   │ ──────────► │   Attack    │
        └──────────┘ ◄────────── └─────────────┘
             ▲        hors portée       │ (distance)
             │                          ▼
             │                   ┌─────────────┐
             └────────────────── │   Reload    │
                                 └─────────────┘
   HP <= 0 (depuis n'importe quel état) ──► Dead
```

### Multithreading

La mise à jour de la state machine est découpée en tâches parallélisables :

```
            UpdateStateMachine()
           ┌──────────┼──────────┐
           ▼          ▼          ▼
     GoToPlayer() UpdateCollisions() UpdateHP()
        (Move)      (Collisions)      (HP)
```

Chaque branche travaille sur un sous-ensemble des données d'entités, ce qui limite les accès concurrents.

### Données en SoA

Les données sont organisées en **Structure of Arrays** pour être cache-friendly et faciles à répartir entre threads :

| Composant | Champs |
|---|---|
| **Entity** | `Movement`, `Attack` |
| **Movement** | `Position`, `Direction`, `Speed` |
| **Attack** | `Damage`, `Cooldown`, `CooldownState` |

---

## Outils

| Outil | Usage |
|---|---|
| **C++** | Langage du projet |
| **CMake** | Système de build |
| **raylib** | Fenêtre, input et rendu 2D |

## Compilation

```bash
git clone <url-du-repo>
cd Musou
cmake -S . -B build
cmake --build build --config Release
```

L'exécutable est généré dans le dossier `build/`.

---

## Roadmap

### 🗓️ Lundi 07/12
- [ ] CMake opérationnel
- [ ] Render terminé
- [ ] Import des fichiers utiles

### 🗓️ Vendredi 11/12
- [ ] Player : déplacements + AOE
- [ ] Ennemis
- [ ] Engine terminé

### 🗓️ Jeudi 17/12
- [ ] Player terminé
- [ ] Ennemis terminés
- [ ] Frustum-culling dans le Render terminé

---

## Auteur

**PONTHIEU Hugo et PANECHOU Teddy** — Gaming Campus
