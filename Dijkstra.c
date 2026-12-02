
#include <stdio.h>
#include <limits.h>

#define MAX 100
#define INF LLONG_MAX

// اختيار العقدة ذات أصغر مسافة مؤقتة
int choisirSommet(int n, long long dist[], int visite[]) {
    long long min = INF;
    int sommet = -1;

    for (int i = 0; i < n; i++) {
        if (!visite[i] && dist[i] < min) {
            min = dist[i];
            sommet = i;
        }
    }

    return sommet;
}

// عرض المسار الأقصر
void afficherChemin(int pred[], int sommet) {
    if (sommet == -1)
        return;

    if (pred[sommet] == -1) {
        printf("%d", sommet + 1);
        return;
    }

    afficherChemin(pred, pred[sommet]);
    printf(" -> %d", sommet + 1);
}

// Algorithme de Dijkstra
void dijkstra(int n, long long graphe[MAX][MAX], int depart) {

    long long dist[MAX];
    int visite[MAX] = {0};
    int pred[MAX];

    // Initialisation
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }

    dist[depart] = 0;

    // Boucle principale
    for (int etape = 0; etape < n; etape++) {

        // Choisir le sommet de distance minimale
        int u = choisirSommet(n, dist, visite);

        if (u == -1)
            break;

        // Marquer le sommet comme visité
        visite[u] = 1;

        // Mise à jour des voisins
        for (int v = 0; v < n; v++) {

            if (!visite[v] &&
                graphe[u][v] != -1 &&
                dist[u] != INF &&
                dist[u] + graphe[u][v] < dist[v]) {

                dist[v] = dist[u] + graphe[u][v];
                pred[v] = u;
            }
        }
    }

    // Affichage des résultats
    printf("\nDistances minimales depuis le sommet %d :\n",
           depart + 1);

    for (int i = 0; i < n; i++) {

        printf("Vers %d : ", i + 1);

        if (dist[i] == INF) {
            printf("Inaccessible | Chemin : aucun\n");
        }
        else {
            printf("%lld | Chemin : ", dist[i]);

            afficherChemin(pred, i);

            printf("\n");
        }
    }
}

// Programme principal
int main() {

    int n, depart;
    long long graphe[MAX][MAX];

    printf("Nombre de sommets (1 a %d) : ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Nombre de sommets invalide.\n");
        return 1;
    }

    printf("\nSaisir la matrice d'adjacence (%d x %d)\n", n, n);

    printf("Utiliser -1 lorsqu'il n'existe pas d'arete.\n");
    printf("Les poids doivent etre positifs ou nuls.\n\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            scanf("%lld", &graphe[i][j]);

            if (i != j && graphe[i][j] < -1) {
                printf("Poids negatif interdit.\n");
                return 1;
            }
        }
    }

    printf("\nSommet de depart (1 a %d) : ", n);
    scanf("%d", &depart);

    if (depart < 1 || depart > n) {
        printf("Sommet de depart invalide.\n");
        return 1;
    }

    dijkstra(n, graphe, depart - 1);

    return 0;
}
