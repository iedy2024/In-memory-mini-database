#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "task1.h"

#define MAX_MEMORY 10000
#define MAX_NAME 100
#define MAX_LINE 200
#define GET_ZECIMALS 100
#define MAX_INROLARI 5
#define TEST_FIX 0.0001f

secretariat *aloc_mem_struct() {
    secretariat *citire = malloc(sizeof(secretariat));
    if (citire == NULL) {
        printf("Eroare memorie 1");
        return NULL;
    }
    citire->studenti = malloc(sizeof(student) * MAX_MEMORY);
    if (citire->studenti == NULL) {
        printf("Eroare memorie 1.1");
        return NULL;
    }
    citire->materii = malloc(sizeof(materie) * MAX_MEMORY);
    if (citire->materii == NULL) {
        printf("Eroare memorie 1.2");
        return NULL;
    }
    for (int i = 0; i < MAX_MEMORY; i++) {
        citire->materii[i].nume = malloc(sizeof(char) * MAX_NAME);
        if (citire->materii[i].nume == NULL) {
            printf("Eroare memorie pentru nume");
            return NULL;
        }
    }
    for (int i = 0; i < MAX_MEMORY; i++) {
        citire->materii[i].nume_titular = malloc(sizeof(char) * MAX_NAME);
        if (citire->materii[i].nume_titular == NULL) {
            printf("Eroare memorie pentru nume_titular");
            return NULL;
        }
    }
    citire->inrolari = malloc(sizeof(inrolare) * MAX_MEMORY);
    if (citire->inrolari == NULL) {
        printf("Eroare memorie 1.3");
        return NULL;
    }
    return citire;
}

secretariat *citeste_secretariat(const char *nume_fisier) {
    // TODO(student): 1.1
    FILE *fisier = fopen(nume_fisier, "r");
    if (fisier == NULL) {
        printf("Eroare citire fisier 1");
        return NULL;
    }
    secretariat *citire = aloc_mem_struct();
    int poz_cursor = 0;
    float sum_med = 0;
    char linie_fis[MAX_LINE];
    citire->nr_studenti = 0;
    citire->nr_materii = 0;
    citire->nr_inrolari = 0;

    while (fgets (linie_fis, sizeof(linie_fis), fisier)) {
        float nr_medie = 0;
        if (linie_fis[0] == '[') {
            if (linie_fis[1] == 'S') {
                while (fscanf(fisier, "%d, %99[^,], %d, %c\n", &citire->studenti[citire->nr_studenti].id,
                citire->studenti[citire->nr_studenti].nume, &citire->studenti[citire->nr_studenti].an_studiu,
                &citire->studenti[citire->nr_studenti].statut) == 4) {
                    poz_cursor = (int)ftell(fisier);
                    citire->nr_studenti++;
                }
                fseek(fisier, poz_cursor, SEEK_SET);
            } else if (linie_fis[1] == 'M') {
                while (fscanf(fisier, "%d, %99[^,], %[^\n]\n", &citire->materii[citire->nr_materii].id,
                citire->materii[citire->nr_materii].nume, citire->materii[citire->nr_materii].nume_titular) == 3) {
                    poz_cursor = (int)ftell(fisier);
                    citire->nr_materii++;
                }
                fseek(fisier, poz_cursor, SEEK_SET);
            } else if (linie_fis[1] == 'I') {
                while (fscanf(fisier, "%d, %d, %f %f %f\n", &citire->inrolari[citire->nr_inrolari].id_student,
                &citire->inrolari[citire->nr_inrolari].id_materie, &citire->inrolari[citire->nr_inrolari].note[0],
                &citire->inrolari[citire->nr_inrolari].note[1],
                &citire->inrolari[citire->nr_inrolari].note[2]) == MAX_INROLARI) {
                    if (citire->nr_inrolari == 0) {
                        sum_med = citire->inrolari[citire->nr_inrolari].note[0]
                        + citire->inrolari[citire->nr_inrolari].note[1] + citire->inrolari[citire->nr_inrolari].note[2];
                        nr_medie++;
                    } else if (citire->inrolari[citire->nr_inrolari].id_student ==
                    citire->inrolari[citire->nr_inrolari - 1].id_student) {
                        sum_med += citire->inrolari[citire->nr_inrolari].note[0]
                        + citire->inrolari[citire->nr_inrolari].note[1]
                        + citire->inrolari[citire->nr_inrolari].note[2];
                        nr_medie++;
                    } else {
                        sum_med = sum_med / nr_medie;
                        sum_med += TEST_FIX;
                        sum_med = roundf(sum_med * GET_ZECIMALS) / GET_ZECIMALS;
                        sum_med += TEST_FIX;
                        citire->studenti[citire->inrolari[citire->nr_inrolari - 1].id_student].medie_generala = sum_med;
                        sum_med = citire->inrolari[citire->nr_inrolari].note[0]
                        + citire->inrolari[citire->nr_inrolari].note[1]
                        + citire->inrolari[citire->nr_inrolari].note[2];
                        nr_medie = 1;
                    }
                    citire->nr_inrolari++;
                }
                sum_med = sum_med / nr_medie;
                sum_med = roundf(sum_med * GET_ZECIMALS) / GET_ZECIMALS;
                citire->studenti[citire->inrolari[citire->nr_inrolari - 1].id_student].medie_generala = sum_med;
                sum_med = citire->inrolari[citire->nr_inrolari].note[0] + citire->inrolari[citire->nr_inrolari].note[1]
                + citire->inrolari[citire->nr_inrolari].note[2];
                nr_medie = 1;
                poz_cursor = (int)ftell(fisier);
                fseek(fisier, poz_cursor, SEEK_SET);
            }
        }
    }
    fclose(fisier);
    for (int i = citire->nr_materii; i < MAX_MEMORY; i++) {
        free(citire->materii[i].nume);
        free(citire->materii[i].nume_titular);
    }
    citire->studenti = realloc(citire->studenti, sizeof(student) * citire->nr_studenti);
    citire->materii = realloc(citire->materii, sizeof(materie) * citire->nr_materii);
    citire->inrolari = realloc(citire->inrolari, sizeof(inrolare) * citire->nr_inrolari);
    return citire;
}

void adauga_student(secretariat *s, int id, char *nume, int an_studiu, char statut, float medie_generala) {
    // TODO(student): 1.2
    if (s == NULL) {
        printf("Eroare memorie 1");
    }
    s->studenti[s->nr_studenti].id = id;
    snprintf(s->studenti[s->nr_studenti].nume, sizeof(s->studenti[s->nr_studenti].nume), "%s", nume);
    s->studenti[s->nr_studenti].nume[strlen(nume)] = '\0';
    s->studenti[s->nr_studenti].an_studiu = an_studiu;
    s->studenti[s->nr_studenti].statut = statut;
    s->studenti[s->nr_studenti].medie_generala = medie_generala;
    s->nr_studenti++;
}

void elibereaza_secretariat(secretariat **s) {
    // TODO(student): 1.3
    if (*s == NULL) {
        printf("Eroare memorie 1");
    }
    for (int i = 0; i < (*s)->nr_materii; i++) {
            free((*s)->materii[i].nume);
    }
    for (int i = 0; i < (*s)->nr_materii; i++) {
            free((*s)->materii[i].nume_titular);
    }
    free((*s)->studenti);
    free((*s)->materii);
    free((*s)->inrolari);
    free(*s);
    *s = NULL;
}
