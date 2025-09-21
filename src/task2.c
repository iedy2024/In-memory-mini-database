#include "task2.h"
#include <math.h>
#include <string.h>

#define GET_ZECIMALS 100
#define MAX_CAMP 5
#define MAX_LINE 256
#define MAX_INSTRUC 100

float calc_med_gen(secretariat *db, int nr_inrolari, int id_stud, int loc) {
    float sum_med = 0;
    float nr_medie = 0;
    int count = 0;
    for (int i = 0; i < db->nr_inrolari; i++) {
        if (db->inrolari[i].id_student == id_stud) {
            sum_med += db->inrolari[i].note[0] + db->inrolari[i].note[1] + db->inrolari[i].note[2];
            nr_medie++;
        }
    }
    if (sum_med == 0) {
        return 0;
    }
    sum_med = sum_med / nr_medie;
    sum_med = roundf(sum_med * GET_ZECIMALS) / GET_ZECIMALS;
    return sum_med;
}

void verif_studenti(secretariat *db, char **camp_dom, int nr_camp, int all, int i) {
    if (all == 1) {
        printf("%d %s %d %c %.2f\n", db->studenti[i].id, db->studenti[i].nume,
        db->studenti[i].an_studiu, db->studenti[i].statut, db->studenti[i].medie_generala);
    } else {
        for (int j = 0; j <= nr_camp; j++) {
            if (strcmp(camp_dom[j], "id") == 0) {
                printf("%d", db->studenti[i].id);
            } else if (strcmp(camp_dom[j], "nume") == 0) {
                printf("%s", db->studenti[i].nume);
            } else if (strcmp(camp_dom[j], "an_studiu") == 0) {
                printf("%d", db->studenti[i].an_studiu);
            } else if (strcmp(camp_dom[j], "statut") == 0) {
                printf("%c", db->studenti[i].statut);
            } else if (strcmp(camp_dom[j], "medie_generala") == 0) {
                printf("%.2f", db->studenti[i].medie_generala);
            }
            if (j != nr_camp) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void verif_materii(secretariat *db, char **camp, int nr_camp, int all, int i) {
    if (all == 1) {
        printf("%d %s %s\n", db->materii[i].id, db->materii[i].nume, db->materii[i].nume_titular);
    } else {
        for (int j = 0; j <= nr_camp; j++) {
            if (strcmp(camp[j], "id") == 0) {
                printf("%d", db->materii[i].id);
            } else if (strcmp(camp[j], "nume") == 0) {
                printf("%s", db->materii[i].nume);
            } else if (strcmp(camp[j], "nume_titular") == 0) {
                printf("%s", db->materii[i].nume_titular);
            }
            if (j != nr_camp) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void verif_inrolari(secretariat *db, char **camp, int nr_camp, int all, int i) {
    if (all == 1) {
        printf("%d %d %.2f %.2f %.2f\n", db->inrolari[i].id_student,
        db->inrolari[i].id_materie, db->inrolari[i].note[0],
        db->inrolari[i].note[1], db->inrolari[i].note[2]);
    } else {
        for (int j = 0; j <= nr_camp; j++) {
            if (strcmp(camp[j], "id_student") == 0) {
                printf("%d", db->inrolari[i].id_student);
            } else if (strcmp(camp[j], "id_materie") == 0) {
                printf("%d", db->inrolari[i].id_materie);
            } else if (strcmp(camp[j], "note") == 0) {
                printf("%.2f %.2f %.2f", db->inrolari[i].note[0], db->inrolari[i].note[1],
                db->inrolari[i].note[2]);
            }
            if (j != nr_camp) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int verif_operatori(const char *operator, int element, int valoare) {
    if (strcmp(operator, "=") == 0) {
        return element == valoare;
    } else if (strcmp(operator, "<") == 0) {
        return element < valoare;
    } else if (strcmp(operator, ">") == 0) {
        return element > valoare;
    } else if (strcmp(operator, "<=") == 0) {
        return element <= valoare;
    } else if (strcmp(operator, ">=") == 0) {
        return element >= valoare;
    } else if (strcmp(operator, "!=") == 0) {
        return element != valoare;
    }
    return 0;
}

int verif_operatori_float(const char *operator, float element, float valoare) {
    if (strcmp(operator, "=") == 0) {
        return element == valoare;
    } else if (strcmp(operator, "<") == 0) {
        if ((int)(element * GET_ZECIMALS) < (int)(valoare * GET_ZECIMALS)) {
            return element < valoare;
        } else {
            return 0;
        }
    } else if (strcmp(operator, ">") == 0) {
        if ((int)(element * GET_ZECIMALS) > (int)(valoare * GET_ZECIMALS)) {
            return element > valoare;
        } else {
            return 0;
        }
    } else if (strcmp(operator, "<=") == 0) {
        if ((int)(element * GET_ZECIMALS) <= (int)(valoare * GET_ZECIMALS)) {
            return element <= valoare;
        } else {
            return 0;
        }
    } else if (strcmp(operator, ">=") == 0) {
        if ((int)(element * GET_ZECIMALS) >= (int)(valoare * GET_ZECIMALS)) {
            return element >= valoare;
        } else {
            return 0;
        }
    } else if (strcmp(operator, "!=") == 0) {
        return element != valoare;
    }
    return 0;
}

void WHERE_stud(secretariat *db, const char *camp, const char *operator, const char *valoare,
char **camp_dom, int nr_camp, int all, int i) {
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
        (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
        (strcmp(camp, "medie_generala") == 0 &&
        verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
        (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
            verif_studenti(db, camp_dom, nr_camp, all, i);
    }
}

void WHERE_mat(secretariat *db, const char *camp, const char *operator, const char *valoare,
char **camp_dom, int nr_camp, int all, int i) {
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
        (strcmp(camp, "nume_titular") == 0 &&
        verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
            verif_materii(db, camp_dom, nr_camp, all, i);
    }
}

void WHERE_inr(secretariat *db, const char *camp, const char *operator, const char *valoare,
char **camp_dom, int nr_camp, int all, int i) {
    if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
        (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
            verif_inrolari(db, camp_dom, nr_camp, all, i);
    }
}

void AND_stud(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, char **camp_dom, int nr_camp, int all) {
    for (int i = 0; i < db->nr_studenti; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
            (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
            (strcmp(camp, "medie_generala") == 0 &&
            verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
            (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
                WHERE_stud(db, camp2, operator2, valoare2, camp_dom, nr_camp, all, i);
        }
    }
}

void AND_mat(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, char **camp_dom, int nr_camp, int all) {
    for (int i = 0; i < db->nr_materii; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
            (strcmp(camp, "nume_titular") == 0 &&
            verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
                WHERE_mat(db, camp2, operator2, valoare2, camp_dom, nr_camp, all, i);
        }
    }
}

void AND_inr(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, char **camp_dom, int nr_camp, int all) {
    for (int i = 0; i < db->nr_inrolari; i++) {
        if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
            (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
                WHERE_inr(db, camp2, operator2, valoare2, camp_dom, nr_camp, all, i);
        }
    }
}

void UPDATE_db_stud(secretariat *db, const char *camp, const char *valoare, int i) {
    if (strcmp(camp, "nume") == 0) {
        snprintf(db->studenti[i].nume, MAX_LINE, "%s", valoare);
    } else if (strcmp(camp, "an_studiu") == 0) {
        db->studenti[i].an_studiu = atoi(valoare);
    } else if (strcmp(camp, "statut") == 0) {
        db->studenti[i].statut = valoare[0];
    } else if (strcmp(camp, "medie_generala") == 0) {
        db->studenti[i].medie_generala = strtof(valoare, NULL);
    }
}

void UPDATE_db_mat(secretariat *db, const char *camp, const char *valoare, int i) {
    if (strcmp(camp, "nume") == 0) {
        snprintf(db->materii[i].nume, MAX_LINE, "%s", valoare);
    } else if (strcmp(camp, "nume_titular") == 0) {
        snprintf(db->materii[i].nume_titular, MAX_LINE, "%s", valoare);
    }
}

void UPDATE_db_inr(secretariat *db, const char *camp, char *valoare, int i) {
    if (strcmp(camp, "id_student") == 0) {
        db->inrolari[i].id_student = atoi(valoare);
    } else if (strcmp(camp, "id_materie") == 0) {
        db->inrolari[i].id_materie = atoi(valoare);
    }
}

void UPDATE_db_inr_note(secretariat *db, const char *camp, char **valoare, int i) {
    if (strcmp(camp, "note") == 0) {
        db->inrolari[i].note[0] = strtof(valoare[0], NULL);
        db->inrolari[i].note[1] = strtof(valoare[1], NULL);
        db->inrolari[i].note[2] = strtof(valoare[2], NULL);
    }
}

void WHERE_db_stud(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp_set , const char *val_set, int i) {
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
        (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
        (strcmp(camp, "medie_generala") == 0 &&
        verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
        (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
            UPDATE_db_stud(db, camp_set, val_set, i);
    }
}

void WHERE_db_mat(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp_set , const char *val_set, int i) {
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
        (strcmp(camp, "nume_titular") == 0 &&
        verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
            UPDATE_db_mat(db, camp_set, val_set, i);
        }
}

void WHERE_db_inr(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp_set, char *val_set, char **val_note, int i, char calc_med) {
    if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
        (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
            if (val_set != NULL) {
                UPDATE_db_inr(db, camp_set, val_set, i);
            } else {
                UPDATE_db_inr_note(db, camp_set, val_note, i);
            }
            if (calc_med == 1) {
                for (int k = 0; k < db->nr_studenti; k++) {
                    if (db->studenti[k].id == db->inrolari[i].id_student) {
                        db->studenti[k].medie_generala =
                        calc_med_gen(db, db->nr_inrolari, db->inrolari[i].id_student, i);
                    }
                }
            }
        }
}

void AND_db_stud(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, const char *camp_set, const char *val_set) {
    for (int i = 0; i < db->nr_studenti; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
            (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
            (strcmp(camp, "medie_generala") == 0 &&
            verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
            (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
                WHERE_db_stud(db, camp2, operator2, valoare2, camp_set, val_set, i);
        }
    }
}

void AND_db_mat(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, const char *camp_set, const char *val_set) {
    for (int i = 0; i < db->nr_materii; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
            (strcmp(camp, "nume_titular") == 0 &&
            verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
                WHERE_db_mat(db, camp2, operator2, valoare2, camp_set, val_set, i);
        }
    }
}

void AND_db_inr(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, const char *camp_set,
char *val_set, char **val_note, char calc_med) {
    for (int i = 0; i < db->nr_inrolari; i++) {
        if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
            (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
                WHERE_db_inr(db, camp2, operator2, valoare2, camp_set, val_set, val_note, i, calc_med);
                if (calc_med == 1) {
                    for (int k = 0; k < db->nr_studenti; k++) {
                        if (db->studenti[k].id == db->inrolari[i].id_student) {
                            db->studenti[k].medie_generala =
                            calc_med_gen(db, db->nr_inrolari, db->inrolari[i].id_student, i);
                        }
                    }
                }
        }
    }
}

int DEL_stud(secretariat *db, const char *camp, const char *operator, const char *valoare, int i) {
    int cp_i = i;
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
        (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
        (strcmp(camp, "medie_generala") == 0 &&
        verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
        (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
            for (int j = i; j < db->nr_studenti - 1; j++) {
                db->studenti[j] = db->studenti[j + 1];
            }
            db->nr_studenti--;
            db->studenti = realloc(db->studenti, db->nr_studenti * sizeof(student));
            cp_i--;
        }
    return cp_i;
}

int DEL_mat(secretariat *db, const char *camp, const char *operator, const char *valoare, int i) {
    int cp_i = i;
    if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
        (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
        (strcmp(camp, "nume_titular") == 0 &&
        verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
            for (int j = i; j < db->nr_materii - 1; j++) {
                db->materii[j] = db->materii[j + 1];
            }
            db->nr_materii--;
            if (db->nr_materii != 0) {
                free(db->materii[db->nr_materii + 1].nume_titular);
                free(db->materii[db->nr_materii + 1].nume);
                db->materii = realloc(db->materii, db->nr_materii * sizeof(materie));
            }
            cp_i--;
        }
    return cp_i;
}

int DEL_inr(secretariat *db, const char *camp, const char *operator, const char *valoare, int i , char calc_med) {
    int cp_i = i;
    if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
        (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
            int cp_id = db->inrolari[i].id_student;
            for (int j = i; j < db->nr_inrolari - 1; j++) {
                db->inrolari[j] = db->inrolari[j + 1];
            }
            db->nr_inrolari--;
            db->inrolari = realloc(db->inrolari, db->nr_inrolari * sizeof(inrolare));
            if (calc_med == 1) {
                for (int k = 0; k < db->nr_studenti; k++) {
                    if (db->studenti[k].id == cp_id) {
                        db->studenti[k].medie_generala =
                        calc_med_gen(db, db->nr_inrolari, cp_id, i);
                    }
                }
            }
            cp_i--;
        }
    return cp_i;
}

void DEL_AND_stud(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2) {
    for (int i = 0; i < db->nr_studenti; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->studenti[i].id, atoi(valoare))) ||
            (strcmp(camp, "an_studiu") == 0 && verif_operatori(operator, db->studenti[i].an_studiu, atoi(valoare))) ||
            (strcmp(camp, "medie_generala") == 0 &&
            verif_operatori_float(operator, db->studenti[i].medie_generala, strtof(valoare, NULL))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->studenti[i].nume, valoare), 0)) ||
            (strcmp(camp, "statut") == 0 && verif_operatori(operator, db->studenti[i].statut, valoare[0]))) {
                i = DEL_stud(db, camp2, operator2, valoare2, i);
        }
    }
}

void DEL_AND_mat(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2) {
    for (int i = 0; i < db->nr_materii; i++) {
        if ((strcmp(camp, "id") == 0 && verif_operatori(operator, db->materii[i].id, atoi(valoare))) ||
            (strcmp(camp, "nume") == 0 && verif_operatori(operator, strcmp(db->materii[i].nume, valoare), 0)) ||
            (strcmp(camp, "nume_titular") == 0 &&
            verif_operatori(operator, strcmp(db->materii[i].nume_titular, valoare), 0))) {
                i = DEL_mat(db, camp2, operator2, valoare2, i);
        }
    }
}

void DEL_AND_inr(secretariat *db, const char *camp, const char *operator, const char *valoare,
const char *camp2, const char *operator2, const char *valoare2, char clac_med ) {
    for (int i = 0; i < db->nr_inrolari; i++) {
        if ((strcmp(camp, "id_student") == 0 && verif_operatori(operator, db->inrolari[i].id_student, atoi(valoare))) ||
            (strcmp(camp, "id_materie") == 0 && verif_operatori(operator, db->inrolari[i].id_materie, atoi(valoare)))) {
                i = DEL_inr(db, camp2, operator2, valoare2, i, clac_med);
                if (clac_med == 1) {
                    for (int k = 0; k < db->nr_studenti; k++) {
                        if (db->studenti[k].id == db->inrolari[i].id_student) {
                            db->studenti[k].medie_generala =
                            calc_med_gen(db, db->nr_inrolari, db->inrolari[i].id_student, i);
                        }
                    }
                }
        }
    }
}

int main(int argc, char *argv[]) {
    // TODO(student): Task 2
    int nr_linii = 0;
    char linie_cmd[MAX_INSTRUC][MAX_LINE];
    secretariat *db = citeste_secretariat(argv[1]);
    char **camp_dom = malloc(MAX_CAMP * sizeof(char *));
    scanf("%d", &nr_linii);
    getchar();
    for (int k = 0 ; k < nr_linii; k++) {
        fgets(linie_cmd[k], MAX_LINE, stdin);
    }
    for (int k = 0; k < nr_linii; k++) {
        int nr_camp = 0, all = 0;
        char *element = strtok(linie_cmd[k], " ");
        char *tabel = NULL;
        if (strcmp(element, "SELECT") == 0) {
            element = strtok(NULL, " ");
            if (strcmp(element, "*") != 0) {
                while (element[strlen(element) - 1] == ',') {
                    element[strlen(element) - 1] = '\0';
                    camp_dom[nr_camp] = element;
                    nr_camp++;
                    element = strtok(NULL, " ");
                }
                camp_dom[nr_camp] = element;
            } else {
                all = 1;
            }
            element = strtok(NULL, " ");
            if (strcmp(element, "FROM") == 0) {
                tabel = strtok(NULL, " ");
                element = strtok(NULL, " ");
                if (k != nr_linii - 1) {
                    if (tabel[strlen(tabel) - 2] == ';') {
                        tabel[strlen(tabel) - 2] = '\0';
                    }
                } else {
                    if (tabel[strlen(tabel) - 1] == ';') {
                        tabel[strlen(tabel) - 1] = '\0';
                    }
                }
            }
            // TASK 2.1.2
            // WHERE
            if (element != NULL && strcmp(element, "WHERE") == 0) {
                char *camp = strtok(NULL, " ");
                char *operator = strtok(NULL, " ");
                char *valoare = strtok(NULL, " ");
                element = strtok(NULL, " ");
                // AND
                if (element == NULL) {
                    if (k != nr_linii - 1) {
                        valoare[strlen(valoare) - 2] = '\0';
                    } else {
                        valoare[strlen(valoare) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        for (int i = 0; i < db->nr_studenti; i++) {
                            WHERE_stud(db, camp, operator, valoare, camp_dom, nr_camp, all, i);
                        }
                    } else if (strcmp(tabel, "materii") == 0) {
                        for (int i = 0; i < db->nr_materii; i++) {
                            WHERE_mat(db, camp, operator, valoare, camp_dom, nr_camp, all, i);
                        }
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        for (int i = 0; i < db->nr_inrolari; i++) {
                            WHERE_inr(db, camp, operator, valoare, camp_dom, nr_camp, all, i);
                        }
                    }
                } else if (strcmp(element, "AND") == 0) {
                    char *camp2 = strtok(NULL, " ");
                    char *operator2 = strtok(NULL, " ");
                    char *valoare2 = strtok(NULL, " ");
                    element = strtok(NULL, " ");
                    if (k != nr_linii - 1) {
                        valoare2[strlen(valoare2) - 2] = '\0';
                    } else {
                        valoare2[strlen(valoare2) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        AND_stud(db, camp, operator, valoare, camp2, operator2, valoare2, camp_dom, nr_camp, all);
                    } else if (strcmp(tabel, "materii") == 0) {
                        AND_mat(db, camp, operator, valoare, camp2, operator2, valoare2, camp_dom, nr_camp, all);
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        AND_inr(db, camp, operator, valoare, camp2, operator2, valoare2, camp_dom, nr_camp, all);
                    }
                }
            } else {
                if (strcmp(tabel, "studenti") == 0) {
                    for (int i = 0; i < db->nr_studenti; i++) {
                        verif_studenti(db, camp_dom, nr_camp, all, i);
                    }
                } else if (strcmp(tabel, "materii") == 0) {
                    for (int i = 0; i < db->nr_materii; i++) {
                        verif_materii(db, camp_dom, nr_camp, all, i);
                    }
                } else if (strcmp(tabel, "inrolari") == 0) {
                    for (int i = 0; i < db->nr_inrolari; i++) {
                        verif_inrolari(db, camp_dom, nr_camp, all, i);
                    }
                }
            }
        // 2.2.1
        } else if (strcmp(element, "UPDATE") == 0) {
            char **val_nota = malloc(3 * sizeof(char *));
            char *val_set = NULL;
            char *tabel = NULL, *element = NULL;
            char calc_med = 0;

            tabel = strtok(NULL, " ");
            element = strtok(NULL, " ");
            char *camp_set = strtok(NULL, " ");
            element = strtok(NULL, " ");

            if (strcmp(camp_set, "note") == 0) {
                val_nota[0] = strtok(NULL, " ");
                val_nota[1] = strtok(NULL, " ");
                val_nota[2] = strtok(NULL, " ");
                calc_med = 1;
            } else if (camp_set[0] == 'n' && camp_set[1] == 'u') {
                val_set = strtok(NULL, "\"");
            } else {
                val_set = strtok(NULL, " ");
            }

            element = strtok(NULL, " ");
            if (strcmp(element, "WHERE") == 0) {
                char *camp = strtok(NULL, " ");
                char *operator = strtok(NULL, " ");
                char *valoare = strtok(NULL, " ");
                element = strtok(NULL, " ");
                // AND
                if (element == NULL) {
                    if (k != nr_linii - 1) {
                        valoare[strlen(valoare) - 2] = '\0';
                    } else {
                        valoare[strlen(valoare) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        for (int i = 0; i < db->nr_studenti; i++) {
                            WHERE_db_stud(db, camp, operator, valoare, camp_set, val_set, i);
                        }
                    } else if (strcmp(tabel, "materii") == 0) {
                        for (int i = 0; i < db->nr_materii; i++) {
                            WHERE_db_mat(db, camp, operator, valoare, camp_set, val_set, i);
                        }
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        for (int i = 0; i < db->nr_inrolari; i++) {
                            WHERE_db_inr(db, camp, operator, valoare, camp_set, val_set, val_nota, i, calc_med);
                        }
                    }
                } else if (strcmp(element, "AND") == 0) {
                    char *camp2 = strtok(NULL, " ");
                    char *operator2 = strtok(NULL, " ");
                    char *valoare2 = strtok(NULL, " ");
                    element = strtok(NULL, " ");
                    if (k != nr_linii - 1) {
                        valoare2[strlen(valoare2) - 2] = '\0';
                    } else {
                        valoare2[strlen(valoare2) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        AND_db_stud(db, camp, operator, valoare, camp2, operator2, valoare2, camp_set, val_set);
                    } else if (strcmp(tabel, "materii") == 0) {
                        AND_db_mat(db, camp, operator, valoare, camp2, operator2, valoare2, camp_set, val_set);
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        AND_db_inr(db, camp, operator, valoare, camp2,
                        operator2, valoare2, camp_set, val_set, val_nota, calc_med);
                    }
                }
            }
            free(val_nota);
        // 2.2.2
        } else if (strcmp(element, "DELETE") == 0) {
            char calc_med = 0;
            element = strtok(NULL, " ");
            tabel = strtok(NULL, " ");
            element = strtok(NULL, " ");
            if (strcmp(element, "WHERE") == 0) {
                char *camp = strtok(NULL, " ");
                if (strcmp(camp, "id_materie") == 0) {
                    calc_med = 1;
                }
                char *operator = strtok(NULL, " ");
                char *valoare = strtok(NULL, " ");
                element = strtok(NULL, " ");
                // AND
                if (element == NULL) {
                    if (k != nr_linii - 1) {
                        valoare[strlen(valoare) - 2] = '\0';
                    } else {
                        valoare[strlen(valoare) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        for (int i = 0; i < db->nr_studenti; i++) {
                            i = DEL_stud(db, camp, operator, valoare, i);
                        }
                    } else if (strcmp(tabel, "materii") == 0) {
                        for (int i = 0; i < db->nr_materii; i++) {
                            i = DEL_mat(db, camp, operator, valoare, i);
                        }
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        for (int i = 0; i < db->nr_inrolari; i++) {
                            i = DEL_inr(db, camp, operator, valoare, i, calc_med);
                        }
                    }
                } else if (strcmp(element, "AND") == 0) {
                    char *camp2 = strtok(NULL, " ");
                    if (strcmp(camp2, "id_materie") == 0) {
                        calc_med = 1;
                    }
                    char *operator2 = strtok(NULL, " ");
                    char *valoare2 = strtok(NULL, " ");
                    element = strtok(NULL, " ");
                    if (k != nr_linii - 1) {
                        valoare2[strlen(valoare2) - 2] = '\0';
                    } else {
                        valoare2[strlen(valoare2) - 1] = '\0';
                    }
                    if (strcmp(tabel, "studenti") == 0) {
                        DEL_AND_stud(db, camp, operator, valoare, camp2, operator2, valoare2);
                    } else if (strcmp(tabel, "materii") == 0) {
                        DEL_AND_mat(db, camp, operator, valoare, camp2, operator2, valoare2);
                    } else if (strcmp(tabel, "inrolari") == 0) {
                        DEL_AND_inr(db, camp, operator, valoare, camp2, operator2, valoare2, calc_med);
                    }
                }
            }
        }
    }
    if (db->nr_studenti != 0) {
        db->studenti = realloc(db->studenti, db->nr_studenti * sizeof(student));
    }
    if (db->nr_materii != 0) {
        db->materii = realloc(db->materii, db->nr_materii * sizeof(materie));
    }
    if (db->nr_inrolari != 0) {
        db->inrolari = realloc(db->inrolari, db->nr_inrolari * sizeof(inrolare));
    }
    free(camp_dom);
    elibereaza_secretariat(&db);
    return 0;
}
