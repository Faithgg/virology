#include "base64.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

char *base64_encode(const unsigned char *data, size_t len) {
    if (!data || len == 0) return NULL;

    size_t out_len = ((len + 2) / 3) * 4 + 1;
    char *out = malloc(out_len);
    if (!out) return NULL;

    size_t i = 0, j = 0;
    while (i < len) {
        uint8_t b1 = data[i++];
        uint8_t b2 = (i < len) ? data[i++] : 0;
        uint8_t b3 = (i < len) ? data[i++] : 0;

        uint32_t group = (b1 << 16) | (b2 << 8) | b3;

        out[j++] = b64_table[(group >> 18) & 0x3F];
        out[j++] = b64_table[(group >> 12) & 0x3F];
        out[j++] = (i - 1 < len) ? b64_table[(group >> 6) & 0x3F] : '=';
        out[j++] = (i < len) ? b64_table[group & 0x3F] : '=';
    }
    out[j] = '\0';
    return out;
}

static int base64_char_to_value(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

unsigned char *base64_decode(const char *str, size_t *out_len) {
    if (!str || !out_len) return NULL;

    size_t len = strlen(str);
    unsigned char *out = malloc(len);
    if (!out) return NULL;

    size_t out_pos = 0;
    size_t i = 0;

    while (i < len) {
        if (str[i] == '=') break;

        int b0 = base64_char_to_value((unsigned char)str[i++]);
        if (b0 < 0 || i >= len) break;

        int b1 = base64_char_to_value((unsigned char)str[i++]);
        if (b1 < 0) break;

        out[out_pos++] = (b0 << 2) | (b1 >> 4);

        if (i >= len || str[i] == '=') break;

        int b2 = base64_char_to_value((unsigned char)str[i++]);
        if (b2 < 0) break;

        out[out_pos++] = ((b1 & 0x0F) << 4) | (b2 >> 2);

        if (i >= len || str[i] == '=') break;

        int b3 = base64_char_to_value((unsigned char)str[i++]);
        if (b3 < 0) break;

        out[out_pos++] = ((b2 & 0x03) << 6) | b3;
    }

    *out_len = out_pos;
    return out;
}
