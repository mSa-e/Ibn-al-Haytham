#include "common.h"

int main(int argc, char **argv) {
    if (!load_data()) return 1;

    int confirmed = (argc > 1 && strcmp(argv[1], "--yes") == 0);
    printf("This moves all %d students forward one term and turns registration off.\n",
           student_count);
    if (!confirmed) {
        char answer[16];
        printf("Type YES to continue: ");
        if (fgets(answer, sizeof answer, stdin) == NULL || strncmp(answer, "YES", 3) != 0) {
            printf("Cancelled. Nothing was changed.\n");
            return 1;
        }
    }

    FILE *out = fopen("students.tmp", "w");
    if (out == NULL) {
        perror("students.tmp");
        return 1;
    }
    fputs("# id|name|year|current term|specialization (empty until chosen)\n", out);

    int graduated = 0;
    for (int i = 0; i < student_count; i++) {
        const Student *s = &students[i];
        int year = s->year;
        int term = s->term + 1;

        if (term == NUM_TERMS) {          /* Summer leads to the next year's Fall */
            term = 0;
            year++;
        }
        if (year > NUM_YEARS) {           /* finished Year 4 Summer */
            graduated++;
            continue;
        }
        fprintf(out, "%d|%s|%d|%s|%s\n", s->id, s->name, year, term_names[term],
                (s->spec > 0) ? spec_name(s->spec) : "");
    }
    if (fclose(out) != 0 || !replace_file("students.tmp", "students.txt")) {
        fprintf(stderr, "Could not write students.txt. Nothing was changed.\n");
        return 1;
    }

    /* Graduates are kept in alumni.txt, in the same format, as Year 4 Summer */
    if (graduated > 0) {
        FILE *alumni = fopen("alumni.txt", "a");
        if (alumni != NULL) {
            for (int i = 0; i < student_count; i++) {
                const Student *s = &students[i];
                if (s->year == NUM_YEARS && s->term == NUM_TERMS - 1) {
                    fprintf(alumni, "%d|%s|%d|%s|%s\n", s->id, s->name, s->year,
                            term_names[s->term], (s->spec > 0) ? spec_name(s->spec) : "");
                }
            }
            fclose(alumni);
        }
    }

    registration_open = 0;
    if (!save_settings()) fprintf(stderr, "Warning: could not update settings.txt\n");

    printf("Done. %d student(s) moved forward, %d graduated.\n",
           student_count - graduated, graduated);
    printf("The old list is saved as students.txt.bak.\n");
    printf("Now run year1, year2, year3, year4, professor and admin to rebuild the pages.\n");
    return 0;
}