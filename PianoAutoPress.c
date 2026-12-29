#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void key(WORD vk, DWORD up) {
    INPUT i = {0};
    i.type = INPUT_KEYBOARD;
    i.ki.wScan = MapVirtualKeyA(vk, MAPVK_VK_TO_VSC); /* games read scan codes */
    i.ki.dwFlags = KEYEVENTF_SCANCODE | up;
    SendInput(1, &i, sizeof i);
}

static void tap(char c) {
    SHORT k = VkKeyScanA(c);
    if (k == -1) return;
    int shift = k & 0x100;
    if (shift) key(VK_SHIFT, 0);
    key(LOBYTE(k), 0);
    Sleep(20);
    key(LOBYTE(k), KEYEVENTF_KEYUP);
    if (shift) key(VK_SHIFT, KEYEVENTF_KEYUP);
}

static int f6(void) { return GetAsyncKeyState(VK_F6) & 0x8000; }
static void release(void) { while (f6()) Sleep(10); }

int main(void) {
    static char song[4000], num[32];
    for (;;) {
        printf("\nType your keys (example: q e s e i e), then press Enter:\n> ");
        if (!fgets(song, sizeof song, stdin)) return 0;
        song[strcspn(song, "\r\n")] = 0;
        printf("Milliseconds between notes (Enter = 250): ");
        if (!fgets(num, sizeof num, stdin)) return 0;
        int ms = atoi(num);
        if (ms < 10 || ms > 5000) ms = 250;

        printf("Click on Roblox, then press F6. It plays ONE time. F6 again = stop.\n");
        while (!f6()) Sleep(10);
        release();

        int chord = 0, stop = 0;
        for (char *p = song; *p && !stop; p++) {
            if (*p == ' ') continue;
            if (*p == '[') { chord = 1; continue; }
            if (*p == ']') chord = 0;
            else if (*p != '-') tap(*p); /* '-' is a rest */
            if (chord) continue;
            for (int t = 0; t < ms && !stop; t += 10) { Sleep(10); stop = f6() != 0; }
        }
        release();
        printf(stop ? "Stopped.\n" : "Done.\n");
    }
}
