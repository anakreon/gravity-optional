#pragma once

// Vypíše ASCII obrázek ze souboru art/<name>.txt.
// Například art_print("keycard") vypíše art/keycard.txt.
void art_print(const char *name);

// Přehraje animaci ze souboru art/<name>.txt.
// Snímky (jednotlivé obrázky) jsou v souboru oddělené řádkem "=== FRAME ===".
// delay_ms = jak dlouho (v milisekundách) zůstane každý snímek na obrazovce.
void art_animate(const char *name, int delay_ms);
