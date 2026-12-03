#include "common.h"
#include <stdlib.h>
#include <string.h>

Grade grades[MAX_GRADES];
int grade_count = 0;

YearInfo years[NUM_YEARS];
Student students[MAX_STUDENTS];
int student_count = 0;
int required_credits = 0;
Milestone project_milestones[MAX_MILESTONES];
int milestone_count = 0;

const char *const alert_types[NUM_ALERT_TYPES] = { "Absence", "Low grades" };
Alert alerts[MAX_ALERTS];
int alert_count = 0;

Prereq prereqs[MAX_PREREQS];
int prereq_count = 0;
int max_credits = 0;

char specializations[MAX_SPECS][128];
int spec_count = 0;
int registration_open = 0;
Registration registrations[MAX_REGISTRATIONS];
int registration_count = 0;
Professor professors[MAX_PROFESSORS];
int professor_count = 0;

char default_lang[8] = "en";

char ui_lang[8] = "en";

const char *const alert_statuses[3] = { "new", "read", "resolved" };

const char *const term_names[NUM_TERMS] = { "Fall", "Spring", "Summer" };
Slot schedule[MAX_SLOTS];
int slot_count = 0;

/* Copy text into a fixed-size field without ever overflowing it */
static void copy_text(char *dest, size_t size, const char *src) {
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';

    if (strlen(src) > size - 1) {            /* the text was cut: never leave half a letter */
        size_t n = strlen(dest);
        size_t cont = 0;
        while (n > 0 && ((unsigned char)dest[n - 1] & 0xC0) == 0x80) {
            n--;
            cont++;
        }
        if (n > 0) {
            unsigned char lead = (unsigned char)dest[n - 1];
            size_t need = (lead >= 0xF0) ? 3 : (lead >= 0xE0) ? 2 : (lead >= 0xC0) ? 1 : 0;
            if (need > cont) dest[n - 1] = '\0';
        }
    }
}

/* Cut a line into fields at each '|'. Returns how many fields were found. */
static int split(char *line, char *fields[], int max) {
    int n = 0;
    char *p = line;
    while (n < max) {
        fields[n++] = p;
        char *bar = strchr(p, '|');
        if (bar == NULL) break;
        *bar = '\0';
        p = bar + 1;
    }
    return n;
}

/* Each handler stores one line. It returns 1 if the line was good, 0 if not. */
typedef int (*RecordHandler)(char *fld[], int n);

static int read_records(const char *filename, int max_fields, RecordHandler handle) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Cannot open %s (it must be in the folder you run the program from)\n",
                filename);
        return 0;
    }

    char line[1024];
    char *fld[4 + MAX_COURSES];
    int line_no = 0;

    while (fgets(line, sizeof line, f) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || line[0] == '#') continue;   /* blank or comment */

        int n = split(line, fld, max_fields);
        if (!handle(fld, n)) {
            fprintf(stderr, "%s line %d skipped (bad or missing values)\n", filename, line_no);
        }
    }
    fclose(f);
    return 1;
}

static int find_term(const char *name) {
    for (int t = 0; t < NUM_TERMS; t++) {
        if (strcmp(term_names[t], name) == 0) return t;
    }
    return -1;
}

static int find_spec(const char *name) {
    for (int i = 0; i < spec_count; i++) {
        if (strcmp(specializations[i], name) == 0) return i + 1;
    }
    return -1;
}

const char *spec_name(int spec) {
    if (spec < 1 || spec > spec_count) return "None";
    return specializations[spec - 1];
}

static int handle_spec(char *fld[], int n) {
    if (n != 1 || spec_count >= MAX_SPECS) return 0;
    copy_text(specializations[spec_count++], sizeof specializations[0], fld[0]);
    return 1;
}

static int handle_course(char *fld[], int n) {
    if (n != 6) return 0;
    int yr = atoi(fld[0]);
    int term = find_term(fld[1]);
    int spec = (strcmp(fld[5], "All") == 0) ? 0 : find_spec(fld[5]);
    if (yr < 1 || yr > NUM_YEARS || term < 0 || spec < 0) return 0;

    YearInfo *y = &years[yr - 1];
    if (y->count >= MAX_COURSES) return 0;

    Course *c = &y->courses[y->count++];
    c->term = term;
    c->spec = spec;
    copy_text(c->name, sizeof c->name, fld[2]);
    copy_text(c->instructor, sizeof c->instructor, fld[3]);
    c->credits = atoi(fld[4]);
    return 1;
}

static int handle_student(char *fld[], int n) {
    if ((n != 4 && n != 5) || student_count >= MAX_STUDENTS) return 0;
    int yr = atoi(fld[2]);
    int term = find_term(fld[3]);
    if (yr < 1 || yr > NUM_YEARS || term < 0) return 0;

        int spec = 0;
    if (n == 5 && fld[4][0] != '\0') {
        spec = find_spec(fld[4]);
        if (spec < 0) return 0;
        if (yr < 2) {          /* specializations start in Year 2, Fall term */
            fprintf(stderr, "students.txt: %s is in Year 1, so the specialization is ignored\n",
                    fld[1]);
            spec = 0;
        }
    }

    Student *s = &students[student_count];
    memset(s, 0, sizeof *s);
    s->id = atoi(fld[0]);
    copy_text(s->name, sizeof s->name, fld[1]);
    s->year = yr;
    s->term = term;
    s->spec = spec;
    student_count++;
    return 1;
}

static int handle_slot(char *fld[], int n) {
    if (n != 6 || slot_count >= MAX_SLOTS) return 0;
    int yr = atoi(fld[0]);
    int term = find_term(fld[1]);
    if (yr < 1 || yr > NUM_YEARS || term < 0) return 0;

    Slot *s = &schedule[slot_count++];
    s->year = yr;
    s->term = term;
    copy_text(s->course, sizeof s->course, fld[2]);
    copy_text(s->days, sizeof s->days, fld[3]);
    copy_text(s->time, sizeof s->time, fld[4]);
    copy_text(s->room, sizeof s->room, fld[5]);
    return 1;
}


static double clamp_gpa(double g) {
    if (g < 0) return 0;
    if (g > 4) return 4;
    return g;
}

int find_course(int year, const char *name) {
    const YearInfo *y = &years[year - 1];
    for (int i = 0; i < y->count; i++) {
        if (strcmp(y->courses[i].name, name) == 0) return i;
    }
    return -1;
}

static int handle_grade(char *fld[], int n) {
    if (n != 6 || grade_count >= MAX_GRADES) return 0;
    int yr = atoi(fld[1]);
    if (yr < 1 || yr > NUM_YEARS) return 0;
    int course = find_course(yr, fld[2]);
    if (course < 0) return 0;

    Grade *g = &grades[grade_count++];
    g->student = atoi(fld[0]);
    g->year = yr;
    g->course = course;
    g->quiz = clamp_gpa(atof(fld[3]));
    g->mid = clamp_gpa(atof(fld[4]));
    g->final = clamp_gpa(atof(fld[5]));
    return 1;
}

static int handle_registration(char *fld[], int n) {
    if (n != 4 || registration_count >= MAX_REGISTRATIONS) return 0;
    int yr = atoi(fld[1]);
    int term = find_term(fld[2]);
    if (yr < 1 || yr > NUM_YEARS || term < 0) return 0;
    int course = find_course(yr, fld[3]);
    if (course < 0 || years[yr - 1].courses[course].term != term) return 0;

    Registration *r = &registrations[registration_count++];
    r->student = atoi(fld[0]);
    r->year = yr;
    r->term = term;
    r->course = course;
    return 1;
}

static int handle_professor(char *fld[], int n) {
    if (n != 2 || professor_count >= MAX_PROFESSORS) return 0;
    Professor *p = &professors[professor_count++];
    p->id = atoi(fld[0]);
    copy_text(p->name, sizeof p->name, fld[1]);
    return 1;
}

static int handle_milestone(char *fld[], int n) {
    if (n != 3 || milestone_count >= MAX_MILESTONES) return 0;

    Milestone *m = &project_milestones[milestone_count++];
    copy_text(m->name, sizeof m->name, fld[0]);
    copy_text(m->due, sizeof m->due, fld[1]);
    m->done = atoi(fld[2]);
    return 1;
}

static int handle_setting(char *fld[], int n) {
    if (n != 2) return 0;
    if (strcmp(fld[0], "required_credits") == 0) {
        required_credits = atoi(fld[1]);
        return 1;
    }
        if (strcmp(fld[0], "registration_open") == 0) {
        registration_open = (atoi(fld[1]) != 0);
        return 1;
    }
        if (strcmp(fld[0], "max_credits") == 0) {
        max_credits = atoi(fld[1]);
        return 1;
    }
        if (strcmp(fld[0], "language") == 0) {
        if (strcmp(fld[1], "en") != 0 && strcmp(fld[1], "ar") != 0) return 0;
        copy_text(default_lang, sizeof default_lang, fld[1]);
        return 1;
    }
    return 0;
}

/* Finds a course by name in any year */
static int find_any(const char *name, int *year, int *course) {
    for (int yr = 1; yr <= NUM_YEARS; yr++) {
        int c = find_course(yr, name);
        if (c >= 0) {
            *year = yr;
            *course = c;
            return 1;
        }
    }
    return 0;
}

static int handle_prereq(char *fld[], int n) {
    if (n != 2 || prereq_count >= MAX_PREREQS) return 0;
    int y1, c1, y2, c2;
    if (!find_any(fld[0], &y1, &c1) || !find_any(fld[1], &y2, &c2)) return 0;

    Prereq *p = &prereqs[prereq_count++];
    p->year = y1;
    p->course = c1;
    p->req_year = y2;
    p->req_course = c2;
    return 1;
}

static int handle_alert(char *fld[], int n) {
    if (n != 6 || alert_count >= MAX_ALERTS) return 0;

    int type = -1, status = -1;
    for (int i = 0; i < NUM_ALERT_TYPES; i++) {
        if (strcmp(alert_types[i], fld[2]) == 0) type = i;
    }
    for (int i = 0; i < 3; i++) {
        if (strcmp(alert_statuses[i], fld[4]) == 0) status = i;
    }
    if (type < 0 || status < 0) return 0;

    Alert *a = &alerts[alert_count++];
    a->id = atoi(fld[0]);
    a->student = atoi(fld[1]);
    a->type = type;
    copy_text(a->date, sizeof a->date, fld[3]);
    a->status = status;
    copy_text(a->message, sizeof a->message, fld[5]);
    return 1;
}

int load_data(void) {
    for (int y = 0; y < NUM_YEARS; y++) {
        snprintf(years[y].label, sizeof years[y].label, "Year %d", y + 1);
    }
    slot_count = 0;
    grade_count = 0;
    spec_count = 0;
    registration_count = 0;
    professor_count = 0;
    registration_open = 0;
    alert_count = 0;
    prereq_count = 0;
    max_credits = 0;
    strcpy(default_lang, "en");
    strcpy(ui_lang, "en");
    if (!read_records("specializations.txt",   1, handle_spec))           return 0;
    if (!read_records("courses.txt",           6, handle_course))         return 0;
    if (!read_records("prerequisites.txt",     2, handle_prereq))         return 0;
    if (!read_records("schedule.txt",          6, handle_slot))           return 0;
    if (!read_records("students.txt",          5, handle_student))        return 0;
    if (!read_records("grades.txt",            6, handle_grade))          return 0;
    if (!read_records("registrations.txt",     4, handle_registration))   return 0;
    if (!read_records("professors.txt",        2, handle_professor))      return 0;
    if (!read_records("project.txt",           3, handle_milestone))      return 0;
    if (!read_records("settings.txt",          2, handle_setting))        return 0;
    if (!read_records("alerts.txt",            6, handle_alert))          return 0;

    if (student_count == 0) {
        fprintf(stderr, "students.txt contains no valid students\n");
        return 0;
    }
    return 1;
}

/* Replaces real with tmp, keeping the old file as <real>.bak */
int replace_file(const char *tmp, const char *real) {
    char bak[80];
    snprintf(bak, sizeof bak, "%s.bak", real);
    remove(bak);
    rename(real, bak);
    if (rename(tmp, real) != 0) {
        rename(bak, real);       /* put the old file back */
        return 0;
    }
    return 1;
}

int save_settings(void) {
    FILE *f = fopen("settings.tmp", "w");
    if (f == NULL) return 0;
            fprintf(f, "required_credits|%d\nregistration_open|%d\nmax_credits|%d\nlanguage|%s\n",
            required_credits, registration_open, max_credits, default_lang);
    if (fclose(f) != 0) return 0;
    return replace_file("settings.tmp", "settings.txt");
}
