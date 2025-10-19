#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max_str 100  // lunghezza massima per titolo/artista

struct Canzone { // struct che rappresenta una canzone
    char titolo[max_str];
    char artista[max_str];
    int minuti;
    int secondi;
};

int main() {
    struct Canzone **libreria = NULL;  // array dinamico di puntatori Canzone
    int numCanzoni = 0;
    int scelta;

    do {
        printf("\n===== LIBRERIA MUSICALE SPOTY =====\n");
        printf("1 → aggiungi canzone\n");
        printf("2 → visualizza libreria\n");
        printf("3 → esci\n");
        printf("scelta: ");
        scanf("%d", &scelta);
        getchar(); // per consumare il '\n' dopo scanf

        switch (scelta) {
            case 1: {
                // alloca spazio per una nuova canzone
                struct Canzone *nuova = (struct Canzone *)malloc(sizeof(struct Canzone));
                if (nuova == NULL) {
                    printf("errore di memoria!\n");
                    break;
                }

                printf("titolo: ");
                fgets(nuova->titolo, max_str, stdin);
                nuova->titolo[strcspn(nuova->titolo, "\n")] = '\0'; // rimuove \n

                printf("artista: ");
                fgets(nuova->artista, max_str, stdin);
                nuova->artista[strcspn(nuova->artista, "\n")] = '\0';

                printf("durata (minuti): ");
                scanf("%d", &nuova->minuti);
                printf("durata (secondi): ");
                scanf("%d", &nuova->secondi);
                getchar(); // pulisce buffer

                // rialloca l'array di puntatori
                libreria = (struct Canzone **)realloc(libreria, (numCanzoni + 1) * sizeof(struct Canzone *));
                if (libreria == NULL) {
                    printf("errore di memoria durante realloc!\n");
                    free(nuova);
                    exit(1);
                }

                // aggiunge la nuova canzone all’array
                libreria[numCanzoni] = nuova;
                numCanzoni++;

                printf("Canzone aggiunta con successo!\n");
                break;
            }

            case 2:
                if (numCanzoni == 0) {
                    printf("La libreria è vuota!\n");
                } else {
                    printf("\n LIBRERIA MUSICALE \n");
                    for (int i = 0; i < numCanzoni; i++) {
                        printf("%d) %s - %s (%d:%02d)\n",
                               i + 1,
                               libreria[i]->titolo,
                               libreria[i]->artista,
                               libreria[i]->minuti,
                               libreria[i]->secondi);
                    }
                }
                break;

            case 3:
                printf("chiusura programma...\n");
                break;

            default:
                printf("scelta non valida!\n");
        }
    } while (scelta != 3);

    // libera tutta la memoria allocata
    for (int i = 0; i < numCanzoni; i++) {
        free(libreria[i]);
    }
    free(libreria);

    return 0;
}
