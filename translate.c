#include "common.h"
#include <stdlib.h>

typedef struct {
    const char *en;
    const char *ar;
} Phrase;

/* Whole pieces of text that are swapped for Arabic */
static const Phrase phrases[] = {
    /* titles and navigation */
    {"Student Dashboard", "لوحة الطالب"},
    {"Log in - Student Dashboard", "تسجيل الدخول - لوحة الطالب"},
    {"Professor - Student Dashboard", "أستاذ - لوحة الطالب"},
    {"Admin - Student Dashboard", "الإدارة - لوحة الطالب"},
    {"Transcript - Student Dashboard", "كشف الدرجات - لوحة الطالب"},
    {"My Dashboard", "لوحتي"},
    {"Admin", "الإدارة"},
    {"Professor", "أستاذ"},
    {"Administrator", "مسؤول"},
    {"Student", "الطالب"},
    {"Skip to content", "انتقل إلى المحتوى"},
    {"Show or hide the menu", "إظهار القائمة أو إخفاؤها"},
    {"Menu", "القائمة"},
    {"Sections", "الأقسام"},
    {"Log out", "تسجيل الخروج"},
    {"Overview", "نظرة عامة"},
    {"Academic alerts", "التنبيهات الأكاديمية"},
    {"Specialization", "التخصص"},
    {"Courses", "المقررات"},
    {"Subjects", "المقررات"},
    {"My subjects", "مقرراتي"},
    {"Schedule", "الجدول الدراسي"},
    {"Grades", "الدرجات"},
    {"Registration", "التسجيل"},
    {"Graduation Requirements", "متطلبات التخرج"},
    {"Graduation Project", "مشروع التخرج"},
    {"Professors", "أعضاء هيئة التدريس"},
    {"Prerequisites", "المتطلبات السابقة"},
    {"Settings", "الإعدادات"},
    {"Students to watch", "طلاب بحاجة إلى متابعة"},
    {"End of term", "نهاية الفصل"},
    {"Search name or ID", "ابحث بالاسم أو الرقم"},
    {"Search students", "البحث عن الطلاب"},

    /* years, terms and days */
    {"Year", "السنة"},
    {"Term", "الفصل"},
    {"Year 1", "السنة الأولى"},
    {"Year 2", "السنة الثانية"},
    {"Year 3", "السنة الثالثة"},
    {"Year 4", "السنة الرابعة"},
    {"Fall", "الخريف"},
    {"Spring", "الربيع"},
    {"Summer", "الصيف"},
    {"Fall term", "الفصل الخريفي"},
    {"Spring term", "الفصل الربيعي"},
    {"Summer term", "الفصل الصيفي"},
    {"Sat", "السبت"},
    {"Sun", "الأحد"},
    {"Mon", "الاثنين"},
    {"Tue", "الثلاثاء"},
    {"Wed", "الأربعاء"},
    {"Thu", "الخميس"},
    {"Fri", "الجمعة"},

    /* overview */
    {"Cumulative GPA (out of 4.0)", "المعدل التراكمي (من 4.0)"},
    {"Courses this year", "مقررات هذا العام"},
    {"Credits this year", "الساعات المعتمدة هذا العام"},
    {"Printable transcript", "كشف الدرجات للطباعة"},

    /* alerts */
    {"Messages from the administration, newest first.", "رسائل من الإدارة، الأحدث أولًا."},
    {"You have no academic alerts.", "لا توجد لديك تنبيهات أكاديمية."},
    {"new", "جديد"},
    {"read", "مقروء"},
    {"resolved", "تمت المعالجة"},
    {"Absence", "غياب"},
    {"Low grades", "درجات منخفضة"},
    {"Mark as read", "تحديد كمقروء"},
    {"Mark as resolved", "تحديد كمعالج"},

    /* specialization */
    {"Your specialization is ", "تخصصك هو "},
    {". Contact the administration if it needs to change.", ". تواصل مع الإدارة إذا أردت تغييره."},
    {"Choose your specialization. Your subjects from next term depend on it, and you cannot change it yourself afterwards.",
     "اختر تخصصك. تعتمد مقرراتك من الفصل القادم عليه، ولا يمكنك تغييره بنفسك بعد ذلك."},
    {"Confirm specialization", "تأكيد التخصص"},
    {"You have not chosen a specialization. It is chosen in Year 2, Fall term. Contact the administration.",
     "لم تختر تخصصًا بعد. يتم اختيار التخصص في السنة الثانية، الفصل الخريفي. تواصل مع الإدارة."},

    /* tables */
    {"Course", "المقرر"},
    {"Instructor", "المحاضر"},
    {"Credits", "الساعات"},
    {"Days", "الأيام"},
    {"Time", "الوقت"},
    {"Room", "القاعة"},
    {"List", "قائمة"},
    {"Week", "أسبوع"},
    {"No classes are scheduled for this term.", "لا توجد محاضرات مجدولة لهذا الفصل."},
    {"No classes are scheduled yet.", "لم تُجدول أي محاضرات بعد."},
    {"Assessment", "نوع التقييم"},
    {"Summary", "الملخص"},
    {"Quizzes", "الاختبارات القصيرة"},
    {"Midterm", "منتصف الفصل"},
    {"Midterms", "اختبارات منتصف الفصل"},
    {"Final", "النهائي"},
    {"Course GPA", "معدل المقرر"},
    {"GPA", "المعدل"},
    {"Result", "النتيجة"},
    {"Pass", "ناجح"},
    {"Fail", "راسب"},
    {"In progress", "قيد الدراسة"},
    {"Completed", "مكتمل"},
    {"Upcoming", "قادم"},
    {"Status", "الحالة"},
    {"Milestone", "المرحلة"},
    {"Due", "الموعد"},
    {"Done", "تم"},
    {"Pending", "قيد الانتظار"},
    {"No grades yet. Your first grades will appear after your first term.",
     "لا توجد درجات بعد. ستظهر درجاتك الأولى بعد انتهاء فصلك الأول."},
    {"This term has not started yet.", "لم يبدأ هذا الفصل بعد."},
    {"No courses in this term.", "لا توجد مقررات في هذا الفصل."},

    /* registration */
    {"Take", "اختيار"},
    {"Note", "ملاحظة"},
    {"Save registration", "حفظ التسجيل"},
    {"There is no later term to register for.", "لا يوجد فصل لاحق للتسجيل فيه."},

    /* login */
    {"Log in", "تسجيل الدخول"},
    {"Use your ID and password.", "استخدم رقمك التعريفي وكلمة المرور."},
    {"The ID or password is not correct.", "الرقم التعريفي أو كلمة المرور غير صحيحة."},
    {"I am a", "أنا"},
    {"ID", "الرقم التعريفي"},
    {"Password", "كلمة المرور"},

    /* professor, admin and transcript */
    {"Save grades", "حفظ الدرجات"},
    {"Choose a student", "اختر طالبًا"},
    {"Pick a student from the side panel to edit their record.",
     "اختر طالبًا من القائمة الجانبية لتعديل بياناته."},
    {"Name", "الاسم"},
    {"None", "لا شيء"},
    {"Save changes", "حفظ التغييرات"},
    {"Reason", "السبب"},
    {"Message to the student", "رسالة إلى الطالب"},
    {"Send alert", "إرسال التنبيه"},
    {"Academic transcript", "كشف الدرجات الأكاديمي"},
    {"Print this transcript", "اطبع كشف الدرجات"},
    {"Back to the dashboard", "العودة إلى اللوحة"},
    {"Summary", "الملخص"},
    {"No finished terms yet, so there are no grades to show.",
     "لا توجد فصول منتهية بعد، لذلك لا توجد درجات لعرضها."}
};

/* The start of a piece of text is swapped, the rest (usually a name) is kept */
static const Phrase prefixes[] = {
    {"Welcome, ", "مرحبًا، "},
    {"Supervisor: ", "المشرف: "},
    {"Requires ", "يتطلب "},
    {"Edit ", "تعديل "},
    {"Grades: ", "الدرجات: "}
};

int is_arabic(void) {
    return strcmp(ui_lang, "ar") == 0;
}

static const char *find_phrase(const char *text, size_t len) {
    for (size_t i = 0; i < COUNT(phrases); i++) {
        if (strlen(phrases[i].en) == len && memcmp(phrases[i].en, text, len) == 0) {
            return phrases[i].ar;
        }
    }
    return NULL;
}

static size_t put(char *out, size_t o, const char *text, size_t len) {
    memcpy(out + o, text, len);
    return o + len;
}

/* Appends the translation of one piece of text to out and returns the new length */
static size_t translate_chunk(const char *text, size_t len, char *out, size_t o) {
    const char *hit = find_phrase(text, len);
    if (hit != NULL) return put(out, o, hit, strlen(hit));

    /* "Year 2, Fall term": translate both sides of the comma */
    for (size_t k = 0; k + 1 < len; k++) {
        if (text[k] == ',' && text[k + 1] == ' ') {
            const char *a = find_phrase(text, k);
            const char *b = find_phrase(text + k + 2, len - k - 2);
            if (a != NULL && b != NULL) {
                o = put(out, o, a, strlen(a));
                o = put(out, o, "، ", strlen("، "));
                return put(out, o, b, strlen(b));
            }
            break;
        }
    }

    /* "Welcome, Omar": translate the beginning, keep the rest */
    for (size_t p = 0; p < COUNT(prefixes); p++) {
        size_t plen = strlen(prefixes[p].en);
        if (len > plen && memcmp(text, prefixes[p].en, plen) == 0) {
            o = put(out, o, prefixes[p].ar, strlen(prefixes[p].ar));
            return put(out, o, text + plen, len - plen);
        }
    }
    return put(out, o, text, len);
}

/* Rewrites a finished page, translating the text between tags and the
   aria-label and placeholder attributes. Does nothing for English. */
void translate_page(const char *filename) {
    if (!is_arabic()) return;

    FILE *f = fopen(filename, "rb");
    if (f == NULL) return;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char *in = malloc((size_t)size + 1);
    char *out = malloc((size_t)size * 3 + 4096);
    if (in == NULL || out == NULL) {
        free(in);
        free(out);
        fclose(f);
        return;
    }
    size_t n = fread(in, 1, (size_t)size, f);
    in[n] = '\0';
    fclose(f);

    size_t i = 0, o = 0;
    while (i < n) {
        if (in[i] == '>') {
            size_t j = i + 1;
            while (j < n && in[j] != '<') j++;
            out[o++] = '>';
            o = translate_chunk(in + i + 1, j - i - 1, out, o);
            i = j;
        } else if (strncmp(in + i, "aria-label='", 12) == 0
                   || strncmp(in + i, "placeholder='", 13) == 0) {
            size_t plen = (in[i] == 'a') ? 12 : 13;
            size_t j = i + plen;
            while (j < n && in[j] != '\'') j++;
            o = put(out, o, in + i, plen);
            o = translate_chunk(in + i + plen, j - i - plen, out, o);
            i = j;
        } else {
            out[o++] = in[i++];
        }
    }

    FILE *w = fopen(filename, "wb");
    if (w != NULL) {
        fwrite(out, 1, o, w);
        fclose(w);
    }
    free(in);
    free(out);
}