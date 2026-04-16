#include "algorithms.h"
#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    FILE *file = fopen("IN_1.txt", "r");
    FILE *mst_file = fopen("mst.txt", "w");
    if (!mst_file || !file) exit(1);

    Graph g = loadGraph(file);

    int unos;
    printf("Unesite:\n\t1 za ispis cvorova pretragom u sirinu (bfs)\n\t2 za ispis rezultata Bellman-Ford algoritma\n\t3 za upis minimalnog povezujuceg stabla (MST) u .txt fajl\n\tbilo sta drugo za izaz iz programa.\n");
    do {
        unos = 0;
        printf("=> ");
        scanf("%d", &unos);
        if (unos == 1) {
            if (g.vertices[0].color == BLACK)   // ako je ponovan poziv bfs, resetuju se boje, tj svaki cvor je ponovo neposecen
                resetColor(&g);
            printf("\tindex\tprethodnik\tstartni cvor\tduzina od starnog\n");
            bfs(&g);
        } else if (unos == 2) {
            int s;
            do {
                s = -1;
                printf("Unesite startni cvor (0-%d): ", g.V-1);
                scanf("%d", &s);
            } while (s<0 || s >= g.V);
            Bellman_Ford(&g, s);

            int unos_1 = 0;
            printf("Unesite broj grana koje zelite da obrisete: ");
            scanf("%d", &unos_1);
            if (unos_1 > 0) {
                int u, v, i = 0;
                while (i<unos_1) {
                    u = -1, v = -1;
                    printf("Unesite granu (u, v): ");
                    scanf("%d %d", &u, &v);
                    if (u < 0 || u >= g.V || v < 0 || v >= g.V) {
                        printf("Nisu unete validne vrednosti.\n");
                        continue;
                    }
                    bool temp = deleteEdge(&g, u, v);
                    if (temp) {
                        printf("Obrisana grana (%d, %d).\n", u ,v);
                        i++;
                    } else {
                        printf("Grana ne postoji.\n");
                    }
                }
                printf("Rezultat posle brisanje %d grana:\n", unos_1);
                Bellman_Ford(&g, s);
            }
        } else if (unos == 3) {
            printf("Unos rezultata u mst.txt ...\n");
            MSTprint(&g, mst_file);
        }
    } while (unos == 1 || unos == 2 || unos == 3);
    printf("Zatvaranje programa...\n");
    fclose(file);
    fclose(mst_file);
    freeGraph(&g);

    return 0;
}