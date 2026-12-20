#include "shell_api.h"

#define KSH_LINE_MAX 256
#define KSH_ARGV_MAX 16

static int str_eq(const char* a, const char* b) {
    if (!a || !b) return 0;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int split_argv(char* line, char** argv, int max_argc) {
    int argc = 0;
    char* p = line;

    while (*p && argc < (max_argc - 1)) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;

        argv[argc++] = p;

        while (*p && *p != ' ' && *p != '\t') p++;
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    argv[argc] = 0;
    return argc;
}

static void spawn_joined(shell_api_t* api, int argc, char** argv) {
    char buf[KSH_LINE_MAX];
    int pos = 0;

    for (int i = 0; i < argc && pos < (KSH_LINE_MAX - 1); i++) {
        if (i > 0) {
            buf[pos++] = ' ';
        }
        const char* s = argv[i];
        if (!s) continue;
        while (*s && pos < (KSH_LINE_MAX - 1)) {
            buf[pos++] = *s++;
        }
    }
    buf[pos] = '\0';

    if (api && api->spawn) {
        api->spawn(buf);
    }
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

    char* argv[KSH_ARGV_MAX];
    int argc = split_argv(line, argv, KSH_ARGV_MAX);
    if (argc <= 0) return;

    if (api->exec_cmd) {
        if (api->flush) api->flush();
        int rc = api->exec_cmd(argc, argv);
        if (rc == 0) {
            return;
        }
    }

    if (api->spawn) {
        if (api->flush) api->flush();
        spawn_joined(api, argc, argv);
        return;
    }

    api->write("ksh: komut bulunamadi: ");
    api->write(argv[0]);
    api->write("\n");
    if (api->flush) api->flush();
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
                    if (api->exit_shell) {
                        api->exit_shell(0);
                    }
                } else {
                    exec_line(api, line);
                }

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