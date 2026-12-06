/* Faux terminal "ASCII" - fonctionne sous Windows (.exe) et Linux.
 * Commandes : help, donut, human, fedora, clear, date, whoami, exit
 *
 * Windows (MinGW) : gcc -O2 -o fakeshell.exe fakeshell.c -lm
 * Linux           : gcc -O2 -o fakeshell fakeshell.c -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
static void sleep_ms(int ms) { Sleep(ms); }
static void init_console(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004); /* ANSI */
    SetConsoleTitleA("FakeShell");
    system("color 0A"); /* texte vert */
}
#else
#include <unistd.h>
static void sleep_ms(int ms) { usleep(ms * 1000); }
static void init_console(void) {}
#endif

static void clear_screen(void) { printf("\033[2J\033[H"); }

/* Donut ASCII : tore en rotation, rendu par z-buffer (implémentation personnelle) */
static void donut(void) {
    const int W = 80, H = 24;
    char out[80 * 24];
    float zbuf[80 * 24];
    const char *shades = ".,-~:;=!*#$@";
    float A = 0, B = 0;
    clear_screen();
    printf("\033[?25l");
    for (int frame = 0; frame < 220; frame++) {
        memset(out, ' ', sizeof out);
        for (int i = 0; i < W * H; i++) zbuf[i] = 0;
        float cA = cosf(A), sA = sinf(A), cB = cosf(B), sB = sinf(B);
        for (float theta = 0; theta < 6.283f; theta += 0.07f) {
            float ct = cosf(theta), st = sinf(theta);
            for (float phi = 0; phi < 6.283f; phi += 0.02f) {
                float cp = cosf(phi), sp = sinf(phi);
                float cx = ct + 2, cy = st;
                float d = 1.0f / (cx * sp * sA + cy * cA + 5);
                float t = cx * sp * cA - cy * sA;
                int x = (int)(40 + 30 * d * (cp * cx * cB - t * sB));
                int y = (int)(12 + 15 * d * (cp * cx * sB + t * cB));
                int o = x + W * y;
                float lum = cp * ct * sB - cA * ct * sp - sA * st
                          + cB * (cA * st - ct * sA * sp);
                int li = (int)(8 * lum);
                if (y > 0 && y < H && x > 0 && x < W && d > zbuf[o]) {
                    zbuf[o] = d;
                    out[o] = shades[li > 0 ? (li > 11 ? 11 : li) : 0];
                }
            }
        }
        printf("\033[H");
        for (int k = 0; k < W * H; k++) putchar(k % W ? out[k] : '\n');
        printf("\n  [animation en cours...]");
        fflush(stdout);
        A += 0.04f; B += 0.02f;
        sleep_ms(30);
    }
    printf("\033[?25h\n");
}

static void human(void) {
    puts("");
    puts("        _____");
    puts("       /     \\");
    puts("      | () () |");
    puts("       \\  ^  /");
    puts("        |||||");
    puts("      __|||||__");
    puts("     /  |   |  \\");
    puts("    /   |   |   \\");
    puts("   (    |___|    )");
    puts("    \\   |   |   /");
    puts("     \\__/     \\__/");
    puts("        |     |");
    puts("        |     |");
    puts("       _|     |_");
    puts("      (___) (___)");
    puts("");
}

/* Chapeau fedora dessiné en ASCII (dessin original) */
static void fedora(void) {
    puts("");
    puts("              _.-\"\"\"\"\"\"-._");
    puts("            .'   _    _   '.");
    puts("           /    / \\__/ \\    \\");
    puts("          |    |        |    |");
    puts("          |====|========|====|");
    puts("          |    |        |    |");
    puts("     _.-\"\"'\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"'\"\"-._");
    puts("    '-.______________________________.-'");
    puts("");
}

static void help(void) {
    puts("Commandes disponibles :");
    puts("  help     affiche cette aide");
    puts("  donut    donut 3D qui tourne");
    puts("  human    un petit humain en ASCII");
    puts("  fedora   un chapeau fedora");
    puts("  date     date et heure");
    puts("  whoami   qui es-tu ?");
    puts("  clear    efface l'ecran");
    puts("  exit     quitter");
}

int main(void) {
    char line[128];
    init_console();
    clear_screen();
    puts("=========================================");
    puts("   FakeShell v1.0  -  tape 'help'");
    puts("=========================================");
    for (;;) {
        printf("\nuser@fakeshell:~$ ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) break;
        line[strcspn(line, "\r\n")] = 0;
        if (!*line) continue;
        if (!strcmp(line, "exit") || !strcmp(line, "quit")) break;
        else if (!strcmp(line, "help")) help();
        else if (!strcmp(line, "donut")) donut();
        else if (!strcmp(line, "human")) human();
        else if (!strcmp(line, "fedora")) fedora();
        else if (!strcmp(line, "clear") || !strcmp(line, "cls")) clear_screen();
        else if (!strcmp(line, "whoami")) puts("user (un humain, probablement)");
        else if (!strcmp(line, "date")) {
            time_t t = time(NULL);
            printf("%s", ctime(&t));
        } else printf("%s : commande introuvable (tape 'help')\n", line);
    }
    puts("Bye !");
    return 0;
}
