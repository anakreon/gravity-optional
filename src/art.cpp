#include "art.h"
#include <chrono> // kvůli měření času (milisekundy)
#include <stdio.h>
#include <string.h>
#include <thread> // kvůli čekání (sleep_for)

// Složka s obrázky. Cesta platí od složky, ze které hru spouštíš (složka projektu).
#define ART_FOLDER "art/"
// Řádek, který v souboru s animací odděluje jednotlivé snímky
#define FRAME_SEPARATOR "=== FRAME ==="

void art_print(const char *name) {
    // Poskládáme cestu k souboru: "art/" + "keycard" + ".txt" = "art/keycard.txt"
    char path[256];
    snprintf(path, sizeof(path), "%s%s.txt", ART_FOLDER, name);

    // Otevřeme soubor pro čtení ("r" = read). Když neexistuje, fopen vrátí NULL.
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        // Obrázek chybí: hra nespadne, jen to oznámí a pokračuje dál.
        fprintf(stderr, "(missing picture: %s)\n", path);
        return;
    }

    // Čteme soubor znak po znaku a hned ho vypisujeme, dokud nedojdeme na konec (EOF).
    int c;
    while ((c = fgetc(file)) != EOF) {
        putchar(c);
    }

    fclose(file); // soubor po sobě zase zavřeme
}

void art_animate(const char *name, int delay_ms) {
    char path[256];
    snprintf(path, sizeof(path), "%s%s.txt", ART_FOLDER, name);

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "(missing picture: %s)\n", path);
        return;
    }

    char line[256];
    int lines_in_frame = 0; // kolik řádků má snímek, který se právě vypisuje
    int lines_to_go_up = 0; // o kolik řádků se vrátit nahoru, než vypíšeme další snímek

    // Čteme soubor řádek po řádku (fgets přečte jeden řádek, na konci souboru vrátí NULL).
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strncmp(line, FRAME_SEPARATOR, strlen(FRAME_SEPARATOR)) == 0) {
            // Konec snímku: ukážeme ho, chvíli počkáme a další snímek ho pak přepíše.
            fflush(stdout); // pošle text na obrazovku hned, ne až později
            std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
            lines_to_go_up = lines_in_frame;
            lines_in_frame = 0;
            continue;
        }
        if (lines_to_go_up > 0) {
            // "\033[4A" je speciální kód pro terminál: posuň kurzor o 4 řádky nahoru.
            // Další snímek se tak vypíše přes ten předchozí a vypadá to jako pohyb.
            printf("\033[%dA", lines_to_go_up);
            lines_to_go_up = 0;
        }
        // "\033[2K" smaže celý řádek, aby po starém snímku nezůstaly zbytky.
        printf("\033[2K%s", line);
        if (strchr(line, '\n') == NULL) {
            printf("\n"); // poslední řádek souboru nemusí končit Enterem, tak ho doplníme
        }
        lines_in_frame++;
    }

    fflush(stdout);
    fclose(file);
}
