#ifndef S0P_KEYLOGGER_H
#define S0P_KEYLOGGER_H

#include <stdint.h>

#define MAX_LOG_SIZE (1024 * 1024)  // 1 MB buffer

typedef struct {
    char log[MAX_LOG_SIZE];
    int pos;
    int running;
} keylogger_t;

int keylogger_init(void);
int keylogger_start(void);
int keylogger_stop(void);
char *keylogger_dump(void);
void keylogger_cleanup(void);
int keylogger_is_running(void);

#endif
