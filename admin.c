#include "common.h"

# include <stdlib.h>


static void write_alert_form(FILE *f, const Student *s) {
    fputs("<h3>Academic alerts</h3>", f);
        if (write_alert_list(f, s->id, 1) == 0) {
        fputs("<p class='sub'>No alerts have been sent to this student.</p>", f);
    }

    fprintf(f,
        "<form method='post' action='/admin/alert'>"
        "<input type='hidden' name='student_id' value='%d'>"
        "<label class='field'>Reason<select name='type'>", s->id);
    for (int i = 0; i < NUM_ALERT_TYPES; i++) {
        fprintf(f, "<option value='%s'>%s</option>", alert_types[i], alert_types[i]);
    }
    fputs("</select></label>"
          "<label class='field'>Message to the student"
          "<textarea name='message' rows='4' maxlength='200' required></textarea></label>"
          "<button type='submit'>Send alert</button></form>", f);
}

static void write_student_form(FILE *f, const Student *s) {
    fprintf(f,
        "<section class='student' id='student-%d'><h2>Edit %s</h2>"
        "<form method='post' action='/admin/save'>"
        "<input type='hidden' name='id' value='%d'>"
        "<label class='field'>Name"
        "<input type='text' name='name' value='%s'></label>"
        "<label class='field'>Year<select name='year'>",
        s->id, esc(s->name), s->id, esc(s->name));

    for (int yr = 1; yr <= NUM_YEARS; yr++) {
        fprintf(f, "<option value='%d'%s>%s</option>",
                yr, (yr == s->year) ? " selected" : "", esc(years[yr - 1].label));
    }
    fputs("</select></label><label class='field'>Term<select name='term'>", f);
    for (int t = 0; t < NUM_TERMS; t++) {
        fprintf(f, "<option value='%s'%s>%s</option>",
                term_names[t], (t == s->term) ? " selected" : "", term_names[t]);
    }
    fputs("</select></label>", f);

    if (s->year >= 2) {
        fputs("<label class='field'>Specialization<select name='specialization'>"
              "<option value=''>None</option>", f);
        for (int k = 0; k < spec_count; k++) {
            fprintf(f, "<option value='%s'%s>%s</option>",
                    esc(specializations[k]), (s->spec == k + 1) ? " selected" : "",
                    esc(specializations[k]));
        }
        fputs("</select></label>", f);
    } else {
        fputs("<p class='sub'>Specializations start in Year 2, Fall term.</p>", f);
    }

    /* Grades of every finished term, plus the current term */
    for (int yr = 1; yr <= s->year; yr++) {
        const YearInfo *yi = &years[yr - 1];
        for (int t = 0; t < NUM_TERMS; t++) {
            int current = (yr == s->year && t == s->term);
            if (!term_is_past(s, yr, t) && !current) continue;

            fprintf(f, "<h3>%s, %s term%s</h3>", esc(yi->label), term_names[t],
                    current ? " (current term, hidden from the student until it ends)" : "");
            for (int i = 0; i < yi->count; i++) {
                if (yi->courses[i].term != t || !student_takes(s, yr, i)) continue;

                const Grade *g = grade_record(s->id, yr, i);
                fprintf(f,
                    "<fieldset class='grade-row'><legend>%s</legend>"
                    "<label>Quizzes<input type='number' name='quiz_%d_%d' "
                    "min='0' max='4' step='0.01' value='%.2f'></label>"
                    "<label>Midterm<input type='number' name='mid_%d_%d' "
                    "min='0' max='4' step='0.01' value='%.2f'></label>"
                    "<label>Final<input type='number' name='final_%d_%d' "
                    "min='0' max='4' step='0.01' value='%.2f'></label>"
                    "</fieldset>",
                    esc(yi->courses[i].name),
                    yr, i, g ? g->quiz : 0.0,
                    yr, i, g ? g->mid : 0.0,
                    yr, i, g ? g->final : 0.0);
            }
        }
    }
    fputs("<button type='submit'>Save changes</button></form>", f);
    write_alert_form(f, s);
    fputs("</section>", f);
}

static const char SEARCH_BOX[] =
    "<a href='#registration'>Registration</a>"
    "<a href='#manage-courses'>Courses</a>"
    "<a href='#manage-schedule'>Schedule</a>"
    "<a href='#manage-professors'>Professors</a>"
    "<a href='#manage-prereqs'>Prerequisites</a>"
    "<a href='#manage-settings'>Settings</a>"
    "<a href='#watch'>Students to watch</a>"
    "<a href='#end-of-term'>End of term</a>"
    "<div class='search'>"
    "<input type='search' id='student-search' placeholder='Search name or ID' "
    "autocomplete='off' aria-label='Search students'>"
    "<p class='search-count' id='search-count'></p></div>";

static const char SEARCH_SCRIPT[] =
    "<script>"
    "var box=document.getElementById('student-search');"
    "var count=document.getElementById('search-count');"
    "var links=document.querySelectorAll('.sidebar nav a');"
    "function filter(){"
      "var q=box.value.trim().toLowerCase();"
      "var shown=0;"
      "links.forEach(function(l){"
        "var text=(l.textContent+' '+l.getAttribute('href').replace('#student-','')).toLowerCase();"
        "var match=text.indexOf(q)!==-1;"
        "l.hidden=!match;"
        "if(match){shown++;}"
      "});"
      "count.textContent=(q==='')?'':(shown===0?'No students found':shown+' of '+links.length+' students');"
    "}"
    "box.addEventListener('input',filter);"
    "box.addEventListener('keydown',function(e){"
      "if(e.key==='Enter'){"
        "e.preventDefault();"
        "var first=document.querySelector('.sidebar nav a:not([hidden])');"
        "if(first){location.hash=first.getAttribute('href');}"
      "}"
    "});"
    "</script>";

    static void write_registration_toggle(FILE *f) {
    fprintf(f,
        "<section class='student' id='registration'><h2>Registration</h2>"
        "<p class='sub'>Registration is currently <b>%s</b>. When it is open, students can "
        "change their subjects for the next term.</p>"
        "<form method='post' action='/admin/registration'>"
        "<input type='hidden' name='open' value='%d'>"
        "<button type='submit'>%s registration</button></form></section>",
        registration_open ? "open" : "closed",
        registration_open ? 0 : 1,
        registration_open ? "Close" : "Open");
}

/* ---------- Editors for the data files ---------- */

static void write_year_select(FILE *f, const char *name, int i, int selected) {
    fprintf(f, "<select name='%s_%d' aria-label='Year'>", name, i);
    for (int y = 1; y <= NUM_YEARS; y++) {
        fprintf(f, "<option value='%d'%s>%d</option>", y, (y == selected) ? " selected" : "", y);
    }
    fputs("</select>", f);
}

static void write_term_select(FILE *f, const char *name, int i, int selected) {
    fprintf(f, "<select name='%s_%d' aria-label='Term'>", name, i);
    for (int t = 0; t < NUM_TERMS; t++) {
        fprintf(f, "<option value='%s'%s>%s</option>",
                term_names[t], (t == selected) ? " selected" : "", term_names[t]);
    }
    fputs("</select>", f);
}

/* c == NULL writes a blank row for adding a new course */
static void write_course_row(FILE *f, int i, int year, const Course *c) {
    char credits[8] = "";
    if (c) snprintf(credits, sizeof credits, "%d", c->credits);

    fputs("<tr><td>", f);
    write_year_select(f, "year", i, year);
    fputs("</td><td>", f);
    write_term_select(f, "term", i, c ? c->term : 0);
    fprintf(f,
        "</td><td><input type='text' name='name_%d' value='%s' aria-label='Course name'></td>"
        "<td><input type='text' name='instructor_%d' value='%s' aria-label='Instructor'></td>"
        "<td><input type='number' name='credits_%d' min='0' max='12' value='%s' "
        "aria-label='Credits'></td>"
        "<td><select name='spec_%d' aria-label='Specialization'>"
        "<option value='All'>All</option>",
        i, c ? esc(c->name) : "", i, c ? esc(c->instructor) : "", i, credits, i);
    for (int k = 0; k < spec_count; k++) {
        fprintf(f, "<option value='%s'%s>%s</option>", esc(specializations[k]),
                (c && c->spec == k + 1) ? " selected" : "", esc(specializations[k]));
    }
    fprintf(f, "</select></td><td><input type='checkbox' name='delete_%d' "
               "aria-label='Delete this row'></td></tr>", i);
}

static void write_courses_editor(FILE *f) {
    int rows = 0;

    fputs("<section class='student wide' id='manage-courses'><h2>Courses</h2>"
          "<p class='sub'>Change a row, tick Delete to remove it, or fill a blank row to add "
          "a course. Renaming a course does not rename it in grades, schedules or "
          "registrations.</p><form method='post' action='/admin/courses'>"
          "<div class='table-wrap'><table class='edit-table'><thead><tr><th scope='col'>Year</th>"
          "<th scope='col'>Term</th><th scope='col'>Course</th><th scope='col'>Instructor</th><th scope='col'>Credits</th>"
          "<th scope='col'>Specialization</th><th scope='col'>Delete</th></tr></thead><tbody>", f);
    for (int yr = 1; yr <= NUM_YEARS; yr++) {
        for (int i = 0; i < years[yr - 1].count; i++) {
            write_course_row(f, rows++, yr, &years[yr - 1].courses[i]);
        }
    }
    for (int b = 0; b < 3; b++) write_course_row(f, rows++, 1, NULL);

    fprintf(f, "</tbody></table></div><input type='hidden' name='rows' value='%d'>"
               "<button type='submit'>Save courses</button></form></section>", rows);
}

static void write_slot_row(FILE *f, int i, const Slot *sl) {
    fputs("<tr><td>", f);
    write_year_select(f, "year", i, sl ? sl->year : 1);
    fputs("</td><td>", f);
    write_term_select(f, "term", i, sl ? sl->term : 0);
    fprintf(f,
        "</td><td><input type='text' name='course_%d' value='%s' aria-label='Course'></td>"
        "<td><input type='text' name='days_%d' value='%s' aria-label='Days'></td>"
        "<td><input type='text' name='time_%d' value='%s' aria-label='Time'></td>"
        "<td><input type='text' name='room_%d' value='%s' aria-label='Room'></td>"
        "<td><input type='checkbox' name='delete_%d' aria-label='Delete this row'></td></tr>",
        i, sl ? esc(sl->course) : "", i, sl ? esc(sl->days) : "",
        i, sl ? esc(sl->time) : "", i, sl ? esc(sl->room) : "", i);
}

static void write_schedule_editor(FILE *f) {
    int rows = 0;

    fputs("<section class='student wide' id='manage-schedule'><h2>Schedule</h2>"
          "<p class='sub'>Days use Sat, Sun, Mon, Tue, Wed, Thu, Fri (for example Sun, Tue). "
          "Time is written 09:00-10:30. The course name must match the course list "
          "exactly.</p><form method='post' action='/admin/schedule'>"
          "<div class='table-wrap'><table class='edit-table'><thead><tr><th scope='col'>Year</th>"
          "<th scope='col'>Term</th><th scope='col'>Course</th><th scope='col'>Days</th><th scope='col'>Time</th><th scope='col'>Room</th>"
          "<th scope='col'>Delete</th></tr></thead><tbody>", f);
    for (int i = 0; i < slot_count; i++) write_slot_row(f, rows++, &schedule[i]);
    for (int b = 0; b < 3; b++) write_slot_row(f, rows++, NULL);

    fprintf(f, "</tbody></table></div><input type='hidden' name='rows' value='%d'>"
               "<button type='submit'>Save schedule</button></form></section>", rows);
}

static void write_professor_row(FILE *f, int i, const Professor *p) {
    char id[16] = "";
    if (p) snprintf(id, sizeof id, "%d", p->id);

    fprintf(f,
        "<tr><td><input type='number' name='id_%d' min='1' value='%s' aria-label='ID'></td>"
        "<td><input type='text' name='name_%d' value='%s' aria-label='Name'></td>"
        "<td><input type='checkbox' name='delete_%d' aria-label='Delete this row'></td></tr>",
        i, id, i, p ? esc(p->name) : "", i);
}

static void write_professors_editor(FILE *f) {
    int rows = 0;

    fputs("<section class='student wide' id='manage-professors'><h2>Professors</h2>"
          "<p class='sub'>The name must match the instructor name in the course list "
          "exactly.</p><form method='post' action='/admin/professors'>"
          "<div class='table-wrap'><table class='edit-table'><thead><tr><th scope='col'>ID</th>"
          "<th scope='col'>Name</th><th scope='col'>Delete</th></tr></thead><tbody>", f);
    for (int i = 0; i < professor_count; i++) write_professor_row(f, rows++, &professors[i]);
    for (int b = 0; b < 2; b++) write_professor_row(f, rows++, NULL);

    fprintf(f, "</tbody></table></div><input type='hidden' name='rows' value='%d'>"
               "<button type='submit'>Save professors</button></form></section>", rows);
}

static void write_settings_editor(FILE *f) {
    fprintf(f,
        "<section class='student' id='manage-settings'><h2>Settings</h2>"
        "<form method='post' action='/admin/settings'>"
        "<label class='field'>Credits required to graduate"
        "<input type='number' name='required_credits' min='0' value='%d'></label>"
        "<label class='field'>Maximum credits per term (0 means no limit)"
        "<input type='number' name='max_credits' min='0' value='%d'></label>"
        "<label class='field'>Default language (students can switch on their own page)"
        "<select name='language'>"
        "<option value='en'%s>English</option>"
        "<option value='ar'%s>العربية</option></select></label>"
        "<button type='submit'>Save settings</button></form></section>",
        required_credits, max_credits,
        (strcmp(default_lang, "ar") == 0) ? "" : " selected",
        (strcmp(default_lang, "ar") == 0) ? " selected" : "");}

static void write_prereq_row(FILE *f, int i, const Prereq *p) {
    fprintf(f,
        "<tr><td><input type='text' name='course_%d' value='%s' aria-label='Course'></td>"
        "<td><input type='text' name='requires_%d' value='%s' aria-label='Requires'></td>"
        "<td><input type='checkbox' name='delete_%d' aria-label='Delete this row'></td></tr>",
        i, p ? esc(years[p->year - 1].courses[p->course].name) : "",
        i, p ? esc(years[p->req_year - 1].courses[p->req_course].name) : "", i);
}

static void write_prereq_editor(FILE *f) {
    int rows = 0;

    fputs("<section class='student wide' id='manage-prereqs'><h2>Prerequisites</h2>"
          "<p class='sub'>A student can register for the first course only after passing, "
          "or while taking, the second one. Names must match the course list "
          "exactly.</p><form method='post' action='/admin/prerequisites'>"
          "<div class='table-wrap'><table class='edit-table'><thead><tr><th scope='col'>Course</th>"
          "<th scope='col'>Requires</th><th scope='col'>Delete</th></tr></thead><tbody>", f);
    for (int i = 0; i < prereq_count; i++) write_prereq_row(f, rows++, &prereqs[i]);
    for (int b = 0; b < 3; b++) write_prereq_row(f, rows++, NULL);

    fprintf(f, "</tbody></table></div><input type='hidden' name='rows' value='%d'>"
               "<button type='submit'>Save prerequisites</button></form></section>", rows);
}

static void write_rollover_section(FILE *f) {
    fputs("<section class='student' id='end-of-term'><h2>End of term</h2>"
          "<p class='sub'>Moves every student forward one term (Summer leads to the next "
          "year's Fall) and turns registration off. Students who finish Year 4 Summer "
          "graduate and are moved to the alumni list. Grades of the finished term become "
          "visible to students.</p>"
          "<form method='post' action='/admin/rollover'>"
          "<label class='choice'><input type='checkbox' name='confirm' value='yes' required>"
          "I understand this cannot be undone from this page.</label>"
          "<button type='submit'>End the term</button></form></section>", f);
}

/* ---------- Students to watch ---------- */

typedef struct {
    int index;
    double gpa;
} Ranked;

static int by_gpa(const void *a, const void *b) {
    double x = ((const Ranked *)a)->gpa;
    double y = ((const Ranked *)b)->gpa;
    return (x > y) - (x < y);
}

static const char WATCH_SCRIPT[] =
    "<script>"
    "(function(){"
      "var limit=document.getElementById('watch-limit');"
      "var rows=document.querySelectorAll('#watch-body tr');"
      "var empty=document.getElementById('watch-empty');"
      "function update(){"
        "var max=parseFloat(limit.value);"
        "var shown=0;"
        "rows.forEach(function(r){"
          "var low=parseFloat(r.getAttribute('data-gpa'))<max;"
          "r.hidden=!low;"
          "if(low){shown++;}"
        "});"
        "empty.hidden=shown>0;"
      "}"
      "limit.addEventListener('input',update);"
      "update();"
    "})();"
    "</script>";

static void write_watch_list(FILE *f) {
    static Ranked ranked[MAX_STUDENTS];
    int n = 0;

    for (int i = 0; i < student_count; i++) {
        int credits = 0;
        double gpa = cumulative_gpa(&students[i], &credits);
        if (credits == 0) continue;               /* no finished term yet */
        ranked[n].index = i;
        ranked[n].gpa = gpa;
        n++;
    }
    qsort(ranked, (size_t)n, sizeof ranked[0], by_gpa);

    fputs("<section class='student wide' id='watch'><h2>Students to watch</h2>"
          "<p class='sub'>Lists students whose cumulative GPA is below the number you "
          "enter, lowest first. Open a student to send an alert.</p>"
          "<label class='field'>Show students below GPA"
          "<input type='number' id='watch-limit' min='0' max='4' step='0.1' value='2.0'>"
          "</label><div class='table-wrap'><table><thead><tr><th scope='col'>Student</th><th scope='col'>Year</th>"
          "<th scope='col'>GPA</th><th scope='col'></th></tr></thead><tbody id='watch-body'>", f);
    for (int k = 0; k < n; k++) {
        const Student *s = &students[ranked[k].index];
        fprintf(f, "<tr data-gpa='%.2f'><td>%s</td><td>%d</td><td>%.2f</td>"
                   "<td><a href='#student-%d'>Open to send an alert</a></td></tr>",
                ranked[k].gpa, esc(s->name), s->year, ranked[k].gpa, s->id);
    }
    fputs("</tbody></table></div>"
          "<p class='note' id='watch-empty' hidden>No students are below that GPA.</p>", f);
    fputs(WATCH_SCRIPT, f);
    fputs("</section>", f);
}

static void write_admin_page(FILE *f, const NavItem *nav, char ids[][16], int n) {
    write_head_open(f, "Admin - Student Dashboard");
    fputs(
        ".student{display:none;min-height:0}"
        ".student:target{display:block}"
        ".hint{min-height:0}"
        "main:has(.student:target) .hint{display:none}"
        "form{max-width:520px;margin-top:16px}"
        ".field{display:block;margin-bottom:16px;font-weight:600}"
        ".field input,.field select{display:block;width:100%;margin-top:6px;"
        "padding:9px 10px;border:1px solid #9aa59e;border-radius:2px;"
        "background:#fff;font:inherit;font-weight:400}"
        ".sidebar a[hidden]{display:none}"
        ".search{padding:0 24px 16px}"
        ".search input{width:100%;padding:9px 10px;border:1px solid #4a6b5d;"
        "border-radius:2px;background:#0f261e;color:#fff;font:inherit}"
        ".search input::placeholder{color:#9fb8ab}"
        ".search-count{margin:6px 0 0;font-size:.85rem;color:var(--green-text)}"
        "button[type=submit]{background:var(--green);color:#fff;border:0;"
        "border-radius:2px;padding:10px 20px;font:inherit;cursor:pointer}"
        ".grade-row{display:flex;gap:12px;margin:0 0 12px;padding:8px 12px 12px;"
        "border:1px solid var(--rule)}"
        ".grade-row legend{font-weight:600;padding:0 6px}"
        ".grade-row label{flex:1;font-size:.9rem;color:var(--muted)}"
        ".grade-row input{display:block;width:100%;margin-top:4px;padding:7px 8px;"
        "border:1px solid #9aa59e;border-radius:2px;font:inherit}"
        "button[type=submit]:hover{background:#0f261e}"
        ".field textarea{display:block;width:100%;margin-top:6px;padding:9px 10px;"
        "border:1px solid #9aa59e;border-radius:2px;background:#fff;font:inherit;"
        "font-weight:400;resize:vertical}"
        ".wide{max-width:1100px}"
        ".wide form{max-width:none}"
        ".edit-table td{padding:6px 8px 6px 0}"
        ".edit-table input[type=text],.edit-table input[type=number],.edit-table select{"
        "width:100%;min-width:80px;padding:6px 8px;border:1px solid #9aa59e;"
        "border-radius:2px;background:#fff;font:inherit}"
        ".search input:focus-visible{outline-color:#fff}"
        "[dir=rtl] .edit-table td{padding:6px 0 6px 8px}", f);

    /* Highlight the chosen student's link in the sidebar */
    for (int i = 0; i < n; i++) {
        fprintf(f,
            "body:has(#%s:target) .sidebar a[href='#%s']"
            "{color:#fff;font-weight:600;border-left-color:var(--mark);border-right-color:var(--mark)}",
            ids[i], ids[i]);
    }

        static const char *const manage_ids[] = {
        "registration", "manage-courses", "manage-schedule", "manage-professors",
        "manage-settings", "watch", "end-of-term", "manage-prereqs"
    };
    for (size_t k = 0; k < COUNT(manage_ids); k++) {
        fprintf(f, "body:has(#%s:target) .sidebar a[href='#%s']"
                   "{color:#fff;font-weight:600;border-left-color:var(--mark);border-right-color:var(--mark)}",
                manage_ids[k], manage_ids[k]);
    }
    write_head_close(f);

    write_body_start_with(f, "Admin", SEARCH_BOX, nav, n);
    fputs("<section class='hint' id='choose'><h2>Choose a student</h2>"
          "<p>Pick a student from the side panel to edit their record.</p></section>", f);
    write_registration_toggle(f);
    write_courses_editor(f);
    write_schedule_editor(f);
    write_professors_editor(f);
    write_prereq_editor(f);
    write_settings_editor(f);
    write_watch_list(f);
    write_rollover_section(f);
    for (int i = 0; i < n; i++) {
        
    write_student_form(f, &students[i]);
    }
    fputs(SEARCH_SCRIPT, f);
    write_body_end(f, 0);
}

int main(void) {
    if (!load_data()) return 1;

    NavItem nav[MAX_STUDENTS];
    char ids[MAX_STUDENTS][16];
    int n = (student_count < MAX_STUDENTS) ? student_count : MAX_STUDENTS;

    for (int i = 0; i < n; i++) {
        snprintf(ids[i], sizeof ids[i], "student-%d", students[i].id);
        nav[i].id = ids[i];
        nav[i].title = students[i].name;
    }

    for (int lang = 0; lang < 2; lang++) {
        char filename[80];
        set_language(lang == 0 ? "en" : "ar");
        set_current_page("admin", -1);
        page_name(filename, sizeof filename, "admin", -1);

        FILE *f = fopen(filename, "w");
        if (f == NULL) {
            perror(filename);
            return 1;
        }
        write_admin_page(f, nav, ids, n);
        fclose(f);
        translate_page(filename);
        printf("Wrote %s\n", filename);
    }
    set_language("en");
    return 0;
}



























    