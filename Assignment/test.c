#include <stdio.h>
#include <string.h>
#include <wchar.h>  // Required for wide character functions (wchar_t, wcslen)
#include <locale.h> // Required for setlocale
#include <stdlib.h> // Required for mbstowcs, malloc, free

// We increase the size of our alphabet to handle common Unicode characters (BMP)
#define NO_OF_WIDE_CHARS 65536

// A utility function to get maximum of two integers
int max(int a, int b) { return (a > b) ? a : b; }

// The preprocessing function for Boyer Moore's, adapted for wchar_t
void badCharHeuristic_wide(const wchar_t* str, int size, int badchar[NO_OF_WIDE_CHARS]) {
    // Initialize all occurrences as -1
    for (int i = 0; i < NO_OF_WIDE_CHARS; i++) {
        badchar[i] = -1;
    }

    // Fill the actual value of last occurrence of a character
    for (int i = 0; i < size; i++) {
        // Use the wide character directly as an index
        if (str[i] < NO_OF_WIDE_CHARS) {
            badchar[str[i]] = i;
        }
    }
}

/* A pattern searching function, adapted for wchar_t */
void search_wide(const wchar_t* txt, const wchar_t* pat) {
    int m = wcslen(pat); // Use wcslen for wide strings
    int n = wcslen(txt);

    // Use a static array for simplicity, but malloc is better for large tables
    static int badchar[NO_OF_WIDE_CHARS];

    badCharHeuristic_wide(pat, m, badchar);

    int s = 0; // s is the shift in terms of number of characters
    while (s <= (n - m)) {
        int j = m - 1;

        while (j >= 0 && pat[j] == txt[s + j]) {
            j--;
        }

        if (j < 0) {
            // The result is the shift in characters, not bytes.
            printf("\n pattern occurs at character shift = %d", s);

            // Shift pattern
            if (s + m < n) {
                wchar_t next_char = txt[s + m];
                int shift = m - (next_char < NO_OF_WIDE_CHARS ? badchar[next_char] : -1);
                s += shift;
            } else {
                s += 1;
            }
        } else {
            wchar_t bad_char = txt[s + j];
            int shift = j - (bad_char < NO_OF_WIDE_CHARS ? badchar[bad_char] : -1);
            s += max(1, shift);
        }
    }
}

/* Driver program to test above function */
int main() {
    // IMPORTANT: Set the locale to make the program UTF-8 aware.
    setlocale(LC_ALL, "");

    // Original UTF-8 strings
    char utf8_txt[] = "你好世界，这是一个世界性的测试"; // "Hello world, this is a worldwide test"
    char utf8_pat[] = "世界"; // "world"

    // --- Conversion from UTF-8 char* to wchar_t* ---

    // 1. Allocate memory for wide character strings
    size_t txt_len = strlen(utf8_txt) + 1;
    size_t pat_len = strlen(utf8_pat) + 1;
    wchar_t* wide_txt = (wchar_t*)malloc(txt_len * sizeof(wchar_t));
    wchar_t* wide_pat = (wchar_t*)malloc(pat_len * sizeof(wchar_t));

    if (!wide_txt || !wide_pat) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // 2. Perform the conversion
    mbstowcs(wide_txt, utf8_txt, txt_len);
    mbstowcs(wide_pat, utf8_pat, pat_len);

    // --- Run the search ---
    printf("Searching for pattern: '%s' in text: '%s'\n", utf8_pat, utf8_txt);
    search_wide(wide_txt, wide_pat);
    printf("\n");


    // --- Free the allocated memory ---
    free(wide_txt);
    free(wide_pat);

    return 0;
}