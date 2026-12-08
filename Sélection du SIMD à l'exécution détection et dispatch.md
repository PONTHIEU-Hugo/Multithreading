# Sélection du SIMD à l'exécution : détection et dispatch

Dec 7, 2026 · @J3AG3RS

Le programme détecte au démarrage les jeux d'instructions SIMD que supporte le processeur, laisse choisir le niveau à utiliser et refuse un niveau absent. Le système repose sur quatre éléments indépendants :

1. **Détection** : l'inventaire des niveaux disponibles, fait une seule fois.
2. **Implémentations** : une version de chaque fonction accélérée par niveau, compilée à part.
3. **Choix** : la demande du niveau, vérifiée contre l'inventaire.
4. **Aiguillage** : le mécanisme qui appelle la bonne version sans que le reste du code le sache.

## 1. Détection

L'inventaire se fait une fois au démarrage et renvoie un masque de bits des niveaux disponibles, un bit par niveau. Un masque permet d'afficher la liste complète et de refuser un choix impossible, ce qu'un simple « niveau maximum » ne permet pas.

- **Les niveaux** : un `enum class SimdLevel { Scalar, SSE2, SSE41, AVX, AVX2, AVX512 }`.
- **GCC/Clang (MinGW)** : `__builtin_cpu_init()` puis `__builtin_cpu_supports("sse4.1")`, `"avx"`, `"avx2"`, `"avx512f"`. Ces appels vérifient aussi que le système d'exploitation gère les registres AVX.
- **MSVC** : `__cpuidex` et `_xgetbv` dans `<intrin.h>`, isolés derrière un `#if defined(_MSC_VER)`.
- **Toujours disponibles en x86-64** : Scalar et SSE2, sans test.

## 2. Implémentations

Seules les fonctions d'un niveau donné doivent être compilées avec ce niveau. Avec `-mavx2` sur tout le projet, le compilateur peut utiliser AVX2 n'importe où, y compris dans le code Scalar, et le programme plante sur une machine sans AVX2.

- **Un fichier `.cpp` par niveau** (`Update_SSE2.cpp`, `Update_AVX2.cpp`…), avec ses propres options dans CMake : `set_source_files_properties(... PROPERTIES COMPILE_OPTIONS "-mavx2;-mfma")`.
- **L'attribut par fonction** (GCC/Clang) : `__attribute__((target("avx2,fma")))` autorise une seule fonction à utiliser les intrinsics AVX2, sans option globale. Plus léger, mais propre à GCC/Clang.
- **Piège des headers partagés** : une fonction `inline` ou un template inclus dans un fichier AVX2 (raymath par exemple) peut être compilé en AVX2, puis réutilisé par l'éditeur de liens dans le code Scalar. Ces fichiers n'incluent que `<immintrin.h>` et les données brutes.
- **Même signature pour toutes les versions**, par exemple `void UpdatePositions(float* x, float* y, const float* vx, const float* vy, size_t count, float dt)`.

## 3. Choix du niveau

`bool SetSimdLevel(SimdLevel)` vérifie le niveau demandé dans l'inventaire. S'il n'est pas supporté, elle le refuse ou se replie sur le meilleur niveau disponible, ce qui évite les plantages « illegal instruction ».

La demande peut venir :

- d'un argument en ligne de commande (`--simd=avx2`) ;
- d'un fichier de configuration ;
- d'une touche en jeu. Pour une présentation, changer de niveau en direct et afficher le temps de mise à jour avec `Chrono` ou `Benchmark` est très parlant.

## 4. Aiguillage (dispatch)

Une petite struct de pointeurs de fonction, une entrée par opération accélérée, est remplie par `SetSimdLevel`. Le reste du code appelle toujours `g_Simd.UpdatePositions(...)` sans savoir quelle version tourne.

Lien avec le multithreading : le pointeur ne change jamais pendant que des threads l'utilisent. Le changement se fait entre deux frames, à la barrière, ou via un niveau « demandé » appliqué au début de la frame suivante.

## Points à prévoir

- **Alignement** : `_mm256_load_ps` exige des données alignées sur 32 octets (64 pour AVX-512). Utiliser `alignas(32)` sur les tableaux, ou les versions `loadu`, un peu plus lentes sur les vieux processeurs.
- **Reste de boucle** : avec 1003 ennemis, la version AVX en traite 1000 par paquets de 8, et les 3 restants passent en scalaire.
- **Test de cohérence** : lancer toutes les versions disponibles sur les mêmes données et comparer les résultats avec une petite tolérance, car FMA et l'ordre des opérations changent légèrement les arrondis.
- **Disposition des données** : séparer les x et les y dans `EnemyManager`. Sinon chaque version SIMD doit mélanger les composantes avec des shuffles, et AVX ne traite que 4 ennemis par instruction au lieu de 8.

Question ouverte : commencer par la détection ou par la structure du dispatch. Les deux sont indépendants et se testent séparément.
