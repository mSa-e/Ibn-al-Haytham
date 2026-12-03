#define ESC_SIZE 1024

#include "common.h"
#include <string.h>

static const char SHARED_CSS[] =
    ":root{--w:250px;--ink:#1d2622;--bg:#f5f6f3;--rule:#d5d9d2;--muted:#5f6a64;"
    "--green:#17372c;--green-text:#cfe0d6;--brick:#a8432d;--mark:#e0836b}"
    "*{box-sizing:border-box}"
    "html{scroll-behavior:smooth}"
    "body{margin:0;background:var(--bg);color:var(--ink);"
    "font:16px/1.55 'Segoe UI',system-ui,-apple-system,Roboto,sans-serif}"
    "#collapse{position:fixed;top:12px;left:12px;width:1px;height:1px;opacity:0;z-index:31}"
    "#collapse:focus-visible ~ .toggle{box-shadow:0 0 0 2px #fff,0 0 0 5px var(--ink)}"

    ".toggle{position:fixed;top:12px;left:12px;z-index:30;padding:7px 14px;"
    "background:var(--bg);color:var(--ink);border:1px solid var(--ink);"
    "border-radius:2px;font-size:.9rem;cursor:pointer}"
    ".toggle::after{content:'Hide menu'}"
    "#collapse:checked ~ .toggle::after{content:'Menu'}"

    ".sidebar{position:fixed;top:0;left:0;bottom:0;width:var(--w);"
    "background:var(--green);padding:72px 0 24px;overflow-y:auto;"
    "transition:transform .25s}"
    ".sidebar h1{margin:0 24px 28px;color:#fff;"
    "font:400 1.35rem/1.2 Georgia,'Times New Roman',serif}"
    ".sidebar a{display:block;padding:9px 24px;color:var(--green-text);"
    "text-decoration:none;border-left:3px solid transparent}"
    ".sidebar a:hover{color:#fff;text-decoration:underline}"
    ".sidebar a:focus-visible{outline:2px solid #fff;outline-offset:-2px}"
    ".sidebar a.active{color:#fff;font-weight:600;border-left-color:var(--mark)}"
    ".sidebar .logout{margin-top:20px;border-top:1px solid #31574a}"
    ".sidebar .lang{margin-top:12px}"
    "main{margin-left:var(--w);padding:64px 48px 48px;transition:margin-left .25s}"
    "#collapse:checked ~ .sidebar{transform:translateX(-100%)}"
    "#collapse:checked ~ main{margin-left:0}"

    "section{max-width:820px;min-height:70vh;scroll-margin-top:24px;padding-bottom:40px}"
    "section+section{border-top:1px solid var(--rule);padding-top:36px}"
    "h2{margin:0 0 6px;font:400 2rem/1.15 Georgia,'Times New Roman',serif}"
    "h3{margin:24px 0 8px;font:600 1rem/1.3 'Segoe UI',system-ui,sans-serif}"
    ".sub{margin:0 0 24px;color:var(--muted)}"
    ".note{margin-top:14px;color:var(--muted)}"

    ".facts{display:flex;flex-wrap:wrap;margin:0;padding:0}"
    ".facts div{padding-right:32px;margin-right:32px;border-right:1px solid var(--rule)}"
    ".facts div:last-child{border-right:0;margin-right:0}"
    ".facts dt{color:var(--muted);font-size:.9rem}"
    ".facts dd{margin:0;font:400 2.4rem/1.2 Georgia,'Times New Roman',serif}"

    ".table-wrap{overflow-x:auto;margin-top:8px}"
    "table{width:100%;border-collapse:collapse;font-variant-numeric:tabular-nums}"
    "th{text-align:left;font-weight:600;color:var(--muted);font-size:.9rem;"
    "padding:8px 16px 8px 0;border-bottom:2px solid var(--ink)}"
    "td{padding:11px 16px 11px 0;border-bottom:1px solid var(--rule)}"
    ".fail{color:var(--brick);font-weight:600}"

    "#schedule,#grades{position:relative}"
    ".gpick-label{margin:14px 0 4px;color:var(--muted);font-size:.9rem}"
    ".vs-radio{position:absolute;opacity:0;width:1px;height:1px}"
    ".vs-label{display:inline-block;margin:6px -1px 8px 0;padding:6px 16px;"
    "border:1px solid var(--ink);font-size:.9rem;cursor:pointer}"
    ".vs-radio:checked + .vs-label{background:var(--ink);color:var(--bg)}"
    ".vs-radio:focus-visible + .vs-label{outline:2px solid var(--ink);outline-offset:2px}"
    ".view-week{display:none}"
    "#view-week:checked ~ .view-list{display:none}"
    "#view-week:checked ~ .view-week{display:block}"

    ".week-wrap{overflow-x:auto;margin-top:8px}"
    ".week{display:grid;grid-template-columns:52px repeat(7,minmax(104px,1fr));"
    "min-width:780px}"
    ".wk-corner{border-bottom:2px solid var(--ink)}"
    ".wk-day{padding:8px 6px;border-bottom:2px solid var(--ink);color:var(--muted);"
    "font-size:.9rem;font-weight:600}"
    ".wk-hours{position:relative}"
    ".wk-hours span{position:absolute;right:8px;margin-top:2px;"
    "font-size:.78rem;color:var(--muted)}"
    ".wk-col{position:relative;border-left:1px solid var(--rule);"
    "background:repeating-linear-gradient(to bottom,transparent 0,transparent 63px,"
    "var(--rule) 63px,var(--rule) 64px)}"
    ".wk-block{position:absolute;left:3px;right:3px;padding:4px 6px;overflow:hidden;"
    "background:#dfe9e2;border-left:3px solid var(--green);"
    "font-size:.8rem;line-height:1.3}"
    ".wk-block b{display:block}"
    ".wk-block span{display:block;color:var(--muted)}"
    "form button[type=submit]{background:var(--green);color:#fff;border:0;"
    "border-radius:2px;padding:10px 20px;font:inherit;cursor:pointer;margin-top:12px}"
    "form button[type=submit]:hover{background:#0f261e}"
    ".choice{display:block;margin:8px 0}"
    ".choice input,td input[type=checkbox]{margin-right:8px}"

    ".alerts li.alert-read{border-left-color:var(--muted)}"
    ".alerts li.alert-resolved{border-left-color:var(--rule);color:var(--muted)}"
    ".alerts .tag{margin-left:10px;font-size:.8rem;text-transform:capitalize;color:var(--muted)}"
    ".alerts li.alert-new .tag{color:var(--brick);font-weight:600}"
    ".alerts form{margin-top:6px}"
    ".alerts form button[type=submit]{padding:5px 12px;font-size:.85rem;margin-top:0}"
    ".warn{min-height:1.5em;color:var(--brick);font-weight:600}"
    ".skip{position:absolute;left:-9999px;top:8px;z-index:40;padding:8px 14px;"
    "background:var(--bg);color:var(--ink);border:1px solid var(--ink)}"
    ".skip:focus{left:150px}"
    "a:focus-visible,button:focus-visible,input:focus-visible,select:focus-visible,"
    "textarea:focus-visible{outline:2px solid var(--ink);outline-offset:2px}"
        "[lang=ar] .toggle::after{content:'إخفاء القائمة'}"
    "[lang=ar] #collapse:checked ~ .toggle::after{content:'القائمة'}"
    "[lang=ar] h2,[lang=ar] .sidebar h1,[lang=ar] .facts dd{"
    "font-family:'Segoe UI',Tahoma,system-ui,sans-serif;font-weight:600}"

    "[dir=rtl] .sidebar{left:auto;right:0}"
    "[dir=rtl] main{margin-left:0;margin-right:var(--w)}"
    "[dir=rtl] #collapse:checked ~ .sidebar{transform:translateX(100%)}"
    "[dir=rtl] #collapse:checked ~ main{margin-right:0}"
    "[dir=rtl] .toggle,[dir=rtl] #collapse{left:auto;right:12px}"
    "[dir=rtl] .sidebar a{border-left:0;border-right:3px solid transparent}"
    "[dir=rtl] .sidebar a.active{border-right-color:var(--mark)}"
    "[dir=rtl] th{text-align:right;padding:8px 0 8px 16px}"
    "[dir=rtl] td{padding:11px 0 11px 16px}"
    "[dir=rtl] .facts div{padding:0 0 0 32px;margin:0 0 0 32px;border-right:0;"
    "border-left:1px solid var(--rule)}"
    "[dir=rtl] .facts div:last-child{border-left:0;margin-left:0}"
    "[dir=rtl] .alerts li{padding-left:0;padding-right:14px;border-left:0;"
    "border-right:3px solid var(--brick)}"
    "[dir=rtl] .alerts li.alert-read{border-right-color:var(--muted)}"
    "[dir=rtl] .alerts li.alert-resolved{border-right-color:var(--rule)}"
    "[dir=rtl] .alerts .date,[dir=rtl] .alerts .tag{margin-left:0;margin-right:12px}"
    "[dir=rtl] .wk-col{border-left:0;border-right:1px solid var(--rule)}"
    "[dir=rtl] .wk-block{border-left:0;border-right:3px solid var(--green)}"
    "[dir=rtl] .wk-hours span{right:auto;left:8px}"
    "[dir=rtl] .vs-label{margin:6px 0 8px -1px}"
    "[dir=rtl] .choice input,[dir=rtl] td input[type=checkbox]{margin-right:0;margin-left:8px}"
    "[dir=rtl] .skip{left:auto;right:-9999px}"
    "[dir=rtl] .skip:focus{left:auto;right:150px}"

    "@media (max-width:760px){"
    ".sidebar{transform:translateX(-100%)}"
    "#collapse:checked ~ .sidebar{transform:none}"
    "main,#collapse:checked ~ main{margin-left:0;padding:64px 20px 32px}"
    ".toggle::after{content:'Menu'}"
    "#collapse:checked ~ .toggle::after{content:'Hide menu'}"
    "[dir=rtl] .sidebar{transform:translateX(100%)}"
    "[dir=rtl] #collapse:checked ~ .sidebar{transform:none}"
    "[dir=rtl] main,[dir=rtl] #collapse:checked ~ main{margin-right:0;padding:64px 20px 32px}"
    "[lang=ar] .toggle::after{content:'القائمة'}"
    "[lang=ar] #collapse:checked ~ .toggle::after{content:'إخفاء القائمة'}"
    ".facts div{padding-right:20px;margin-right:20px}}"
    "@media (prefers-reduced-motion:reduce){"
    "html{scroll-behavior:auto}.sidebar,main{transition:none}}";

static const char SCROLL_SCRIPT[] =
    "<script>"
    "var links=document.querySelectorAll('.sidebar nav a');"
    "var secs=document.querySelectorAll('main section');"
    "function highlight(){"
      "var current=secs[0].id;"
      "secs.forEach(function(s){"
        "if(s.getBoundingClientRect().top<=120){current=s.id;}"
      "});"
      "if(window.innerHeight+window.scrollY>=document.body.scrollHeight-2){"
        "current=secs[secs.length-1].id;"
      "}"
    "links.forEach(function(l){"
        "var on=l.getAttribute('href')==='#'+current;"
        "l.classList.toggle('active',on);"
        "if(on){l.setAttribute('aria-current','true');}else{l.removeAttribute('aria-current');}"
      "});"
    "}"
    "window.addEventListener('scroll',highlight);"
    "highlight();"
    "</script>";



    static char current_kind[24] = "";
static int current_id = -1;

void set_language(const char *lang) {
    snprintf(ui_lang, sizeof ui_lang, "%s", lang);
}

void set_current_page(const char *kind, int id) {
    snprintf(current_kind, sizeof current_kind, "%s", kind);
    current_id = id;
}

/* student-5.html or student-5-ar.html; with id -1: login.html or login-ar.html */
void page_name_for(char *out, size_t size, const char *kind, int id, int arabic) {
    const char *suffix = arabic ? "-ar" : "";
    if (id >= 0) snprintf(out, size, "%s-%d%s.html", kind, id, suffix);
    else         snprintf(out, size, "%s%s.html", kind, suffix);
}

void page_name(char *out, size_t size, const char *kind, int id) {
    page_name_for(out, size, kind, id, is_arabic());
}

/* A link to the same page in the other language */
void write_lang_link(FILE *f, const char *css_class) {
    char other[80];
    page_name_for(other, sizeof other, current_kind, current_id, !is_arabic());
    fprintf(f, "<a class='%s' href='%s' lang='%s'>%s</a>", css_class, other,
            is_arabic() ? "en" : "ar", is_arabic() ? "English" : "العربية");
}

const char *esc(const char *text) {
    static char bufs[8][ESC_SIZE];
    static int next = 0;
    char *out = bufs[next];
    next = (next + 1) % 8;

    size_t n = 0;
    for (; *text != '\0'; text++) {
        const char *rep = NULL;
        switch (*text) {
            case '&':  rep = "&amp;";  break;
            case '<':  rep = "&lt;";   break;
            case '>':  rep = "&gt;";   break;
            case '"':  rep = "&quot;"; break;
            case '\'': rep = "&#39;";  break;
            default:   break;
        }
        if (rep != NULL) {
            size_t len = strlen(rep);
            if (n + len >= ESC_SIZE) break;
            memcpy(out + n, rep, len);
            n += len;
        } else {
            if (n + 1 >= ESC_SIZE) break;
            out[n++] = *text;
        }
    }
    out[n] = '\0';
    return out;
}

void write_head_open(FILE *f, const char *title) {
    fprintf(f,
        "<!DOCTYPE html><html lang='%s' dir='%s'><head><meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<title>%s</title><style>",
        ui_lang, is_arabic() ? "rtl" : "ltr", title);
    fputs(SHARED_CSS, f);
}

void write_head_close(FILE *f) {
    fputs("</style></head>", f);
}

void write_head(FILE *f, const char *title) {
    write_head_open(f, title);
    write_head_close(f);
}

void write_body_start_with(FILE *f, const char *heading, const char *extra_html,
                           const NavItem *nav, int count) {
    fputs("<body><a class='skip' href='#main'>Skip to content</a>"
          "<input type='checkbox' id='collapse' aria-label='Show or hide the menu'>"
          "<label for='collapse' class='toggle'></label>"
          "<aside class='sidebar' aria-label='Menu'>", f);
    fprintf(f, "<h1>%s</h1>%s<nav aria-label='Sections'>", heading, extra_html);
    for (int i = 0; i < count; i++) {
        fprintf(f, "<a href='#%s'>%s</a>", nav[i].id, esc(nav[i].title));
    }
        fputs("</nav>", f);
    write_lang_link(f, "lang");

    char login[40];
    page_name(login, sizeof login, "login", -1);
    fprintf(f, "<a class='logout' href='%s'>Log out</a></aside><main id='main'>", login);
}

void write_body_start(FILE *f, const char *heading, const NavItem *nav, int count) {
    write_body_start_with(f, heading, "", nav, count);
}

void write_topbar(FILE *f, int current_year) {
        fputs("<header class='topbar'>", f);
    if (current_year > 0) {
        fputs("<nav class='years'>", f);
        for (int y = 1; y <= NUM_YEARS; y++) {
            fprintf(f, "<a href='year%d.html'%s>Year %d</a>",
                    y, (y == current_year) ? " class='current'" : "", y);
        }
        fputs("</nav>", f);
    }
    fputs("</header>", f);
}

void write_body_end(FILE *f, int with_scroll_highlight) {
    fputs("</main>", f);
    if (with_scroll_highlight) fputs(SCROLL_SCRIPT, f);
    fputs("</body></html>", f);
}

/* First-year students in the Fall term have just started, so they have no grades yet */
int has_grades(const Student *s) {
    return !(s->year == 1 && s->term == TERM_FALL);
}

#define COMPONENTS 4     /* 0 = summary, 1 = quizzes, 2 = midterms, 3 = final */

static const char *const comp_names[COMPONENTS] = { "Summary", "Quizzes", "Midterms", "Final" };
static const double comp_weight[COMPONENTS] = { 0.0, W_QUIZ, W_MID, W_FINAL };

static int term_index(int year, int term) {
    return (year - 1) * NUM_TERMS + term;
}

/* True if that year and term are already finished for this student */
int term_is_past(const Student *s, int year, int term) {
    return term_index(year, term) < term_index(s->year, s->term);
}

static const Grade *find_grade(int student_id, int year, int course) {
    for (int i = 0; i < grade_count; i++) {
        if (grades[i].student == student_id && grades[i].year == year
            && grades[i].course == course) {
            return &grades[i];
        }
    }
    return NULL;
}

static int course_allowed(const Student *s, const Course *c) {
    return c->spec == 0 || c->spec == s->spec;
}

/* Does this student take this course? A registration for that term decides;
   without one, the student takes the common courses plus their specialization's. */
int student_takes(const Student *s, int year, int course) {
    const Course *c = &years[year - 1].courses[course];
    int registered_any = 0;

    for (int i = 0; i < registration_count; i++) {
        const Registration *r = &registrations[i];
        if (r->student != s->id || r->year != year || r->term != c->term) continue;
        registered_any = 1;
        if (r->course == course) return 1;
    }
    if (registered_any) return 0;

    return course_allowed(s, c);
}

const Grade *grade_record(int student_id, int year, int course) {
    return find_grade(student_id, year, course);
}

/* comp: 1 = quizzes, 2 = midterm, 3 = final. Unfinished terms always give zero. */
double grade_component(const Student *s, int year, int course, int comp) {
    int term = years[year - 1].courses[course].term;
    if (!term_is_past(s, year, term)) return 0.0;

    const Grade *g = find_grade(s->id, year, course);
    if (g == NULL) return 0.0;
    return (comp == 1) ? g->quiz : (comp == 2) ? g->mid : g->final;
}

static double course_gpa(const Student *s, int year, int course) {
    return W_QUIZ  * grade_component(s, year, course, 1)
         + W_MID   * grade_component(s, year, course, 2)
         + W_FINAL * grade_component(s, year, course, 3);
}

/* Credit-weighted GPA over every finished term */
double cumulative_gpa(const Student *s, int *credits_out) {
    double points = 0;
    int credits = 0;

    for (int yr = 1; yr <= s->year; yr++) {
        const YearInfo *y = &years[yr - 1];
        for (int i = 0; i < y->count; i++) {
            if (!term_is_past(s, yr, y->courses[i].term)) continue;
            if (!student_takes(s, yr, i)) continue;
            points += course_gpa(s, yr, i) * y->courses[i].credits;
            credits += y->courses[i].credits;
        }
    }
    *credits_out = credits;
    return (credits > 0) ? points / credits : 0.0;
}

void write_overview(FILE *f, const Student *s) {
    const YearInfo *y = &years[s->year - 1];
    int count = 0, total = 0, graded = 0;
    char gpa_text[16];

    for (int i = 0; i < y->count; i++) {
        if (!student_takes(s, s->year, i)) continue;
        count++;
        total += y->courses[i].credits;
    }

    double gpa = cumulative_gpa(s, &graded);
    if (graded > 0) snprintf(gpa_text, sizeof gpa_text, "%.2f", gpa);
    else            snprintf(gpa_text, sizeof gpa_text, "&mdash;");
    char tname[80];
    page_name(tname, sizeof tname, "transcript", s->id);
    fprintf(f,
        "<section id='overview'><h2>Welcome, %s</h2><p class='sub'>%s, %s term</p>"
        "<dl class='facts'>"
        "<div><dt>Cumulative GPA (out of 4.0)</dt><dd>%s</dd></div>"
        "<div><dt>Courses this year</dt><dd>%d</dd></div>"
        "<div><dt>Credits this year</dt><dd>%d</dd></div>"
        "</dl><p class='note'><a href='%s'>Printable transcript</a></p></section>",
        esc(s->name), esc(y->label), term_names[s->term], gpa_text, count, total, tname);
}

static int term_has_courses(const Student *s, int year, int term) {
    const YearInfo *y = &years[year - 1];
    for (int i = 0; i < y->count; i++) {
        if (y->courses[i].term == term && student_takes(s, year, i)) return 1;
    }
    return 0;
}

void write_courses(FILE *f, const Student *s) {
    const YearInfo *y = &years[s->year - 1];

    fputs("<section id='courses'><h2>Courses</h2>", f);
    for (int t = 0; t < NUM_TERMS; t++) {
        if (!term_has_courses(s, s->year, t)) continue;

        fprintf(f, "<h3>%s term</h3><div class='table-wrap'><table>"
                   "<thead><tr><th scope='col'>Course</th><th scope='col'>Instructor</th><th scope='col'>Credits</th></tr></thead>"
                   "<tbody>", term_names[t]);
        for (int i = 0; i < y->count; i++) {
            if (y->courses[i].term != t || !student_takes(s, s->year, i)) continue;
            fprintf(f, "<tr><td>%s</td><td>%s</td><td>%d</td></tr>",
                    esc(y->courses[i].name), esc(y->courses[i].instructor),
                    y->courses[i].credits);
        }
        fputs("</tbody></table></div>", f);
    }
    fputs("</section>", f);
}

static const char *const week_days[7] = { "Sat", "Sun", "Mon", "Tue", "Wed", "Thu", "Fri" };

#define HOUR_PX 64      /* must match the 64px in the .wk-col CSS */

/* Reads "09:00-10:30" into minutes since midnight. Returns 1 if valid. */
static int parse_range(const char *text, int *start, int *end) {
    int h1, m1, h2, m2;
    if (sscanf(text, "%d:%d-%d:%d", &h1, &m1, &h2, &m2) != 4) return 0;
    *start = h1 * 60 + m1;
    *end = h2 * 60 + m2;
    return *end > *start;
}
static int slot_for_student(const Student *s, const Slot *sl) {
    if (sl->year != s->year || sl->term != s->term) return 0;
    int c = find_course(sl->year, sl->course);
    return c >= 0 && student_takes(s, sl->year, c);
}

/* Draws one term's week grid for the given slots. Returns 0 if there is nothing to draw. */
int write_week_grid(FILE *f, int term, const Slot *const slots[], int count) {
    int first = 24 * 60, last = 0, valid = 0;

    for (int i = 0; i < count; i++) {
        int a, b;
        if (!parse_range(slots[i]->time, &a, &b)) continue;
        if (a < first) first = a;
        if (b > last) last = b;
        valid++;
    }
    if (valid == 0) return 0;

    int start_hour = first / 60;
    int end_hour = (last + 59) / 60;
    int height = (end_hour - start_hour) * HOUR_PX;

    fprintf(f, "<h3>%s term</h3><div class='week-wrap'><div class='week'>",
            term_names[term]);

    fputs("<div class='wk-corner'></div>", f);
    for (int d = 0; d < 7; d++) {
        fprintf(f, "<div class='wk-day'>%s</div>", week_days[d]);
    }

    fprintf(f, "<div class='wk-hours' style='height:%dpx'>", height);
    for (int h = start_hour; h < end_hour; h++) {
        fprintf(f, "<span style='top:%dpx'>%02d:00</span>",
                (h - start_hour) * HOUR_PX, h);
    }
    fputs("</div>", f);

    for (int d = 0; d < 7; d++) {
        fprintf(f, "<div class='wk-col' style='height:%dpx'>", height);
        for (int i = 0; i < count; i++) {
            int a, b;
            if (strstr(slots[i]->days, week_days[d]) == NULL) continue;
            if (!parse_range(slots[i]->time, &a, &b)) continue;

            int top = (a - start_hour * 60) * HOUR_PX / 60;
            int block_h = (b - a) * HOUR_PX / 60;
            fprintf(f,
                "<div class='wk-block' style='top:%dpx;height:%dpx'>"
                "<b>%s</b><span>%s</span><span>%s</span></div>",
                top, block_h, esc(slots[i]->course),
                esc(slots[i]->time), esc(slots[i]->room));
        }
        fputs("</div>", f);
    }
    fputs("</div></div>", f);
    return 1;
}

/* The student's own classes for the given term */
static int write_term_week(FILE *f, const Student *s, int term) {
    const Slot *mine[MAX_SLOTS];
    int n = 0;

    for (int i = 0; i < slot_count; i++) {
        if (slot_for_student(s, &schedule[i])) mine[n++] = &schedule[i];
    }
    return write_week_grid(f, term, mine, n);
}

static void write_schedule_week(FILE *f, const Student *s) {
    if (!write_term_week(f, s, s->term)) {
        fputs("<p class='sub'>No classes are scheduled for this term.</p>", f);
    }
}

static void write_schedule_list(FILE *f, const Student *s) {
    int found = 0;

    for (int i = 0; i < slot_count; i++) {
        if (!slot_for_student(s, &schedule[i])) continue;
        if (!found) {
            fprintf(f, "<h3>%s term</h3><div class='table-wrap'><table>"
                       "<thead><tr><th scope='col'>Course</th><th scope='col'>Days</th><th scope='col'>Time</th>"
                       "<th scope='col'>Room</th></tr></thead><tbody>", term_names[s->term]);
            found = 1;
        }
        fprintf(f, "<tr><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>",
                esc(schedule[i].course), esc(schedule[i].days),
                esc(schedule[i].time), esc(schedule[i].room));
    }
    if (found) fputs("</tbody></table></div>", f);
    else       fputs("<p class='sub'>No classes are scheduled for this term.</p>", f);
}

void write_schedule(FILE *f, const Student *s) {
    fputs("<section id='schedule'><h2>Schedule</h2>"
          "<input type='radio' class='vs-radio' name='sched-view' id='view-list' checked>"
          "<label class='vs-label' for='view-list'>List</label>"
          "<input type='radio' class='vs-radio' name='sched-view' id='view-week'>"
          "<label class='vs-label' for='view-week'>Week</label>"
          "<div class='view-list'>", f);
    write_schedule_list(f, s);
    fputs("</div><div class='view-week'>", f);
    write_schedule_week(f, s);
    fputs("</div></section>", f);
}

static void write_grade_panel(FILE *f, const Student *s, int year, int term, int comp) {
    const YearInfo *y = &years[year - 1];
    int current = (term_index(year, term) == term_index(s->year, s->term));
    double points = 0;
    int credits = 0, rows = 0;

    fprintf(f, "<div class='gv gv-%d-%d-%d'>", year, term, comp);

    for (int i = 0; i < y->count; i++) {
        if (y->courses[i].term == term && student_takes(s, year, i)) rows++;
    }
    if (rows == 0) {
        fputs("<p class='sub'>No courses in this term.</p></div>", f);
        return;
    }

    if (comp == 0) {
        fputs("<div class='table-wrap'><table><thead><tr><th scope='col'>Course</th><th scope='col'>Credits</th>"
              "<th scope='col'>Quizzes</th><th scope='col'>Midterm</th><th scope='col'>Final</th><th scope='col'>Course GPA</th>"
              "<th scope='col'>Result</th></tr></thead><tbody>", f);
    } else {
        fputs("<div class='table-wrap'><table><thead><tr><th scope='col'>Course</th><th scope='col'>Credits</th>"
              "<th scope='col'>GPA</th></tr></thead><tbody>", f);
    }

    for (int i = 0; i < y->count; i++) {
        if (y->courses[i].term != term || !student_takes(s, year, i)) continue;

        double q   = grade_component(s, year, i, 1);
        double m   = grade_component(s, year, i, 2);
        double fin = grade_component(s, year, i, 3);
        double course = W_QUIZ * q + W_MID * m + W_FINAL * fin;
        double shown = (comp == 1) ? q : (comp == 2) ? m : (comp == 3) ? fin : course;

        points += shown * y->courses[i].credits;
        credits += y->courses[i].credits;

        if (comp == 0) {
            int pass = course >= PASS_GPA;
            fprintf(f, "<tr><td>%s</td><td>%d</td><td>%.2f</td><td>%.2f</td>"
                       "<td>%.2f</td><td>%.2f</td><td%s>%s</td></tr>",
                    esc(y->courses[i].name), y->courses[i].credits, q, m, fin, course,
                    (!current && !pass) ? " class='fail'" : "",
                    current ? "In progress" : (pass ? "Pass" : "Fail"));
        } else {
            fprintf(f, "<tr><td>%s</td><td>%d</td><td>%.2f</td></tr>",
                    esc(y->courses[i].name), y->courses[i].credits, shown);
        }
    }
    fputs("</tbody></table></div>", f);

    double avg = (credits > 0) ? points / credits : 0.0;
    if (comp == 0) {
        fprintf(f, "<p class='note'>Term GPA: %.2f. Course grade = %d%% quizzes + "
                   "%d%% midterm + %d%% final.",
                avg, (int)(W_QUIZ * 100 + 0.5), (int)(W_MID * 100 + 0.5),
                (int)(W_FINAL * 100 + 0.5));
    } else {
        fprintf(f, "<p class='note'>%s weight in the course grade: %d%%. Term average: %.2f.",
                comp_names[comp], (int)(comp_weight[comp] * 100 + 0.5), avg);
    }
    if (current) fputs(" This term is in progress, so grades are zero.", f);
    fputs("</p></div>", f);
}

void write_grades(FILE *f, const Student *s) {
    if (!has_grades(s)) {
        fputs("<section id='grades'><h2>Grades</h2>"
              "<p class='sub'>No grades yet. Your first grades will appear after your first term.</p>"
              "</section>", f);
        return;
    }

    int cur = term_index(s->year, s->term);

    fputs("<section id='grades'><h2>Grades</h2>", f);

    /* Three rows of choices: year, term, assessment */
    fputs("<div class='gpick-label'>Year</div>", f);
    for (int yr = 1; yr <= s->year; yr++) {
        fprintf(f, "<input type='radio' class='vs-radio' name='g-year' id='gy%d'%s>"
                   "<label class='vs-label' for='gy%d'>%s</label>",
                yr, (yr == s->year) ? " checked" : "", yr, esc(years[yr - 1].label));
    }
    fputs("<div class='gpick-label'>Term</div>", f);
    for (int t = 0; t < NUM_TERMS; t++) {
        fprintf(f, "<input type='radio' class='vs-radio' name='g-term' id='gt%d'%s>"
                   "<label class='vs-label' for='gt%d'>%s</label>",
                t, (t == s->term) ? " checked" : "", t, term_names[t]);
    }
    fputs("<div class='gpick-label'>Assessment</div>", f);
    for (int c = 0; c < COMPONENTS; c++) {
        fprintf(f, "<input type='radio' class='vs-radio' name='g-comp' id='gc%d'%s>"
                   "<label class='vs-label' for='gc%d'>%s</label>",
                c, (c == 0) ? " checked" : "", c, comp_names[c]);
    }

    /* CSS that shows only the panel matching the three choices */
    fputs("<style>.gv{display:none}", f);
    for (int yr = 1; yr <= s->year; yr++) {
        for (int t = 0; t < NUM_TERMS; t++) {
            if (term_index(yr, t) > cur) {
                fprintf(f, "#gy%d:checked ~ #gt%d:checked ~ .gv-%d-%d-n{display:block}",
                        yr, t, yr, t);
            } else {
                for (int c = 0; c < COMPONENTS; c++) {
                    fprintf(f, "#gy%d:checked ~ #gt%d:checked ~ #gc%d:checked ~ "
                               ".gv-%d-%d-%d{display:block}", yr, t, c, yr, t, c);
                }
            }
        }
    }
    fputs("</style>", f);

    /* The panels themselves */
    for (int yr = 1; yr <= s->year; yr++) {
        for (int t = 0; t < NUM_TERMS; t++) {
            if (term_index(yr, t) > cur) {
                fprintf(f, "<div class='gv gv-%d-%d-n'>"
                           "<p class='sub'>This term has not started yet.</p></div>", yr, t);
            } else {
                for (int c = 0; c < COMPONENTS; c++) {
                    write_grade_panel(f, s, yr, t, c);
                }
            }
        }
    }
    fputs("</section>", f);
}

void write_section(FILE *f, const char *id, const char *title, const char *text) {
    fprintf(f, "<section id='%s'><h2>%s</h2><p>%s</p></section>", id, title, text);
}
static int year_credits(const Student *s, int year) {
    const YearInfo *y = &years[year - 1];
    int total = 0;
    for (int i = 0; i < y->count; i++) {
        if (student_takes(s, year, i)) total += y->courses[i].credits;
    }
    return total;
}

void write_graduation(FILE *f, const Student *s) {
    int completed = 0, in_progress = 0;

    fputs("<section id='graduation'><h2>Graduation Requirements</h2>"
          "<div class='table-wrap'><table><thead><tr>"
          "<th scope='col'>Year</th><th scope='col'>Credits</th><th scope='col'>Status</th></tr></thead><tbody>", f);

    for (int yr = 1; yr <= NUM_YEARS; yr++) {
        const char *status;
        int credits = year_credits(s, yr);

        if (yr < s->year) {
            status = "Completed";
            completed += credits;
        } else if (yr == s->year) {
            status = "In progress";
            in_progress = credits;
        } else {
            status = "Upcoming";
        }
            fprintf(f, "<tr><td>%s</td><td>%d</td><td>%s</td></tr>",
                esc(years[yr - 1].label), credits, status);
    }

    int remaining = required_credits - completed - in_progress;
    if (remaining < 0) remaining = 0;

    fprintf(f,
        "</tbody></table></div>"
        "<p class='note'>Required: %d credits. Completed: %d. In progress: %d. "
        "Still to take after this year: %d.</p></section>",
        required_credits, completed, in_progress, remaining);
}

void write_project(FILE *f, const Student *s) {
    if (s->year != NUM_YEARS) return;      /* 4th years only */

    fprintf(f,
        "<section id='project'><h2>Graduation Project</h2>"
        "<p class='sub'>Supervisor: %s</p>"
        "<div class='table-wrap'><table><thead><tr>"
        "<th scope='col'>Milestone</th><th scope='col'>Due</th><th scope='col'>Status</th></tr></thead><tbody>",
        esc(years[NUM_YEARS - 1].courses[0].instructor));

    for (int i = 0; i < milestone_count; i++) {
        fprintf(f, "<tr><td>%s</td><td>%s</td><td>%s</td></tr>",
                esc(project_milestones[i].name), esc(project_milestones[i].due),
                project_milestones[i].done ? "Done" : "Pending");
    }
    fputs("</tbody></table></div></section>", f);
}
/* Writes student-<id>.html for every student in the given year, using that year's recipe */
/* Writes student-<id>.html and student-<id>-ar.html for every student in the given year */
int generate_year_pages(int year, void (*recipe)(FILE *, const Student *)) {
    int written = 0;

    for (int i = 0; i < student_count; i++) {
        if (students[i].year != year) continue;

        for (int lang = 0; lang < 2; lang++) {
            char filename[80];
            set_language(lang == 0 ? "en" : "ar");
            set_current_page("student", students[i].id);
            page_name(filename, sizeof filename, "student", students[i].id);

            FILE *f = fopen(filename, "w");
            if (f == NULL) {
                perror(filename);
                set_language("en");
                return 1;
            }
            recipe(f, &students[i]);
            fclose(f);
            translate_page(filename);
            written++;
        }
    }
    set_language("en");
    printf("Year %d: wrote %d student page(s), English and Arabic\n", year, written);
    return 0;
}

void write_specialization(FILE *f, const Student *s) {
    fputs("<section id='specialization'><h2>Specialization</h2>", f);

    if (s->spec > 0) {
        fprintf(f, "<p class='sub'>Your specialization is <b>%s</b>. "
                   "Contact the administration if it needs to change.</p></section>",
                esc(spec_name(s->spec)));
        return;
    }

    if (s->year == 2 && s->term == TERM_FALL) {
        fprintf(f, "<p class='sub'>Choose your specialization. Your subjects from next term "
                   "depend on it, and you cannot change it yourself afterwards.</p>"
                   "<form method='post' action='/specialization'>"
                   "<input type='hidden' name='student_id' value='%d'>", s->id);
        for (int k = 0; k < spec_count; k++) {
            fprintf(f, "<label class='choice'><input type='radio' name='specialization' "
                       "value='%s' required>%s</label>",
                    esc(specializations[k]), esc(specializations[k]));
        }
        fputs("<button type='submit'>Confirm specialization</button></form></section>", f);
        return;
    }

    fputs("<p class='sub'>You have not chosen a specialization. It is chosen in Year 2, "
          "Fall term. Contact the administration.</p></section>", f);
}

/* A student passes a prerequisite by passing it in a finished term, or by taking it now */
static int has_passed_or_in_progress(const Student *s, int year, int course) {
    const Course *c = &years[year - 1].courses[course];
    if (!student_takes(s, year, course)) return 0;
    if (term_is_past(s, year, c->term)) {
        return course_gpa(s, year, course) >= PASS_GPA;
    }
    return (year == s->year && c->term == s->term);      /* in progress */
}

/* Name of the first prerequisite this student has not met, or NULL */
static const char *unmet_prereq(const Student *s, int year, int course) {
    for (int i = 0; i < prereq_count; i++) {
        const Prereq *p = &prereqs[i];
        if (p->year != year || p->course != course) continue;
        if (!has_passed_or_in_progress(s, p->req_year, p->req_course)) {
            return years[p->req_year - 1].courses[p->req_course].name;
        }
    }
    return NULL;
}

/* "Sun, Tue@09:00-10:30;" for each class of one course, used by the overlap check */
static void slots_attr(char *out, size_t size, int year, int term, const char *course) {
    size_t used = 0;
    out[0] = '\0';
    for (int i = 0; i < slot_count; i++) {
        if (schedule[i].year != year || schedule[i].term != term) continue;
        if (strcmp(schedule[i].course, course) != 0) continue;

        int w = snprintf(out + used, size - used, "%s@%s;", schedule[i].days, schedule[i].time);
        if (w < 0 || (size_t)w >= size - used) {
            out[used] = '\0';
            break;
        }
        used += (size_t)w;
    }
}

static const char REG_SCRIPT[] =
    "<script>"
    "(function(){"
      "var boxes=document.querySelectorAll('#registration input[name=course]');"
      "var total=document.getElementById('reg-total');"
      "var warn=document.getElementById('reg-warning');"
      "var button=document.getElementById('reg-submit');"
      "var max=parseInt(total.getAttribute('data-max'),10)||0;"
      "function minutes(t){var p=t.split(':');return parseInt(p[0],10)*60+parseInt(p[1],10);}"
      "function slots(box){"
        "var out=[];"
        "(box.getAttribute('data-slots')||'').split(';').forEach(function(text){"
          "if(!text){return;}"
          "var parts=text.split('@');"
          "var range=parts[1].split('-');"
          "out.push({days:parts[0].split(',').map(function(d){return d.trim();}),"
                    "start:minutes(range[0]),end:minutes(range[1])});"
        "});"
        "return out;"
      "}"
      "function overlap(a,b){"
        "return a.days.some(function(d){return b.days.indexOf(d)!==-1;})"
               "&&a.start<b.end&&b.start<a.end;"
      "}"
      "function clash(x,y){"
        "var sx=slots(x),sy=slots(y);"
        "return sx.some(function(a){return sy.some(function(b){return overlap(a,b);});});"
      "}"
      "function update(){"
        "var chosen=[],credits=0,messages=[];"
        "boxes.forEach(function(b){"
          "if(b.checked){chosen.push(b);credits+=parseInt(b.getAttribute('data-credits'),10);}"
        "});"
        "total.textContent='Chosen: '+credits+' credits'+(max>0?' (maximum '+max+')':'');"
        "if(max>0&&credits>max){"
          "messages.push('You chose '+credits+' credits, but the maximum is '+max+'.');"
        "}"
        "for(var i=0;i<chosen.length;i++){"
          "for(var j=i+1;j<chosen.length;j++){"
            "if(clash(chosen[i],chosen[j])){"
              "messages.push(chosen[i].getAttribute('data-name')+' overlaps with '"
                            "+chosen[j].getAttribute('data-name')+'.');"
            "}"
          "}"
        "}"
        "warn.textContent=messages.join(' ');"
        "button.disabled=chosen.length===0||messages.length>0;"
      "}"
      "boxes.forEach(function(b){b.addEventListener('change',update);});"
      "update();"
    "})();"
    "</script>";

void write_registration(FILE *f, const Student *s) {
    int next = term_index(s->year, s->term) + 1;

    fputs("<section id='registration'><h2>Registration</h2>", f);

    if (next >= NUM_YEARS * NUM_TERMS) {
        fputs("<p class='sub'>There is no later term to register for.</p></section>", f);
        return;
    }

    int uy = next / NUM_TERMS + 1;
    int ut = next % NUM_TERMS;
    const YearInfo *y = &years[uy - 1];

    if (!registration_open) {
        fprintf(f, "<p class='sub'>Registration for %s, %s term is closed. "
                   "It opens when the administration announces it.</p></section>",
                esc(y->label), term_names[ut]);
        return;
    }

    fprintf(f, "<p class='sub'>Choose your subjects for %s, %s term. Choose at least one.</p>"
               "<p class='note' id='reg-total' data-max='%d'></p>"
               "<p class='warn' id='reg-warning' role='alert'></p>"
               "<form method='post' action='/register'>"
               "<input type='hidden' name='student_id' value='%d'>"
               "<div class='table-wrap'><table><thead><tr><th scope='col'>Take</th><th scope='col'>Course</th>"
               "<th scope='col'>Instructor</th><th scope='col'>Credits</th><th scope='col'>Note</th></tr></thead><tbody>",
            esc(y->label), term_names[ut], max_credits, s->id);

    for (int i = 0; i < y->count; i++) {
        const Course *c = &y->courses[i];
        if (c->term != ut || !course_allowed(s, c)) continue;

        char slots[200];
        const char *name = esc(c->name);
        const char *missing = unmet_prereq(s, uy, i);
        int checked = student_takes(s, uy, i) && missing == NULL;

        slots_attr(slots, sizeof slots, uy, ut, c->name);

        fprintf(f, "<tr><td><input type='checkbox' name='course' value='%s' "
                   "data-credits='%d' data-name='%s' data-slots='%s' "
                   "aria-label='Take %s'%s%s></td>"
                   "<td>%s</td><td>%s</td><td>%d</td><td>%s%s</td></tr>",
                name, c->credits, name, esc(slots), name,
                checked ? " checked" : "", missing ? " disabled" : "",
                name, esc(c->instructor), c->credits,
                missing ? "Requires " : "", missing ? esc(missing) : "");
    }
    fputs("</tbody></table></div>"
          "<button type='submit' id='reg-submit'>Save registration</button></form>", f);
    fputs(REG_SCRIPT, f);
    fputs("</section>", f);
}

/* Writes a student's alerts, newest first. Returns how many were written. */
int unread_alerts(int student_id) {
    int n = 0;
    for (int i = 0; i < alert_count; i++) {
        if (alerts[i].student == student_id && alerts[i].status == ALERT_NEW) n++;
    }
    return n;
}

/* Sidebar text: "Academic alerts" or "Academic alerts (2 new)" */
const char *alerts_title(const Student *s) {
    static char title[80];
    int n = unread_alerts(s->id);

    if (is_arabic()) {
        if (n > 0) snprintf(title, sizeof title, "التنبيهات الأكاديمية (%d جديد)", n);
        else       snprintf(title, sizeof title, "التنبيهات الأكاديمية");
    } else {
        if (n > 0) snprintf(title, sizeof title, "Academic alerts (%d new)", n);
        else       snprintf(title, sizeof title, "Academic alerts");
    }
    return title;
}

/* Writes a student's alerts, newest first. Returns how many were written. */
int write_alert_list(FILE *f, int student_id, int for_admin) {
    int count = 0;
    for (int i = 0; i < alert_count; i++) {
        if (alerts[i].student == student_id) count++;
    }
    if (count == 0) return 0;

    fputs("<ul class='alerts'>", f);
    for (int i = alert_count - 1; i >= 0; i--) {
        const Alert *a = &alerts[i];
        if (a->student != student_id) continue;

        fprintf(f, "<li class='alert-%s'><b>%s</b><span class='date'>%s</span>"
                   "<span class='tag'>%s</span><p>%s</p>",
                alert_statuses[a->status], alert_types[a->type],
                esc(a->date), alert_statuses[a->status], esc(a->message));

        if (!for_admin && a->status == ALERT_NEW) {
            fprintf(f, "<form method='post' action='/alerts/read'>"
                       "<input type='hidden' name='student_id' value='%d'>"
                       "<input type='hidden' name='alert_id' value='%d'>"
                       "<button type='submit'>Mark as read</button></form>",
                    student_id, a->id);
        }
        if (for_admin && a->status != ALERT_RESOLVED) {
            fprintf(f, "<form method='post' action='/admin/alert/resolve'>"
                       "<input type='hidden' name='alert_id' value='%d'>"
                       "<button type='submit'>Mark as resolved</button></form>", a->id);
        }
        fputs("</li>", f);
    }
    fputs("</ul>", f);
    return count;
}

void write_alerts(FILE *f, const Student *s) {
    fputs("<section id='alerts'><h2>Academic alerts</h2>"
          "<p class='sub'>Messages from the administration, newest first.</p>", f);
    if (write_alert_list(f, s->id, 0) == 0) {
        fputs("<p>You have no academic alerts.</p>", f);
    }
    fputs("</section>", f);
}

