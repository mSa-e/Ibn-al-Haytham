#include "common.h"
#include <string.h>

#define MAX_TAUGHT (NUM_YEARS * MAX_COURSES)

typedef struct {
    int year;
    int course;      /* position in that year's course list */
} Taught;

static const char PROF_CSS[] =
    ".pgrade{display:none;min-height:0}"
    ".pgrade:target{display:block}"
    ".pgrade td input{width:90px;padding:6px 8px;border:1px solid #9aa59e;"
    "border-radius:2px;background:#fff;font:inherit}";

/* Every course whose instructor has this professor's name */
static int taught_courses(const Professor *p, Taught list[]) {
    int n = 0;
    for (int yr = 1; yr <= NUM_YEARS; yr++) {
        const YearInfo *y = &years[yr - 1];
        for (int i = 0; i < y->count; i++) {
            if (strcmp(y->courses[i].instructor, p->name) == 0 && n < MAX_TAUGHT) {
                list[n].year = yr;
                list[n].course = i;
                n++;
            }
        }
    }
    return n;
}

static void write_subjects(FILE *f, const Taught list[], int n) {
    fputs("<section id='subjects'><h2>My subjects</h2>", f);
    if (n == 0) {
        fputs("<p class='sub'>No subjects are assigned to you yet.</p></section>", f);
        return;
    }
    fputs("<p class='sub'>To edit grades, choose a subject under Grades in the side panel.</p>"
          "<div class='table-wrap'><table><thead><tr><th scope='col'>Course</th><th scope='col'>Year</th>"
          "<th scope='col'>Term</th><th scope='col'>Credits</th><th scope='col'>Specialization</th></tr></thead><tbody>", f);
    for (int k = 0; k < n; k++) {
        const Course *c = &years[list[k].year - 1].courses[list[k].course];
        fprintf(f, "<tr><td>%s</td><td>%d</td><td>%s</td><td>%d</td><td>%s</td></tr>",
                esc(c->name), list[k].year, term_names[c->term], c->credits,
                (c->spec == 0) ? "All" : esc(spec_name(c->spec)));
    }
    fputs("</tbody></table></div></section>", f);
}

static int slot_is_mine(const Professor *p, const Slot *sl) {
    int c = find_course(sl->year, sl->course);
    return c >= 0 && strcmp(years[sl->year - 1].courses[c].instructor, p->name) == 0;
}

static void write_prof_list(FILE *f, const Professor *p) {
    int any = 0;

    for (int t = 0; t < NUM_TERMS; t++) {
        int found = 0;
        for (int i = 0; i < slot_count; i++) {
            if (schedule[i].term != t || !slot_is_mine(p, &schedule[i])) continue;

            if (!found) {
                fprintf(f, "<h3>%s term</h3><div class='table-wrap'><table>"
                           "<thead><tr><th scope='col'>Course</th><th scope='col'>Year</th><th scope='col'>Days</th>"
                           "<th scope='col'>Time</th><th scope='col'>Room</th></tr></thead><tbody>", term_names[t]);
                found = 1;
            }
            fprintf(f, "<tr><td>%s</td><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>",
                    esc(schedule[i].course), schedule[i].year, esc(schedule[i].days),
                    esc(schedule[i].time), esc(schedule[i].room));
        }
        if (found) {
            fputs("</tbody></table></div>", f);
            any = 1;
        }
    }
    if (!any) fputs("<p class='sub'>No classes are scheduled yet.</p>", f);
}

static void write_prof_week(FILE *f, const Professor *p) {
    int any = 0;

    for (int t = 0; t < NUM_TERMS; t++) {
        const Slot *mine[MAX_SLOTS];
        int n = 0;
        for (int i = 0; i < slot_count; i++) {
            if (schedule[i].term == t && slot_is_mine(p, &schedule[i])) {
                mine[n++] = &schedule[i];
            }
        }
        if (write_week_grid(f, t, mine, n)) any = 1;
    }
    if (!any) fputs("<p class='sub'>No classes are scheduled yet.</p>", f);
}

static void write_prof_schedule(FILE *f, const Professor *p) {
    fputs("<section id='schedule'><h2>Schedule</h2>"
          "<input type='radio' class='vs-radio' name='sched-view' id='view-list' checked>"
          "<label class='vs-label' for='view-list'>List</label>"
          "<input type='radio' class='vs-radio' name='sched-view' id='view-week'>"
          "<label class='vs-label' for='view-week'>Week</label>"
          "<div class='view-list'>", f);
    write_prof_list(f, p);
    fputs("</div><div class='view-week'>", f);
    write_prof_week(f, p);
    fputs("</div></section>", f);
}

/* One grade form: every student who is taking or has finished this course */
static void write_grade_form(FILE *f, const Professor *p, int year, int course) {
    const Course *c = &years[year - 1].courses[course];
    int shown = 0;

    fprintf(f,
        "<section class='pgrade' id='grades-%d-%d'><h2>%s</h2>"
        "<p class='sub'>%s, %s term. Grades are out of 4.0. Grades of the current term "
        "become visible to students when the term ends.</p>"
        "<form method='post' action='/professor/grades'>"
        "<input type='hidden' name='professor_id' value='%d'>"
        "<input type='hidden' name='year' value='%d'>"
        "<input type='hidden' name='course' value='%s'>"
        "<div class='table-wrap'><table><thead><tr><th scope='col'>Student</th><th scope='col'>Quizzes</th>"
        "<th scope='col'>Midterm</th><th scope='col'>Final</th></tr></thead><tbody>",
        year, course, esc(c->name), esc(years[year - 1].label), term_names[c->term],
        p->id, year, esc(c->name));

    for (int i = 0; i < student_count; i++) {
        const Student *s = &students[i];
        if (!student_takes(s, year, course)) continue;
        if (!(term_is_past(s, year, c->term) || (s->year == year && s->term == c->term))) {
            continue;
        }

        const Grade *g = grade_record(s->id, year, course);
        fprintf(f,
            "<tr><td>%s</td>"
            "<td><input type='number' name='quiz_%d' min='0' max='4' step='0.01' value='%.2f'></td>"
            "<td><input type='number' name='mid_%d' min='0' max='4' step='0.01' value='%.2f'></td>"
            "<td><input type='number' name='final_%d' min='0' max='4' step='0.01' value='%.2f'></td>"
            "</tr>",
            esc(s->name),
            s->id, g ? g->quiz : 0.0,
            s->id, g ? g->mid : 0.0,
            s->id, g ? g->final : 0.0);
        shown++;
    }
    fputs("</tbody></table></div>", f);

    if (shown == 0) fputs("<p class='sub'>No students are taking this subject yet.</p>", f);
    else            fputs("<button type='submit'>Save grades</button>", f);
    fputs("</form></section>", f);
}

static int write_professor_page(const Professor *p) {
    Taught list[MAX_TAUGHT];
    int n = taught_courses(p, list);

    NavItem nav[3 + MAX_TAUGHT];
    char ids[MAX_TAUGHT][32];
    char titles[MAX_TAUGHT][160];

    nav[0].id = "overview"; nav[0].title = "Overview";
    nav[1].id = "subjects"; nav[1].title = "My subjects";
    nav[2].id = "schedule"; nav[2].title = "Schedule";
    for (int k = 0; k < n; k++) {
        snprintf(ids[k], sizeof ids[k], "grades-%d-%d", list[k].year, list[k].course);
        snprintf(titles[k], sizeof titles[k], "Grades: %s",
                 years[list[k].year - 1].courses[list[k].course].name);
        nav[3 + k].id = ids[k];
        nav[3 + k].title = titles[k];
    }
    int nav_count = 3 + n;

    for (int lang = 0; lang < 2; lang++) {
        char filename[80];
        set_language(lang == 0 ? "en" : "ar");
        set_current_page("professor", p->id);
        page_name(filename, sizeof filename, "professor", p->id);

        FILE *f = fopen(filename, "w");
        if (f == NULL) {
            perror(filename);
            set_language("en");
            return 0;
        }

        write_head_open(f, "Professor - Student Dashboard");
        fputs(PROF_CSS, f);
        for (int k = 0; k < nav_count; k++) {
            fprintf(f, "body:has(#%s:target) .sidebar a[href='#%s']"
                       "{color:#fff;font-weight:600;border-left-color:var(--mark);"
                       "border-right-color:var(--mark)}",
                    nav[k].id, nav[k].id);
        }
        write_head_close(f);

        write_body_start(f, "Professor", nav, nav_count);
        fprintf(f, "<section id='overview'><h2>Welcome, %s</h2><p class='sub'>Professor</p>"
                   "<dl class='facts'><div><dt>Subjects</dt><dd>%d</dd></div></dl></section>",
                esc(p->name), n);
        write_subjects(f, list, n);
        write_prof_schedule(f, p);
        for (int k = 0; k < n; k++) {
            write_grade_form(f, p, list[k].year, list[k].course);
        }
        write_body_end(f, 0);

        fclose(f);
        translate_page(filename);
    }
    set_language("en");
    return 1;
}

int main(void) {
    if (!load_data()) return 1;

    int written = 0;
    for (int i = 0; i < professor_count; i++) {
        if (write_professor_page(&professors[i])) written++;
    }
    printf("Wrote %d professor page(s)\n", written);
    return 0;
}