#include "shell_api.h"

#define KSH_LINE_MAX 256

static int str_eq(const char* a, const char* b) {
    if (!a || !b) return 0;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int str_starts_with(const char* s, const char* prefix) {
    if (!s || !prefix) return 0;
    while (*prefix) {
        if (*s != *prefix) return 0;
        s++;
        prefix++;
    }
    return 1;
}

static void print_prompt(const shell_api_t* api) {
    const char* user = (api && api->user && api->user[0]) ? api->user : "anil";
    const char* host = (api && api->hostname && api->hostname[0]) ? api->hostname : "kuvix";
    const char* cwd  = (api && api->cwd && api->cwd[0]) ? api->cwd : "/home/anil";

    if (api->set_color) api->set_color(0x0055FF55U, 0x00000000U);
    api->write(user);
    api->write("@");
    api->write(host);

    if (api->set_color) api->set_color(0x00FFFFFFU, 0x00000000U);
    api->write(":");

    if (api->set_color) api->set_color(0x0055AAFFU, 0x00000000U);
    api->write(cwd);

    if (api->set_color) api->set_color(0x00FFFFFFU, 0x00000000U);
    api->write("$ ");

    if (api->flush) api->flush();
}

static void exec_line(shell_api_t* api, char* line) {
    while (*line == ' ' || *line == '\t') line++;
    if (*line == '\0') return;

    if (str_eq(line, "help")) {
        api->write("Komutlar: help, clear, echo <metin>, pwd, whoami, exit\n");
    } else if (str_eq(line, "clear")) {
        if (api->clear) api->clear();
    } else if (str_eq(line, "pwd")) {
        api->write((api->cwd && api->cwd[0]) ? api->cwd : "/home/anil");
        api->write("\n");
    } else if (str_eq(line, "whoami")) {
        api->write((api->user && api->user[0]) ? api->user : "anil");
        api->write("\n");
    } else if (str_starts_with(line, "echo ")) {
        api->write(line + 5);
        api->write("\n");
    } else if (str_eq(line, "exit")) {
        if (api->exit_shell) api->exit_shell(0);
    } else {
        api->write("ksh: komut bulunamadi: ");
        api->write(line);
        api->write("\n");
    }
}

void shell_main(shell_api_t* api) {
    if (!api || !api->write || !api->read_char) {
        return;
    }

    char line[KSH_LINE_MAX];
    int len = 0;
    int running = 1;

    print_prompt(api);

    while (running) {
        char ch = 0;
        int rc = api->read_char(&ch);

        if (rc > 0 && ch != 0) {
            if (ch == '\n' || ch == '\r') {
                line[len] = '\0';
                api->write("\n");
                if (str_eq(line, "exit")) {
                    running = 0;
                }
                exec_line(api, line);
                len = 0;
                if (running) {
                    print_prompt(api);
                }
            } else if (ch == '\b' || (unsigned char)ch == 127) {
                if (len > 0) {
                    len--;
                    api->write("\b \b");
                    if (api->flush) api->flush();
                }
            } else if ((unsigned char)ch >= 32 && len < (KSH_LINE_MAX - 1)) {
                line[len++] = ch;
                char out[2] = { ch, '\0' };
                api->write(out);
                if (api->flush) api->flush();
            }
        }

        __asm__ __volatile__("pause");
    }
}