#include "common.h"

static void write_login_page(FILE *f) {
    write_head_open(f, "Log in - Student Dashboard");
    fputs(
        ".login{margin:0 auto;max-width:440px;padding:12vh 24px 48px}"
        ".field{display:block;margin-bottom:16px;font-weight:600}"
        ".field input,.field select{display:block;width:100%;margin-top:6px;padding:10px 12px;"
        "border:1px solid #9aa59e;border-radius:2px;background:#fff;"
        "font:inherit;font-weight:400}"
        ".login button{background:var(--green);color:#fff;border:0;border-radius:2px;"
        "padding:11px 22px;font:inherit;cursor:pointer}"
        ".login button:hover{background:#0f261e}"
        ".error{display:none;margin:0 0 16px;color:var(--brick);font-weight:600}"
        ".error:target{display:block}", f);
    write_head_close(f);

    fputs("<body><main class='login' id='main'><p class='note'>", f);
    write_lang_link(f, "lang-link");
    fputs("</p><h2>Log in</h2>"
          "<p class='sub'>Use your ID and password.</p>"
          "<p class='error' id='error' role='alert'>The ID or password is not correct.</p>"
          "<form method='post' action='/login'>", f);
    fprintf(f, "<input type='hidden' name='lang' value='%s'>", ui_lang);
    fputs("<label class='field'>I am a"
          "<select name='role' id='role'>"
          "<option value='student'>Student</option>"
          "<option value='professor'>Professor</option>"
          "<option value='admin'>Administrator</option>"
          "</select></label>"
          "<label class='field'>ID"
          "<input type='text' name='user_id' id='user_id' "
          "inputmode='numeric' autocomplete='username' required></label>"
          "<label class='field'>Password"
          "<input type='password' name='password' "
          "autocomplete='current-password' required></label>"
          "<button type='submit'>Log in</button>"
          "</form>"
          "<p class='note' id='demo' hidden>Demo mode: this page was opened as a file, "
          "so the password is not checked. Type any password.</p>"
          "</main>", f);

    /* Demo mode only runs when the page is opened as a file, never through a server */
    fputs("<script>"
          "if(location.protocol==='file:'){"
            "document.getElementById('demo').hidden=false;"
            "document.querySelector('form').addEventListener('submit',function(e){"
              "e.preventDefault();"
              "var suffix=document.documentElement.lang==='ar'?'-ar':'';"
              "var role=document.getElementById('role').value;"
              "var id=encodeURIComponent(document.getElementById('user_id').value.trim());"
              "if(role==='admin'){location.href='admin'+suffix+'.html';}"
              "else if(id){location.href=role+'-'+id+suffix+'.html';}"
            "});"
          "}"
          "</script></body></html>", f);
}

int main(void) {
    for (int lang = 0; lang < 2; lang++) {
        char filename[80];
        set_language(lang == 0 ? "en" : "ar");
        set_current_page("login", -1);
        page_name(filename, sizeof filename, "login", -1);

        FILE *f = fopen(filename, "w");
        if (f == NULL) {
            perror(filename);
            return 1;
        }
        write_login_page(f);
        fclose(f);
        translate_page(filename);
        printf("Wrote %s\n", filename);
    }
    set_language("en");
    return 0;
}
























    