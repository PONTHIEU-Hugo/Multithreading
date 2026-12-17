# Musou 2D

Un jeu **musou en 2D** façon *Vampire Survivors*, avec un style visuel inspiré de **moomoo.io**, réalisé en C++20 avec **raylib**.
Le projet sert surtout de vitrine technique : **multithreading** (scheduler de tâches maison), **Data-Oriented Design** (SoA), **SIMD** (SSE / AVX2 / AVX-512) et **rendu instancié** (shader maison).

> 🎯 Objectif de performance : **30 FPS minimum**, sans limite haute.

---

## Sommaire

- [Musou 2D](#musou-2d)
  - [Sommaire](#sommaire)
  - [Résultat](#résultat)
  - [Contrôles](#contrôles)
  - [Gameplay](#gameplay)
    - [Joueur](#joueur)
    - [Ennemis](#ennemis)
  - [Architecture](#architecture)
    - [Boucle de jeu](#boucle-de-jeu)
    - [Scheduler de tâches](#scheduler-de-tâches)
    - [Ennemis : SoA, chunks et state machine](#ennemis--soa-chunks-et-state-machine)
    - [SIMD](#simd)
    - [Collisions](#collisions)
    - [Rendu instancié](#rendu-instancié)
    - [Benchmark intégré](#benchmark-intégré)
  - [Limites connues](#limites-connues)
  - [Outils](#outils)
  - [Compilation](#compilation)
  - [Roadmap](#roadmap)
    - [🗓️ Lundi 07/12](#️-lundi-0712)
    - [🗓️ Vendredi 11/12](#️-vendredi-1112)
    - [🗓️ Jeudi 17/12](#️-jeudi-1712)
  - [Auteurs](#auteurs)

---

## Résultat

Le jeu est jouable de bout en bout : un **menu**, une **partie** où des vagues d'ennemis apparaissent autour du joueur et lui tirent dessus, et un **retour au menu** à la mort du joueur.

| Fonctionnalité | État |
|---|---|
| Menu « Press ENTER to start » / Game Over | ✅ |
| Joueur : déplacements, visée à la souris, attaque de base, attaque spéciale | ✅ |
| Barre de vie hexagonale (dégradé rouge → orange → vert) | ✅ |
| Ennemis : apparition, déplacement vers le joueur, tir, rechargement, mort | ✅ |
| Mise à jour des ennemis multithreadée (scheduler de tâches) | ✅ |
| Déplacements et rechargements vectorisés en SIMD (choix automatique SSE / AVX2 / AVX-512) | ✅ |
| Collisions projectiles ↔ personnages multithreadées | ✅ |
| Rendu instancié : 1 draw call par type d'objet | ✅ |
| Benchmark par section (jeu et menu séparés) | ✅ |
| Frustum-culling | ❌ non réalisé |

---

## Contrôles

| Touche | Action |
|---|---|
| `Entrée` | Lancer la partie depuis le menu |
| `Z` `Q` `S` `D` (AZERTY) / `W` `A` `S` `D` (QWERTY) ou flèches | Se déplacer |
| Souris | Viser (le joueur s'oriente vers le curseur) |
| `Espace` | Attaque de base |
| `E` | Attaque spéciale |
| `Échap` | Quitter |

---

## Gameplay

- **Genre** : musou / survivor-like : des ennemis nombreux, le joueur survit et nettoie la zone.
- **Inspiration gameplay** : *Vampire Survivors*.
- **Direction artistique** : formes simples et lisibles, style *moomoo.io* (rectangles et triangles colorés).

### Joueur

| Caractéristique | Valeur |
|---|---|
| Points de vie | 50 |
| **Attaque de base** (`Espace`) | Zone de frappe devant le joueur, dans la direction visée. 10 dégâts, reste active 3,5 s |
| **Attaque spéciale** (`E`) | Rafale de projectiles tirés vers le curseur pendant 3 s. 30 dégâts chacun, vitesse 800. Recharge de 10 s |

La vie est affichée par un **hexagone** en haut à gauche : chaque point de vie correspond à un triangle, avec un dégradé de couleur du rouge (vie faible) au vert (vie pleine).

### Ennemis

| Caractéristique | Valeur |
|---|---|
| Points de vie | 20 |
| Apparition | Autour du joueur, entre 500 et 1000 unités de distance sur chaque axe |
| Portée d'attaque | 200 |
| Attaque | Projectile tiré vers le joueur, 10 dégâts |
| Recharge | 3 s |
| Nombre maximal | `MAX_ENEMY` dans `source/framework.h` |

---

## Architecture

### Boucle de jeu

```
┌──────────────────────── Thread principal ────────────────────────┐
│ HandleInput()                                                    │
│ Update()                                                         │
│   ├─ EnemyManager::Update      ──► tâches par chunk (workers)    │
│   ├─ ProjectileManager::Update                                   │
│   ├─ ColliderManager::Update   ──► tâches par projectile         │
│   └─ Player::Update            (applique les dégâts reçus)       │
│ WaitForEnd()                   ◄── synchronisation des workers   │
│ Draw()                                                           │
│   ├─ EnemyManager::Draw        ──► remplissage des transforms    │
│   │                                 en parallèle (workers)       │
│   ├─ ProjectileManager::Draw                                     │
│   ├─ Player::Draw                                                │
│   └─ Render::EndDraw           (draw calls OpenGL, monothread)   │
└──────────────────────────────────────────────────────────────────┘
```

Tout ce qui touche à OpenGL (création de mesh, draw calls) reste sur le **thread principal** : le contexte GL est lié au thread qui a créé la fenêtre. Les workers ne modifient que des **données** (positions, états, HP). Par exemple, les dégâts reçus par le joueur sont accumulés dans un `std::atomic<int>` par les workers, puis appliqués par le thread principal, qui met aussi à jour la barre de vie.

### Scheduler de tâches

`Scheduler` / `Worker` / `Task` (`source/Scheduler.*`, `Worker.*`, `Task.h`) :

- **12 workers** (`THREAD_NUMBER`), chacun dans un `std::jthread`.
- Une **file de tâches** (`std::queue<Task*>`) protégée par un `std::mutex`.
- Deux `std::condition_variable` :
  - `m_ConditionPushPull` réveille un worker quand une tâche arrive ;
  - `m_ConditionAllDone` réveille `WaitForEnd()` quand le compteur de tâches en cours retombe à 0.
- Une `Task` encapsule un `std::function<void()>`, ce qui permet de pousser n'importe quelle lambda.

Le multithreading peut être coupé avec `#define MULTITHREADING 0` dans `framework.h`, pour comparer les performances.

### Ennemis : SoA, chunks et state machine

Les données des ennemis sont organisées en **Structure of Arrays** : un tableau par champ plutôt qu'un tableau d'objets. C'est plus favorable au cache et indispensable pour le SIMD.

| Structure | Champs (un tableau de `MAX_ENEMY` éléments par champ) |
|---|---|
| `Movement::EnemyMovement` | `Positions`, `Size`, `Speeds`, `Rotations` |
| `Attack::EnemyAttack` | `Damage`, `Radius`, `Cooldown`, `CurrentCooldown` |
| `EnemyManager` | `Status`, `HP`, `Assets`, `Colliders` |

Les ennemis sont découpés en **chunks de 1024**. Chaque chunk est mis à jour par une tâche indépendante :

1. `UpdateStates` : fait évoluer la state machine de chaque ennemi.
2. `ReorderEnnemies` : **trie le chunk par état** (`MOVE | ATTACKING | RELOAD | DEAD`) par échanges successifs, et retient où commence chaque groupe (`ChunkInfo`).
3. Chaque groupe est traité d'un bloc, sur une plage **contiguë** : déplacements (SIMD), tirs, rechargements (SIMD).

Comme les vivants sont regroupés en tête de chunk, le rendu ne parcourt que `[0, deadStart)` dans chaque chunk.

```
        ┌──────────┐  à portée + prêt   ┌─────────────┐
        │   Move   │ ─────────────────► │  Attacking  │  (tire un projectile)
        └──────────┘ ◄───────────────── └─────────────┘
             ▲  ▲      hors portée            │
             │  │                             ▼
             │  └──── hors portée ──── ┌─────────────┐
             │                         │   Reload    │  (cooldown qui diminue)
             │                         └─────────────┘
             │                                │ cooldown terminé ──► Attacking
   Dead ─────┘ (réapparition aléatoire)
   HP <= 0 (depuis n'importe quel état) ──► Dead
```

### SIMD

`SIMD_Interface` (`source/SIMD.*`) détecte au lancement le meilleur jeu d'instructions disponible et le code choisit la version adaptée :

| Niveau | Registres | Floats par instruction |
|---|---|---|
| Scalaire | — | 1 |
| SSE (`__m128`) | 128 bits | 4 |
| AVX2 (`__m256`) | 256 bits | 8 |
| AVX-512 (`__m512`) | 512 bits | 16 |

Les fonctions vectorisées : `UpdateMovings_*` (avancée des ennemis vers le joueur) et `UpdateReloadings_*` (diminution des cooldowns). Les éléments restants en fin de plage sont traités en scalaire.

### Collisions

`ColliderManager` garde deux listes thread-safe (`AVector`, un `std::vector` protégé par un mutex) : les colliders de **personnages** et ceux de **projectiles**.

- Chaque frame, une **tâche par projectile** teste son AABB contre les personnages.
- Les tirs du joueur ignorent le joueur, ceux des ennemis ignorent les ennemis.
- Quand une collision est trouvée, le projectile est marqué comme terminé, et les dégâts sont appliqués par une tâche dédiée.

### Rendu instancié

Plutôt qu'un `DrawRectangle` par entité, chaque **type d'objet** (joueur, ennemi, tir du joueur, tir spécial, tir ennemi, barre de vie) est un `Asset` :

- un **mesh** construit une seule fois à partir de formes (`Geometry::Rectangle`, `Geometry::Triangle`) ;
- un **buffer d'instances** contenant un `vec3 { x, y, rotation }` par entité à dessiner.

À la fin de la frame, `Render::EndDraw` fait **un seul draw call instancié par asset** (`rlDrawVertexArrayInstanced`). La rotation et la translation sont appliquées dans le vertex shader (`source/shader/MeshShader.vs`) :

```glsl
vec2 p = vec2(x * cos(r) - y * sin(r),
              x * sin(r) + y * cos(r)) + transform.xy;
gl_Position = mvp * vec4(p, z, 1.0);
```

Les transforms des ennemis sont remplis **en parallèle** par les workers, directement dans le buffer d'instances, chaque chunk écrivant dans sa propre portion.

### Benchmark intégré

La classe `Benchmark` mesure la durée de chaque section de la frame avec des `Mark("nom")` successifs. Toutes les secondes, elle affiche dans la console la moyenne, le min, le max et la part de chaque section dans le total.
Deux instances séparées sont utilisées : une pour le **menu**, une pour le **jeu**.

```
[Benchmark] 60 mesure(s)
  Tache                     moyenne           min           max      part
  Input                         ...           ...           ...       ...
  Update_Ennemies               ...           ...           ...       ...
  ...
  Total                         ...           ...           ...   100.0 %
```

---

## Limites connues

- **Frustum-culling** non réalisé : tous les ennemis vivants sont envoyés au GPU, même hors de l'écran.
- **Un seul type d'ennemi** (à distance). L'ennemi au corps à corps prévu au départ n'a pas été fait.
- L'attaque spéciale est une **rafale de projectiles** dirigée, et non une attaque de zone autour du joueur comme prévu initialement.
- `AssetManager` est limité à `MAX_ASSET` types d'objets : chaque nouveau type doit y avoir sa place.
- Les collisions testent chaque projectile contre tous les personnages : le coût grandit avec *projectiles × ennemis*. Une partition spatiale (grille) serait la prochaine étape.

---

## Outils

| Outil | Usage |
|---|---|
| **C++20** | Langage du projet (`std::jthread`, `std::stop_token`) |
| **CMake ≥ 3.25** | Système de build |
| **raylib** (embarquée dans `external/raylib`) | Fenêtre, input, OpenGL via `rlgl` |
| **GLSL 330** | Shader de rendu instancié |
| **Intrinsics x86** (`immintrin.h`) | SSE / AVX2 / AVX-512 |

## Compilation

raylib est livrée avec le projet (`external/raylib`) : aucun téléchargement n'est nécessaire.

```bash
git clone <url-du-repo>
cd Multithreading
cmake -S . -B build
cmake --build build --config Release
```

- Le build dans le dossier source est interdit (il faut un dossier `build/` séparé).
- Les shaders sont **copiés automatiquement** dans `<dossier de l'exe>/shaders/` après chaque build. L'exécutable les charge depuis son propre dossier, il peut donc être lancé de n'importe où, tant qu'il est livré avec ce dossier.
- Sous **Visual Studio** : ouvrir le dossier du projet (CMake intégré, configuration `x64-Debug` fournie dans `CMakeSettings.json`).

Pour les mesures de performance, utiliser le build **Release**.

---

## Roadmap

### 🗓️ Lundi 07/12
- [x] CMake opérationnel
- [x] Render terminé (rendu instancié)
- [x] Import des fichiers utiles

### 🗓️ Vendredi 11/12
- [x] Player : déplacements
- [ ] Player : AOE (remplacée par une rafale de projectiles)
- [x] Ennemis
- [x] Engine terminé (scheduler, SIMD, collisions)

### 🗓️ Jeudi 17/12
- [x] Player terminé (attaques, vie, mort)
- [x] Ennemis terminés (un seul type, à distance)
- [x] Menu et Game Over
- [ ] Frustum-culling dans le Render

---

## Auteurs

**PONTHIEU Hugo et PANECHOU Teddy** — Gaming Campus