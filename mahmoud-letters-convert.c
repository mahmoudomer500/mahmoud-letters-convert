/* ============================================================
   mahmoud-letters-convert.c
   (Arabic <-> English Keyboard Layout Converter)
   Lightweight C implementation, runs silently in the background.

   Usage (same as yo918/YoussefKey):
     1- Run the exe as Administrator.
     2- Type your text in any layout (even the wrong one).
     3- Select the text (mouse / Ctrl+A).
     4- Press Scroll Lock  to convert the selected text.
     5- Press Ctrl + Q    to exit the program.

   Build (MinGW):
     gcc -O2 -Wall -municode -mwindows YoussefKey.c -o YoussefKey.exe
   ============================================================ */

#include <windows.h>
#include <wchar.h>
#include <stdlib.h>
#include <string.h>

/* ---- Character mapping: physical English key  ->  Arabic output ---- */
typedef struct { wchar_t en; wchar_t ar[2]; } Entry;

static const Entry g_pairs[] =
{
    /* top row letters */
    { L'q', { 0x0636, 0 } }, /* ض */
    { L'w', { 0x0635, 0 } }, /* ص */
    { L'e', { 0x062B, 0 } }, /* ث */
    { L'r', { 0x0642, 0 } }, /* ق */
    { L't', { 0x0641, 0 } }, /* ف */
    { L'y', { 0x063A, 0 } }, /* غ */
    { L'u', { 0x0639, 0 } }, /* ع */
    { L'i', { 0x0647, 0 } }, /* ه */
    { L'o', { 0x062E, 0 } }, /* خ */
    { L'p', { 0x062D, 0 } }, /* ح */
    { L'[', { 0x062C, 0 } }, /* ج */
    { L']', { 0x062F, 0 } }, /* د */
    /* home row */
    { L'a', { 0x0634, 0 } }, /* ش */
    { L's', { 0x0633, 0 } }, /* س */
    { L'd', { 0x064A, 0 } }, /* ي */
    { L'f', { 0x0628, 0 } }, /* ب */
    { L'g', { 0x0644, 0 } }, /* ل */
    { L'h', { 0x0627, 0 } }, /* ا */
    { L'j', { 0x062A, 0 } }, /* ت */
    { L'k', { 0x0646, 0 } }, /* ن */
    { L'l', { 0x0645, 0 } }, /* م */
    { L';', { 0x0643, 0 } }, /* ك */
    { L'\'',{ 0x0637, 0 } }, /* ط */
    /* bottom row */
    { L'z', { 0x0626, 0 } }, /* ئ */
    { L'x', { 0x0621, 0 } }, /* ء */
    { L'c', { 0x0624, 0 } }, /* ؤ */
    { L'v', { 0x0631, 0 } }, /* ر */
    { L'b', { 0x0644, 0x0627 } }, /* لا (two chars) */
    { L'n', { 0x0649, 0 } }, /* ى */
    { L'm', { 0x0629, 0 } }, /* ة */
    { L',', { 0x0648, 0 } }, /* و  (واو) */
    { L'.', { 0x0632, 0 } }, /* ز */
    /* digits -> Arabic-Indic */
    { L'`', { 0x0630, 0 } }, /* ذ */
    { L'0', { 0x0660, 0 } },
    { L'1', { 0x0661, 0 } },
    { L'2', { 0x0662, 0 } },
    { L'3', { 0x0663, 0 } },
    { L'4', { 0x0664, 0 } },
    { L'5', { 0x0665, 0 } },
    { L'6', { 0x0666, 0 } },
    { L'7', { 0x0667, 0 } },
    { L'8', { 0x0668, 0 } },
    { L'9', { 0x0669, 0 } },
    { L'/', { 0x0638, 0 } }, /* ظ */
};

static const int n_entries = (int)(sizeof(g_pairs) / sizeof(g_pairs[0]));

/* ---- Reverse table: Arabic char -> English char ---- */
typedef struct { wchar_t ar; wchar_t en; } ArEn;
static ArEn g_ar_en[128];
static int g_n_ar = 0;

static void build_ar_en(void)
{
    int i;
    for (i = 0; i < n_entries; i++)
    {
        if (g_pairs[i].ar[1] == 0) /* skip the multi-char "لا" entry */
        {
            g_ar_en[g_n_ar].ar = g_pairs[i].ar[0];
            g_ar_en[g_n_ar].en = g_pairs[i].en;
            g_n_ar++;
        }
    }
    /* English digits (Arabic text usually holds Arabic-Indic) -> Arabic first */
    const wchar_t ar_digs[10] = { 0x0660,0x0661,0x0662,0x0663,0x0664,
                                  0x0665,0x0666,0x0667,0x0668,0x0669 };
    for (i = 0; i < 10; i++)
    {
        g_ar_en[g_n_ar].ar = ar_digs[i];
        g_ar_en[g_n_ar].en = (wchar_t)(L'0' + i);
        g_n_ar++;
    }
}

static wchar_t ar_to_en(wchar_t c)
{
    int i;
    for (i = 0; i < g_n_ar; i++)
        if (g_ar_en[i].ar == c) return g_ar_en[i].en;
    return c;
}

/* en_to_ar returns number of output chars written into out[] */
static size_t en_to_ar(wchar_t c, wchar_t out[2])
{
    int i;
    /* fold to lowercase so uppercase letters also convert cleanly */
    if (c >= L'A' && c <= L'Z') c += L'a' - L'A';
    for (i = 0; i < n_entries; i++)
    {
        if (g_pairs[i].en == c)
        {
            out[0] = g_pairs[i].ar[0];
            if (g_pairs[i].ar[1])
            {
                out[1] = g_pairs[i].ar[1];
                return 2;
            }
            return 1;
        }
    }
    out[0] = c;
    return 1;
}

/* ---- Clipboard helpers ---- */
static wchar_t *get_clip_text(void)
{
    wchar_t *copy = NULL;
    if (!OpenClipboard(NULL)) return NULL;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    wchar_t *p = (wchar_t*)GlobalLock(h);
    if (p)
    {
        size_t n = wcslen(p);
        copy = (wchar_t*)malloc((n + 1) * sizeof(wchar_t));
        if (copy) wcscpy(copy, p);
        GlobalUnlock(h);
    }
    CloseClipboard();
    return copy;
}

static void set_clip_text(const wchar_t *txt)
{
    if (!OpenClipboard(NULL)) return;
    EmptyClipboard();
    size_t bytes = (wcslen(txt) + 1) * sizeof(wchar_t);
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (h)
    {
        void *dst = GlobalLock(h);
        if (dst)
        {
            memcpy(dst, txt, bytes);
            GlobalUnlock(h);
        }
        SetClipboardData(CF_UNICODETEXT, h);
    }
    CloseClipboard();
}

/* ---- Synthetic keystrokes ---- */
static void send_key(WORD vk, BOOL down)
{
    INPUT in;
    memset(&in, 0, sizeof(in));
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    if (!down) in.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &in, sizeof(in));
}

static void send_ctrl(BYTE letter)
{
    send_key(VK_CONTROL, TRUE);
    send_key(letter, TRUE);
    send_key(letter, FALSE);
    send_key(VK_CONTROL, FALSE);
}

/* ---- The actual conversion of the current selection ---- */
static void convert_selection(void)
{
    send_ctrl('C');          /* copy selection           */
    Sleep(80);               /* let the copy settle      */

    wchar_t *src = get_clip_text();
    if (!src) return;

    size_t len = wcslen(src);
    int has_arabic = 0;
    {
        size_t i;
        for (i = 0; i < len; i++)
            if (src[i] >= 0x0621 && src[i] <= 0x064A) { has_arabic = 1; break; }
    }

    size_t cap = len * 2 + 16;
    wchar_t *out = (wchar_t*)malloc(cap * sizeof(wchar_t));
    size_t o = 0;
    size_t i;
    for (i = 0; i < len && o + 2 < cap; i++)
    {
        wchar_t c = src[i];
        if (has_arabic)
        {
            out[o++] = ar_to_en(c);      /* Arabic -> English */
        }
        else
        {
            wchar_t b[2];
            size_t k = en_to_ar(c, b);
            out[o++] = b[0];
            if (k == 2) out[o++] = b[1]; /* English -> Arabic */
        }
    }
    out[o] = L'\0';
    free(src);

    set_clip_text(out);
    free(out);

    send_ctrl('V');          /* paste converted text back */
}

/* ---- Configurable hotkey ----
   The trigger key is read from mahmoud-letters-convert.ini (next to the exe):
       [Hotkey]
       Key=CapsLock
   Default is Caps Lock (single tap). You can use a friendly name or a
   numeric VK code (decimal or 0x-hex), e.g. Key=0x2D  or  Key=F8.
   --------------------------------------------------------------------- */
static BYTE g_trigger;

typedef struct { const wchar_t *name; BYTE vk; } KeyName;
static const KeyName g_key_names[] =
{
    { L"capslock",  0x14 },
    { L"scrolllock",0x91 },
    { L"tab",       0x09 },
    { L"home",      0x24 },
    { L"end",       0x23 },
    { L"pgup",      0x21 },
    { L"pgdn",      0x22 },
    { L"insert",    0x2D },
    { L"delete",    0x2E },
    { L"space",     0x20 },
    { L"enter",     0x0D },
    { L"backspace", 0x08 },
    { L"rightctrl", 0xA3 },
    { L"leftctrl",  0xA2 },
};

static BYTE parse_key(const wchar_t *s)
{
    size_t i;
    if (!s) return VK_CAPITAL;

    /* numeric VK code (decimal or 0x-hex) */
    {
        wchar_t *end = NULL;
        unsigned long v = wcstoul(s, &end, 0);
        if (end && *end == L'\0' && v <= 255) return (BYTE)v;
    }

    /* friendly names */
    if (s[0] == L'F') /* F1..F24 */
    {
        unsigned long n = wcstoul(s + 1, NULL, 10);
        if (n >= 1 && n <= 24) return (BYTE)(VK_F1 + (n - 1));
    }
    for (i = 0; i < sizeof(g_key_names)/sizeof(g_key_names[0]); i++)
        if (_wcsicmp(s, g_key_names[i].name) == 0) return g_key_names[i].vk;

    return VK_CAPITAL; /* unknown -> fall back to default */
}

static BYTE load_trigger(void)
{
    wchar_t exe[MAX_PATH], ini[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
    while (n > 0 && exe[n - 1] != L'\\') n--;
    wcscpy(ini, exe);
    if (n > 0) wcscpy(ini + n, L"mahmoud-letters-convert.ini");
    wchar_t val[48] = { 0 };
    GetPrivateProfileStringW(L"Hotkey", L"Key", L"CapsLock", val, 48, ini);
    return parse_key(val);
}

/* ---- Low level keyboard hook ---- */
static volatile BOOL g_quitting = FALSE;

static LRESULT CALLBACK low_level_proc(INT code, WPARAM wParam, LPARAM lParam)
{
    if (g_quitting) return CallNextHookEx(NULL, code, wParam, lParam);

    if (code == HC_ACTION)
    {
        KBDLLHOOKSTRUCT *k = (KBDLLHOOKSTRUCT*)lParam;

        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)
        {
            /* Ctrl+Q -> quit */
            if (k->vkCode == 'Q' && (GetAsyncKeyState(VK_CONTROL) & 0x8000))
            {
                g_quitting = TRUE;
                PostQuitMessage(0);
                return 1;
            }

            /* trigger (default: Caps Lock) -> convert selected text */
            if (k->vkCode == g_trigger)
            {
                convert_selection();
                return 1;
            }
        }
    }
    return CallNextHookEx(NULL, code, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR cmd, int nShow)
{
    (void)hInst; (void)hPrev; (void)cmd; (void)nShow;

    g_trigger = load_trigger();
    build_ar_en();

    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, low_level_proc,
                                   GetModuleHandleW(NULL), 0);
    if (!hook) return 1;

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(hook);
    return 0;
}