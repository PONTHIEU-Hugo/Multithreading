#include <iostream>
#include "Assets.h"
#include "App.h"
#include "AtomicVector.h"
#include <cassert>

struct Vector2F
{
    int x = 0, y = 0;

    void AddX(int _x) { x += _x; }
    void AddY(int _y) { y += _y; }
    void AddBoth(int _x, int _y) {
        x += _x;
        y += _y;
    }
};

int main()
{
    AVector queue;
    Vector2F position{ 0, 0 };
    std::mutex posMutex; // Protège uniquement 'position'

    const int nbProducteurs = 4;
    const int nbConsommateurs = 4;
    const int iterationsParProducteur = 25000;

    std::atomic<bool> producteursTermines{ false };

    // 1. Lancement des threads producteurs (ajoutent des tâches Vector2F)
    std::vector<std::thread> producteurs;
    for (int i = 0; i < nbProducteurs; ++i) {
        producteurs.emplace_back([&]() {
            for (int j = 0; j < iterationsParProducteur; ++j) {
                // Chaque tâche verrouille posMutex uniquement le temps de modifier Vector2F
                queue.add([&position, &posMutex]() {
                    std::lock_guard<std::mutex> lock(posMutex);
                    position.AddBoth(1, 2);
                    });
            }
            });
    }

    // 2. Lancement des threads consommateurs (vident et exécutent AVector en continu)
    std::vector<std::thread> consommateurs;
    for (int i = 0; i < nbConsommateurs; ++i) {
        consommateurs.emplace_back([&]() {
            while (!producteursTermines.load(std::memory_order_acquire)) {
                queue.executeAll();
                std::this_thread::yield();
            }
            // Passage final pour exécuter les dernières tâches ajoutées juste avant l'arrêt
            queue.executeAll();
            });
    }

    // 3. Attente de la fin de tous les threads
    for (auto& t : producteurs) {
        t.join();
    }
    producteursTermines.store(true, std::memory_order_release);

    for (auto& t : consommateurs) {
        t.join();
    }

    // 4. Vérification mathématique des résultats
    const int totalTaches = nbProducteurs * iterationsParProducteur; // 100 000
    const int attenduX = totalTaches * 1;
    const int attenduY = totalTaches * 2;

    std::cout << "Taches executees : " << totalTaches << "\n";
    std::cout << "Position finale  : x = " << position.x << " (attendu: " << attenduX << "), "
        << "y = " << position.y << " (attendu: " << attenduY << ")\n";

    assert(position.x == attenduX);
    assert(position.y == attenduY);
    assert(queue.tasks.empty());

    std::cout << "Succes : aucune data race et aucune tache perdue.\n";

   /* ASSET_MANAGER;

    App app("Musou", { 1280, 720 });
    app.Run();

    RELEASE_ASSET_MANAGER;*/
    return 0;
}