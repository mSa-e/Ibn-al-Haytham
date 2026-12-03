#include "common.h"
#include <time.h>

static const char TRANSCRIPT_CSS[] =
    ".transcript{margin:0 auto;max-width:820px;padding:32px 24px 64px}"
    ".transcript section{min-height:0;max-width:none;padding-bottom:8px}"
    ".transcript h2{font-size:1.8rem}"
    ".who{margin:0 0 24px;color:var(--muted)}"
    ".total{margin:8px 0 28px;font-weight:600}"
    ".print-bar{margin:0 0 24px}"
    ".print-bar button{background:var(--green);color:#fff;border:0;border-radius:2px;"
    "padding:9px 18px;font:inherit;cursor:pointer}"
    "@media print{"
      "body{background:#fff}"
      ".print-bar{display:none}"
      ".transcript{padding:0;max-width:none}"
      ".transcript section{break-inside:avoid}"
    "}";

static int write_transcript(const Student *s) {
    char filename[64];
    char today[16];
    time_t now = time(NULL);
    int total_credits = 0;

    snprintf(filename, sizeof filename, "transcript-%d.html", s->id);
    strftime(today, sizeof today, "%Y-%m-%d", localtime(&now));

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        perror(filename);
        return 0;
    }

    write_head_open(f, "Transcript - Student Dashboard");
    fputs(TRANSCRIPT_CSS, f);
    write_head_close(f);

    fprintf(f,
        "<body><main class='transcript' id='main'>"
        "<div class='print-bar'><button type='button' onclick='window.print()'>"
        "Print this transcript</button> "
        "<a href='student-%d.html'>Back to the dashboard</a></div>"
        "<h2>Academic transcript</h2>"
        "<p class='who'>%s &middot; ID %d &middot; %s, %s term &middot; "
        "Specialization: %s<br>Issued on %s</p>",
        s->id, esc(s->name), s->id, esc(years[s->year - 1].label),
        term_names[s->term], esc(spec_name(s->spec)), today);

    for (int yr = 1; yr <= s->year; yr++) {
        const YearInfo *y = &years[yr - 1];
        for (int t = 0; t < NUM_TERMS; t++) {
            double points = 0;
            int credits = 0, rows = 0;

            if (!term_is_past(s, yr, t)) continue;
            for (int i = 0; i < y->count; i++) {
                if (y->courses[i].term == t && student_takes(s, yr, i)) rows++;
            }
            if (rows == 0) continue;

            fprintf(f, "<section><h3>%s, %s term</h3><div class='table-wrap'><table>"
                       "<thead><tr><th scope='col'>Course</th><th scope='col'>Credits</th>"
                       "<th scope='col'>Quizzes</th><th scope='col'>Midterm</th>"
                       "<th scope='col'>Final</th><th scope='col'>Course GPA</th>"
                       "</tr></thead><tbody>", esc(y->label), term_names[t]);

            for (int i = 0; i < y->count; i++) {
                if (y->courses[i].term != t || !student_takes(s, yr, i)) continue;

                double q   = grade_component(s, yr, i, 1);
                double m   = grade_component(s, yr, i, 2);
                double fin = grade_component(s, yr, i, 3);
                double course = W_QUIZ * q + W_MID * m + W_FINAL * fin;

                points += course * y->courses[i].credits;
                credits += y->courses[i].credits;
                fprintf(f, "<tr><td>%s</td><td>%d</td><td>%.2f</td><td>%.2f</td>"
                           "<td>%.2f</td><td>%.2f</td></tr>",
                        esc(y->courses[i].name), y->courses[i].credits, q, m, fin, course);
            }
            fprintf(f, "</tbody></table></div>"
                       "<p class='total'>Term GPA: %.2f &middot; Credits: %d</p></section>",
                    (credits > 0) ? points / credits : 0.0, credits);
        }
    }

    double gpa = cumulative_gpa(s, &total_credits);
    if (total_credits > 0) {
        fprintf(f, "<h3>Summary</h3><p class='total'>Cumulative GPA: %.2f out of 4.0 "
                   "&middot; Credits counted: %d</p>", gpa, total_credits);
    } else {
        fputs("<p class='sub'>No finished terms yet, so there are no grades to show.</p>", f);
    }
    fputs("</main></body></html>", f);
    translate_page(filename);
    fclose(f);
    return 1;
}

int main(void) {
    if (!load_data()) return 1;

    int written = 0;
    for (int i = 0; i < student_count; i++) {
        if (write_transcript(&students[i])) written++;
    }
    printf("Wrote %d transcript(s)\n", written);
    return 0;
}