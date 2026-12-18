#ifndef KVX_SHELL_API_H
#define KVX_SHELL_API_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t abi_version;
    const char* user;
    const char* hostname;
    const char* cwd;

    void (*write)(const char* s);
    void (*write_len)(const char* buf, size_t len);
    int  (*read_char)(char* out_ch);
    void (*flush)(void);
    void (*clear)(void);
    void (*set_color)(uint32_t fg, uint32_t bg);
    int  (*spawn)(const char* path);
    void (*exit_shell)(int code);
} shell_api_t;

#define KVX_SHELL_ABI_VERSION 1U

#endif