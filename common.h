#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>

#define NUM_YEARS      4
#define MAX_COURSES    16
#define MAX_STUDENTS   256
#define MAX_MILESTONES 16
#define PASS_GPA 1.0
#define NUM_TERMS 3
#define TERM_FALL 0
#define MAX_SLOTS 128
#define MAX_GRADES 4096
#define W_QUIZ     0.20
#define W_MID      0.30
#define W_FINAL    0.50
#define MAX_SPECS         8
#define MAX_REGISTRATIONS 8192
#define MAX_PROFESSORS    128
#define MAX_ALERTS      4096
#define NUM_ALERT_TYPES 2
#define ALERT_NEW      0
#define ALERT_READ     1
#define ALERT_RESOLVED 2
#define MAX_PREREQS 256
#define COUNT(a)       (sizeof(a) / sizeof((a)[0]))

typedef struct {
    char name[128];
    char instructor[128];
    int credits;                  
    int term;                     /* 0 = Fall, 1 = Spring, 2 = Summer */
    int spec;                    /* 0 = every student, otherwise a specialization number */             
} Course;

typedef struct {
    int year;
    int term;
    char course[128];
    char days[24];
    char time[16];
    char room[48];
} Slot;

typedef struct {
    char label[16];
    Course courses[MAX_COURSES];
    int count;
} YearInfo;

typedef struct {
    int id;
    char name[128];
    int year;
    int term;                    /* 0 = Fall, 1 = Spring, 2 = Summer */
    int spec;                    /* 0 = none chosen yet */                 
} Student;

typedef struct {
    int student;      /* student id */
    int year;
    int course;       /* position of the course in that year's list */
    double quiz;
    double mid;
    double final;
} Grade;

typedef struct {
    const char *id;              /* matches the section's id */
    const char *title;           /* text shown in the sidebar */
} NavItem;

typedef struct {
    char name[128];
    char due[32];
    int done;
} Milestone;

typedef struct {
    int student;
    int year;
    int term;
    int course;                  /* position in that year's course list */
} Registration;

typedef struct {
    int id;
    char name[128];
} Professor;

typedef struct {
    int id;
    int student;        /* student id */
    int type;           /* 0 = Absence, 1 = Low grades */
    int status;         /* 0 = new, 1 = read, 2 = resolved */
    char date[16];
    char message[512];
} Alert;

typedef struct {
    int year;
    int course;
    int req_year;
    int req_course;
} Prereq;

/* Data (filled in by load_data, defined in data.c) */
extern YearInfo years[NUM_YEARS];
extern Student students[MAX_STUDENTS];
extern int student_count;
extern int required_credits;
extern Milestone project_milestones[MAX_MILESTONES];
extern int milestone_count;
extern const char *const term_names[NUM_TERMS];
extern Slot schedule[MAX_SLOTS];
extern int slot_count;
extern Grade grades[MAX_GRADES];
extern int grade_count;
extern char specializations[MAX_SPECS][128];
extern int spec_count;
extern int registration_open;
extern Registration registrations[MAX_REGISTRATIONS];
extern int registration_count;
extern Professor professors[MAX_PROFESSORS];
extern int professor_count;
extern const char *const alert_types[NUM_ALERT_TYPES];
extern Alert alerts[MAX_ALERTS];
extern int alert_count;
extern const char *const alert_statuses[3];
extern Prereq prereqs[MAX_PREREQS];
extern int prereq_count;
extern int max_credits;
extern char ui_lang[8];
extern char default_lang[8];

void set_language(const char *lang);                  /* "en" or "ar" */
void set_current_page(const char *kind, int id);      /* id -1 for pages with no id */
void page_name(char *out, size_t size, const char *kind, int id);
void page_name_for(char *out, size_t size, const char *kind, int id, int arabic);
void write_lang_link(FILE *f, const char *css_class);
int is_arabic(void);
void translate_page(const char *filename);

int load_data(void);                          /* returns 1 on success, 0 on failure */

/* Page building blocks (defined in common.c) */
const char *esc(const char *text);            /* makes text safe to put inside HTML */

int has_grades(const Student *s);

int write_alert_list(FILE *f, int student_id, int for_admin);
int unread_alerts(int student_id);
const char *alerts_title(const Student *s);
double cumulative_gpa(const Student *s, int *credits_out);
int replace_file(const char *tmp, const char *real);
int save_settings(void);
void write_alerts(FILE *f, const Student *s);

int write_week_grid(FILE *f, int term, const Slot *const slots[], int count);

int find_course(int year, const char *name);
const char *spec_name(int spec);
int student_takes(const Student *s, int year, int course);
const Grade *grade_record(int student_id, int year, int course);
void write_specialization(FILE *f, const Student *s);
void write_registration(FILE *f, const Student *s);

int generate_year_pages(int year, void (*recipe)(FILE *, const Student *));

void write_body_start_with(FILE *f, const char *heading, const char *extra_html,
                           const NavItem *nav, int count);

int term_is_past(const Student *s, int year, int term);
double grade_component(const Student *s, int year, int course, int comp);

void write_head_open(FILE *f, const char *title);
void write_head_close(FILE *f);
void write_head(FILE *f, const char *title);
void write_body_start(FILE *f, const char *heading, const NavItem *nav, int count);
void write_topbar(FILE *f, int current_year);
void write_body_end(FILE *f, int with_scroll_highlight);
void write_schedule(FILE *f, const Student *s);
void write_overview(FILE *f, const Student *s);
void write_courses(FILE *f, const Student *s);
void write_grades(FILE *f, const Student *s);
void write_section(FILE *f, const char *id, const char *title, const char *text);
void write_graduation(FILE *f, const Student *s);
void write_project(FILE *f, const Student *s);

#endif