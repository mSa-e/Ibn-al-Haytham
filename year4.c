#include "common.h"

#define YEAR 4

static const NavItem base_nav[] = {
    {"overview",   "Overview"},
    {"alerts", "Academic alerts"},
    {"specialization", "Specialization"},
    {"courses",    "Courses"},
    {"schedule",   "Schedule"},
    {"grades",     "Grades"},
    {"registration", "Registration"},
    {"graduation", "Graduation Requirements"},
    {"project",    "Graduation Project"}
};

static void recipe(FILE *f, const Student *s) {
        NavItem nav[COUNT(base_nav)];
    memcpy(nav, base_nav, sizeof nav);
    nav[1].title = alerts_title(s);      /* entry 1 is the alerts link */
    write_head(f, "Student Dashboard");
    write_body_start(f, "My Dashboard", nav, (int)COUNT(nav));
    write_overview(f, s);
    write_alerts(f, s);
    write_specialization(f, s);
    write_courses(f, s);
    write_schedule(f, s);
    write_grades(f, s);
    write_registration(f, s);
    write_graduation(f, s);
    write_project(f, s);
    write_body_end(f, 1);
}

int main(void) {
    if (!load_data()) return 1;
    return generate_year_pages(YEAR, recipe);
}