#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/library.h"
#include "../include/search.h"
#include "../include/sort.h"
#include "../include/recommendation.h"
#include "../include/string_matching.h"
#include "../include/graph.h"
#include "../include/benchmark.h"


/* =========================================================
   LIBRACORE BABY-PINK + MAROON THEME
   ========================================================= */
#define COLOR_BG            RGB(255, 245, 248)
#define COLOR_MAROON        RGB(128, 28, 58)
#define COLOR_DARK          RGB(112, 25, 52)
#define COLOR_SIDEBAR_PILL  RGB(148, 44, 74)
#define COLOR_ACTIVE_NAV    RGB(252, 224, 234)
#define COLOR_PINK          RGB(252, 220, 230)
#define COLOR_SOFT_PINK     RGB(255, 238, 244)
#define COLOR_SELECT_PINK   RGB(246, 188, 214)
#define COLOR_SECONDARY     RGB(178, 108, 134)
#define COLOR_SECONDARY_DK  RGB(150, 84, 110)
#define COLOR_WHITE         RGB(255, 255, 255)
#define COLOR_TEXT          RGB(82, 30, 48)
#define COLOR_TITLE         RGB(116, 18, 48)
#define COLOR_MUTED         RGB(145, 92, 110)
#define COLOR_BORDER        RGB(244, 194, 210)
#define COLOR_INPUT_BORDER  RGB(190, 165, 175)
#define COLOR_ONLINE        RGB(48, 214, 106)

#define WIN_CLIENT_W        1280
#define WIN_CLIENT_H        740
#define SIDEBAR_W           248

#define SEARCH_PLACEHOLDER  "Search by title, author, genre, keyword or ID..."

#define MAX_FAVORITES       256
#define MAX_BORROWED        256
#define MAX_RECENT          10
#define MAX_DISPLAY_BOOKS   2048


/* =========================================================
   CONTROL IDS
   ========================================================= */
/* 11 Sidebar Navigation Items */
#define ID_DASHBOARD        101
#define ID_BROWSE           102
#define ID_SEARCH_PAGE      103
#define ID_RECOMMEND        104
#define ID_FAVORITES        105
#define ID_BORROWED         106
#define ID_HISTORY          107
#define ID_RECENT           108
#define ID_ALGORITHMS       109
#define ID_BENCHMARK        110
#define ID_SCENARIOS        111

/* Dashboard & Smart Search */
#define ID_SEARCH_BOX       201
#define ID_SEARCH_BUTTON    202
#define ID_SHOW_ALL         203
#define ID_TOP_RATED        204
#define ID_SEARCH_FIELD     205
#define ID_SEARCH_ALGO      206

/* Browse Filters & Sorting */
#define ID_GENRE_COMBO      210
#define ID_RATING_COMBO     211
#define ID_AVAIL_COMBO      212
#define ID_SORT_FIELD       213
#define ID_SORT_ALGO        214
#define ID_APPLY_SORT       215
#define ID_BROWSE_RESET     216

/* Banner Actions */
#define ID_BANNER_ACTION    220

/* Book List & Book Details 4 Buttons */
#define ID_BOOK_LIST        230
#define ID_ADD_HISTORY      231
#define ID_ADD_FAVORITE     232
#define ID_FIND_SIMILAR     233
#define ID_BORROW_BOOK      234

/* Algorithm Lab */
#define ID_LAB_MERGE        301
#define ID_LAB_QUICK        302
#define ID_LAB_ITER_BIN     303
#define ID_LAB_REC_BIN      304
#define ID_LAB_KMP          305
#define ID_LAB_RABIN        306
#define ID_LAB_DIJKSTRA     307

/* Benchmarks & Scenarios */
#define ID_RUN_BENCHMARK    401
#define ID_SCEN_NORMAL      402
#define ID_SCEN_CAPACITY    403
#define ID_SCEN_STRESS      404
#define ID_CAP_LIMIT_COMBO  405


/* =========================================================
   DATA STRUCTURES
   ========================================================= */
typedef struct
{
    int favorites[MAX_FAVORITES];
    int favoriteCount;

    int borrowed[MAX_BORROWED];
    int borrowedCount;

    int recent[MAX_RECENT];
    int recentCount;
} UserSession;

typedef struct
{
    char name[64];
    char purpose[160];
    char inputSize[64];
    char execTime[64];
    char timeComplex[64];
    char spaceComplex[64];
    char status[64];
    char resultText[1024];
} AlgoLabReport;

typedef struct
{
    int size;
    double mergeMs;
    double quickMs;
    char winner[32];
} BenchmarkRow;

typedef struct
{
    char title[96];
    char status[64];
    char datasetInfo[64];
    char algorithmInfo[96];
    char execTime[64];
    char details[1200];
} ScenarioReport;

typedef struct
{
    int cw, ch;
    int contentX, contentW, contentRight;
    int sidebarPillY;
    int bookArtX, bookArtY;

    int statY, statH, statW, statX[3];

    int midCardY, midCardH;
    int inputBoxX, inputBoxY, inputBoxW, inputBoxH;
    int dashSearchX, dashAllX, dashTopX, dashBtnY, dashBtnH;
    int smartSearchX, smartAllX;

    int bottomY, bottomH;
    int leftX, leftW;
    int listBorderX, listBorderY, listBorderW, listBorderH;
    int listX, listY, listW, listH;

    int rightX, rightW;
    int detBtnW, detBtnH, detBtnX1, detBtnX2, detBtnY1, detBtnY2;
} Layout;


/* =========================================================
   GLOBAL STATE
   ========================================================= */
Book *books = NULL;
int bookCount = 0;

char uniqueGenres[64][40];
int uniqueGenreCount = 0;

User currentUser;
UserSession session = {0};

/* Current Listbox backing metadata */
int displayBookIndices[MAX_DISPLAY_BOOKS];
int displayScores[MAX_DISPLAY_BOOKS];
char displayReasons[MAX_DISPLAY_BOOKS][256];
int displayCount = 0;

int selectedBookIndex = -1;
int selectedDisplayPos = -1;
int activeNavId = ID_DASHBOARD;
int searchPlaceholderActive = 1;
int suppressRecentTrack = 0;

/* Page text */
char currentPageTitle[128] = "Digital Library Dashboard";
char currentPageSubtitle[200] = "Search | Discover | Read | Recommend";
char midBannerTitle[128] = "Search Library";
char midBannerInfo[256] = "";
char listHeaderTitle[128] = "Library Collection";
char detailsStatusText[256] = "Select a book from the list to view details.";

/* Lab / Benchmark / Scenario state */
AlgoLabReport labReport;
int labHasResult = 0;

BenchmarkRow benchRows[5];
int benchHasRun = 0;

ScenarioReport scenReport;
int scenHasResult = 0;

/* Window & Control Handles */
HWND mainWindow = NULL;
HWND searchBox = NULL;
HWND searchFieldCombo = NULL;
HWND searchAlgoCombo = NULL;
HWND genreCombo = NULL;
HWND ratingCombo = NULL;
HWND availCombo = NULL;
HWND sortFieldCombo = NULL;
HWND sortAlgoCombo = NULL;
HWND capLimitCombo = NULL;
HWND bookList = NULL;

/* Fonts & Brushes */
HFONT fontBrand, fontTitle, fontSubtitle, fontStatNum;
HFONT fontHeading, fontBold, fontNormal, fontSmall, fontMono;
HBRUSH backgroundBrush, maroonBrush, pinkBrush, softPinkBrush, whiteBrush;


/* =========================================================
   BASIC STRING & SESSION UTILITIES
   ========================================================= */
void setFont(HWND control, HFONT font)
{
    if (control) SendMessage(control, WM_SETFONT, (WPARAM)font, TRUE);
}

void lowerCopy(const char *src, char *dst, int size)
{
    int i = 0;
    while (src[i] != '\0' && i < size - 1)
    {
        char c = src[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c + ('a' - 'A'));
        dst[i++] = c;
    }
    dst[i] = '\0';
}

int containsText(const char *text, const char *query)
{
    char lt[400], lq[200];
    lowerCopy(text, lt, sizeof(lt));
    lowerCopy(query, lq, sizeof(lq));
    return strstr(lt, lq) != NULL;
}

void formatKeywordsPretty(const char *src, char *dst, int size)
{
    int out = 0;
    for (int i = 0; src[i] != '\0' && out < size - 6; i++)
    {
        if (src[i] == ',' || src[i] == ';')
        {
            while (out > 0 && dst[out - 1] == ' ') out--;
            dst[out++] = ' ';
            dst[out++] = '|';
            dst[out++] = ' ';
            while (src[i + 1] == ' ') i++;
        }
        else
        {
            dst[out++] = src[i];
        }
    }
    dst[out] = '\0';
}

void getSearchQuery(char *buf, int size)
{
    if (searchPlaceholderActive)
    {
        buf[0] = '\0';
        return;
    }
    GetWindowText(searchBox, buf, size);
}

void resetSearchPlaceholder(void)
{
    searchPlaceholderActive = 1;
    SetWindowText(searchBox, SEARCH_PLACEHOLDER);
    InvalidateRect(searchBox, NULL, TRUE);
}

void collectUniqueGenres(void)
{
    uniqueGenreCount = 0;
    for (int i = 0; i < bookCount && uniqueGenreCount < 64; i++)
    {
        int found = 0;
        for (int j = 0; j < uniqueGenreCount; j++)
        {
            if (strcmp(uniqueGenres[j], books[i].genre) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            snprintf(uniqueGenres[uniqueGenreCount], sizeof(uniqueGenres[uniqueGenreCount]), "%s", books[i].genre);
            uniqueGenreCount++;
        }
    }
}

int findBookIndexById(int id)
{
    for (int i = 0; i < bookCount; i++)
    {
        if (books[i].id == id) return i;
    }
    return -1;
}

int isBookInHistory(int id)
{
    for (int i = 0; i < currentUser.historyCount; i++)
        if (currentUser.history[i] == id) return 1;
    return 0;
}

int isBookFavorite(int id)
{
    for (int i = 0; i < session.favoriteCount; i++)
        if (session.favorites[i] == id) return 1;
    return 0;
}

int isBookBorrowedByUser(int id)
{
    for (int i = 0; i < session.borrowedCount; i++)
        if (session.borrowed[i] == id) return 1;
    return 0;
}

void recordRecentlyViewed(int id)
{
    if (id <= 0) return;

    int existing = -1;
    for (int i = 0; i < session.recentCount; i++)
    {
        if (session.recent[i] == id)
        {
            existing = i;
            break;
        }
    }

    if (existing != -1)
    {
        for (int i = existing; i > 0; i--)
            session.recent[i] = session.recent[i - 1];
        session.recent[0] = id;
    }
    else
    {
        int limit = (session.recentCount < MAX_RECENT) ? session.recentCount : (MAX_RECENT - 1);
        for (int i = limit; i > 0; i--)
            session.recent[i] = session.recent[i - 1];
        session.recent[0] = id;
        if (session.recentCount < MAX_RECENT) session.recentCount++;
    }
}

int isFullWidthPage(int navId)
{
    return (navId == ID_ALGORITHMS || navId == ID_BENCHMARK || navId == ID_SCENARIOS);
}


/* =========================================================
   KEYWORD TOKENIZER & SIMILARITY SCORING (FEATURE 2 & 8)
   ========================================================= */
int extractKeywords(const char *kwStr, char tokens[][40], int maxTokens)
{
    char lower[400];
    lowerCopy(kwStr, lower, sizeof(lower));

    int count = 0;
    int len = (int)strlen(lower);
    int i = 0;

    while (i < len && count < maxTokens)
    {
        while (i < len && (lower[i] == ' ' || lower[i] == ',' || lower[i] == ';' || lower[i] == '\t'))
            i++;
        if (i >= len) break;

        int t = 0;
        while (i < len && lower[i] != ',' && lower[i] != ';' && lower[i] != ' ' && t < 38)
        {
            tokens[count][t++] = lower[i++];
        }
        tokens[count][t] = '\0';

        if (t >= 3) count++;
    }
    return count;
}

int computeSimilarityScore(const Book *base, const Book *cand, char *reasonOut, int reasonSize)
{
    int score = 0;
    int sameGenre = (strcmp(base->genre, cand->genre) == 0);
    if (sameGenre) score += 5;

    char kwA[16][40], kwB[16][40];
    int nA = extractKeywords(base->keywords, kwA, 16);
    int nB = extractKeywords(cand->keywords, kwB, 16);

    char sharedBuf[160] = "";
    int sharedCount = 0;

    for (int i = 0; i < nA; i++)
    {
        for (int j = 0; j < nB; j++)
        {
            if (strcmp(kwA[i], kwB[j]) == 0)
            {
                score += 2;
                if (sharedCount < 3)
                {
                    if (sharedCount > 0) strncat(sharedBuf, ", ", sizeof(sharedBuf) - strlen(sharedBuf) - 1);
                    strncat(sharedBuf, "\"", sizeof(sharedBuf) - strlen(sharedBuf) - 1);
                    strncat(sharedBuf, kwA[i], sizeof(sharedBuf) - strlen(sharedBuf) - 1);
                    strncat(sharedBuf, "\"", sizeof(sharedBuf) - strlen(sharedBuf) - 1);
                }
                sharedCount++;
                break;
            }
        }
    }

    float diff = base->rating - cand->rating;
    if (diff < 0.0f) diff = -diff;
    int closeRating = (diff <= 0.5001f);
    if (closeRating) score += 1;

    /* Build human-readable explanation */
    snprintf(reasonOut, reasonSize, "Score %d: ", score);
    int parts = 0;
    if (sameGenre)
    {
        strncat(reasonOut, "Same genre", reasonSize - strlen(reasonOut) - 1);
        parts++;
    }
    if (sharedCount > 0)
    {
        if (parts > 0) strncat(reasonOut, " + ", reasonSize - strlen(reasonOut) - 1);
        strncat(reasonOut, "shared keywords ", reasonSize - strlen(reasonOut) - 1);
        strncat(reasonOut, sharedBuf, reasonSize - strlen(reasonOut) - 1);
        parts++;
    }
    if (closeRating)
    {
        if (parts > 0) strncat(reasonOut, " + ", reasonSize - strlen(reasonOut) - 1);
        strncat(reasonOut, "similar rating", reasonSize - strlen(reasonOut) - 1);
        parts++;
    }
    if (parts == 0)
    {
        strncat(reasonOut, "related collection pick", reasonSize - strlen(reasonOut) - 1);
    }

    return score;
}


/* =========================================================
   ADVANCED SORTING (FEATURE 3 - MERGE SORT & QUICK SORT)
   ========================================================= */
/* sortMode: 0=Title A-Z, 1=Title Z-A, 2=Rating High-Low, 3=Rating Low-High, 4=Book ID, 5=Genre */
int compareBooksMode(const Book *a, const Book *b, int sortMode)
{
    switch (sortMode)
    {
        case 0: return _stricmp(a->title, b->title);
        case 1: return _stricmp(b->title, a->title);
        case 2:
            if (a->rating > b->rating) return -1;
            if (a->rating < b->rating) return 1;
            return _stricmp(a->title, b->title);
        case 3:
            if (a->rating < b->rating) return -1;
            if (a->rating > b->rating) return 1;
            return _stricmp(a->title, b->title);
        case 4: return a->id - b->id;
        case 5:
        {
            int g = _stricmp(a->genre, b->genre);
            return (g != 0) ? g : _stricmp(a->title, b->title);
        }
    }
    return 0;
}

void mergeModeHelper(Book *arr, Book *tmp, int l, int m, int r, int mode)
{
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r)
    {
        if (compareBooksMode(&arr[i], &arr[j], mode) <= 0)
            tmp[k++] = arr[i++];
        else
            tmp[k++] = arr[j++];
    }
    while (i <= m) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (int x = l; x <= r; x++) arr[x] = tmp[x];
}

void mergeSortModeRec(Book *arr, Book *tmp, int l, int r, int mode)
{
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortModeRec(arr, tmp, l, m, mode);
    mergeSortModeRec(arr, tmp, m + 1, r, mode);
    mergeModeHelper(arr, tmp, l, m, r, mode);
}

void quickSortModeRec(Book *arr, int low, int high, int mode)
{
    if (low >= high) return;
    Book pivot = arr[low + (high - low) / 2];
    int i = low, j = high;
    while (i <= j)
    {
        while (compareBooksMode(&arr[i], &pivot, mode) < 0) i++;
        while (compareBooksMode(&arr[j], &pivot, mode) > 0) j--;
        if (i <= j)
        {
            Book t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
            i++;
            j--;
        }
    }
    if (low < j) quickSortModeRec(arr, low, j, mode);
    if (i < high) quickSortModeRec(arr, i, high, mode);
}

double sortBooksArray(Book *arr, int n, int sortMode, int useQuick)
{
    clock_t start = clock();

    if (n > 1)
    {
        if (sortMode == 0)
        {
            /* Directly reuse project's backend mergeSort / quickSort */
            if (useQuick) quickSort(arr, 0, n - 1);
            else mergeSort(arr, 0, n - 1);
        }
        else if (sortMode == 1)
        {
            /* Reuse backend sort, then reverse for Z-A */
            if (useQuick) quickSort(arr, 0, n - 1);
            else mergeSort(arr, 0, n - 1);
            for (int i = 0; i < n / 2; i++)
            {
                Book t = arr[i];
                arr[i] = arr[n - 1 - i];
                arr[n - 1 - i] = t;
            }
        }
        else
        {
            if (useQuick)
            {
                quickSortModeRec(arr, 0, n - 1, sortMode);
            }
            else
            {
                Book *tmp = malloc(n * sizeof(Book));
                if (tmp)
                {
                    mergeSortModeRec(arr, tmp, 0, n - 1, sortMode);
                    free(tmp);
                }
            }
        }
    }

    return ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;
}


/* =========================================================
   RESPONSIVE LAYOUT CALCULATION
   ========================================================= */
void computeLayout(int cw, int ch, Layout *L)
{
    if (cw < 1020) cw = 1020;
    if (ch < 660) ch = 660;

    int pad = 24;
    int statGap = 18;
    int cardGap = 18;

    L->cw = cw;
    L->ch = ch;

    L->contentX = SIDEBAR_W + pad;
    L->contentW = cw - L->contentX - pad;
    L->contentRight = L->contentX + L->contentW;

    L->sidebarPillY = ch - 54;
    if (L->sidebarPillY < 556) L->sidebarPillY = 556;

    L->bookArtX = L->contentRight - 174;
    L->bookArtY = 8;

    /* 3 Stat Cards */
    L->statY = 108;
    L->statH = 84;
    L->statW = (L->contentW - 2 * statGap) / 3;
    L->statX[0] = L->contentX;
    L->statX[1] = L->contentX + L->statW + statGap;
    L->statX[2] = L->contentX + 2 * (L->statW + statGap);

    /* Middle Contextual Card */
    L->midCardY = 208;
    L->midCardH = 140;

    L->dashBtnH = 40;
    L->dashBtnY = 276;

    if (activeNavId == ID_SEARCH_PAGE)
    {
        L->smartAllX    = L->contentRight - 16 - 118;
        L->smartSearchX = L->smartAllX - 10 - 122;
        L->inputBoxX    = L->contentX + 18;
        L->inputBoxY    = 252;
        L->inputBoxW    = (L->smartSearchX - 12) - L->inputBoxX;
        L->inputBoxH    = 38;
    }
    else
    {
        /* Dashboard: Search, Show All, Top Rated */
        L->dashTopX    = L->contentRight - 16 - 134;
        L->dashAllX    = L->dashTopX - 10 - 120;
        L->dashSearchX = L->dashAllX - 10 - 120;
        L->inputBoxX   = L->contentX + 18;
        L->inputBoxY   = L->dashBtnY;
        L->inputBoxW   = (L->dashSearchX - 12) - L->inputBoxX;
        L->inputBoxH   = L->dashBtnH;
    }

    /* Bottom Area */
    L->bottomY = 364;
    L->bottomH = ch - L->bottomY - 20;
    if (L->bottomH < 280) L->bottomH = 280;

    L->leftX = L->contentX;
    L->leftW = ((L->contentW - cardGap) * 43) / 100;

    L->listBorderX = L->leftX + 14;
    L->listBorderY = L->bottomY + 58;
    L->listBorderW = L->leftW - 28;
    L->listBorderH = L->bottomH - 72;

    L->listX = L->listBorderX + 4;
    L->listY = L->listBorderY + 4;
    L->listW = L->listBorderW - 8;
    L->listH = L->listBorderH - 8;

    L->rightX = L->leftX + L->leftW + cardGap;
    L->rightW = L->contentRight - L->rightX;

    /* 2x2 Book Details Action Buttons */
    int btnPad = 18;
    int btnGap = 12;
    L->detBtnW = (L->rightW - 2 * btnPad - btnGap) / 2;
    L->detBtnH = 38;
    L->detBtnX1 = L->rightX + btnPad;
    L->detBtnX2 = L->detBtnX1 + L->detBtnW + btnGap;
    L->detBtnY2 = L->bottomY + L->bottomH - 14 - L->detBtnH;
    L->detBtnY1 = L->detBtnY2 - 8 - L->detBtnH;
}

void layoutControls(HWND hwnd)
{
    if (!searchBox || !bookList) return;

    RECT rc;
    GetClientRect(hwnd, &rc);
    Layout L;
    computeLayout(rc.right, rc.bottom, &L);

    /* Search controls */
    MoveWindow(searchBox, L.inputBoxX + 12, L.inputBoxY + 9, L.inputBoxW - 24, 22, TRUE);

    if (activeNavId == ID_SEARCH_PAGE)
    {
        MoveWindow(GetDlgItem(hwnd, ID_SEARCH_BUTTON), L.smartSearchX, 252, 122, 38, TRUE);
        MoveWindow(GetDlgItem(hwnd, ID_SHOW_ALL),      L.smartAllX,    252, 118, 38, TRUE);
        MoveWindow(searchFieldCombo, L.contentX + 74,  304, 170, 240, TRUE);
        MoveWindow(searchAlgoCombo,  L.contentX + 356, 304, 185, 240, TRUE);
    }
    else
    {
        MoveWindow(GetDlgItem(hwnd, ID_SEARCH_BUTTON), L.dashSearchX, L.dashBtnY, 120, L.dashBtnH, TRUE);
        MoveWindow(GetDlgItem(hwnd, ID_SHOW_ALL),      L.dashAllX,    L.dashBtnY, 120, L.dashBtnH, TRUE);
        MoveWindow(GetDlgItem(hwnd, ID_TOP_RATED),     L.dashTopX,    L.dashBtnY, 134, L.dashBtnH, TRUE);
    }

    /* Browse Books 2-row filter + sort toolbar */
    MoveWindow(genreCombo,  L.contentX + 70,  256, 175, 260, TRUE);
    MoveWindow(ratingCombo, L.contentX + 318, 256, 98,  220, TRUE);
    MoveWindow(availCombo,  L.contentX + 492, 256, 122, 220, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_BROWSE_RESET), L.contentRight - 16 - 126, 252, 126, 34, TRUE);

    MoveWindow(sortFieldCombo, L.contentX + 82,  304, 165, 240, TRUE);
    MoveWindow(sortAlgoCombo,  L.contentX + 340, 304, 145, 200, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_APPLY_SORT), L.contentX + 502, 300, 128, 34, TRUE);

    /* Banner single right action button */
    MoveWindow(GetDlgItem(hwnd, ID_BANNER_ACTION), L.contentRight - 18 - 170, 276, 170, 40, TRUE);

    /* Algorithm Lab 2-row button bar */
    int labGap = 10;
    int labW4 = (L.contentW - 36 - 3 * labGap) / 4;
    int labX = L.contentX + 18;
    MoveWindow(GetDlgItem(hwnd, ID_LAB_MERGE),    labX + 0 * (labW4 + labGap), 252, labW4, 38, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_LAB_QUICK),    labX + 1 * (labW4 + labGap), 252, labW4, 38, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_LAB_ITER_BIN), labX + 2 * (labW4 + labGap), 252, labW4, 38, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_LAB_REC_BIN),  labX + 3 * (labW4 + labGap), 252, labW4, 38, TRUE);

    int labW3 = (L.contentW - 36 - 2 * labGap) / 3;
    MoveWindow(GetDlgItem(hwnd, ID_LAB_KMP),      labX + 0 * (labW3 + labGap), 298, labW3, 38, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_LAB_RABIN),    labX + 1 * (labW3 + labGap), 298, labW3, 38, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_LAB_DIJKSTRA), labX + 2 * (labW3 + labGap), 298, labW3, 38, TRUE);

    /* Benchmarks Run button */
    MoveWindow(GetDlgItem(hwnd, ID_RUN_BENCHMARK), L.contentRight - 18 - 220, 274, 220, 42, TRUE);

    /* Scenarios controls */
    int scW = (L.contentW - 36 - 140 - 3 * 12) / 3;
    if (scW < 150) scW = 150;
    MoveWindow(GetDlgItem(hwnd, ID_SCEN_NORMAL),   labX,                    274, scW, 42, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_SCEN_CAPACITY), labX + scW + 12,         274, scW, 42, TRUE);
    MoveWindow(capLimitCombo,                      labX + 2 * scW + 66,     280, 68, 180, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_SCEN_STRESS),   L.contentRight - 18 - scW, 274, scW, 42, TRUE);

    /* Book list & Book Details 4 buttons */
    MoveWindow(bookList, L.listX, L.listY, L.listW, L.listH, TRUE);

    MoveWindow(GetDlgItem(hwnd, ID_ADD_HISTORY),  L.detBtnX1, L.detBtnY1, L.detBtnW, L.detBtnH, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_ADD_FAVORITE), L.detBtnX2, L.detBtnY1, L.detBtnW, L.detBtnH, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_FIND_SIMILAR), L.detBtnX1, L.detBtnY2, L.detBtnW, L.detBtnH, TRUE);
    MoveWindow(GetDlgItem(hwnd, ID_BORROW_BOOK),  L.detBtnX2, L.detBtnY2, L.detBtnW, L.detBtnH, TRUE);
}

void updateDetailsButtonLabels(HWND hwnd)
{
    HWND hHist = GetDlgItem(hwnd, ID_ADD_HISTORY);
    HWND hFav  = GetDlgItem(hwnd, ID_ADD_FAVORITE);
    HWND hBor  = GetDlgItem(hwnd, ID_BORROW_BOOK);

    if (selectedBookIndex >= 0 && selectedBookIndex < bookCount)
    {
        Book *b = &books[selectedBookIndex];
        SetWindowText(hHist, isBookInHistory(b->id) ? "Remove from History" : "Add to Reading History");
        SetWindowText(hFav,  isBookFavorite(b->id)  ? "Remove Favorite"     : "Add to Favorites");

        if (isBookBorrowedByUser(b->id))
            SetWindowText(hBor, "Return Book");
        else if (b->available)
            SetWindowText(hBor, "Borrow Book");
        else
            SetWindowText(hBor, "Unavailable");
    }
    else
    {
        SetWindowText(hHist, "Add to Reading History");
        SetWindowText(hFav,  "Add to Favorites");
        SetWindowText(hBor,  "Borrow Book");
    }

    InvalidateRect(hHist, NULL, FALSE);
    InvalidateRect(hFav,  NULL, FALSE);
    InvalidateRect(hBor,  NULL, FALSE);
}

void updatePageControlVisibility(HWND hwnd)
{
    int isDash   = (activeNavId == ID_DASHBOARD);
    int isBrowse = (activeNavId == ID_BROWSE);
    int isSearch = (activeNavId == ID_SEARCH_PAGE);
    int isRec    = (activeNavId == ID_RECOMMEND);
    int isFav    = (activeNavId == ID_FAVORITES);
    int isBor    = (activeNavId == ID_BORROWED);
    int isHist   = (activeNavId == ID_HISTORY);
    int isRecent = (activeNavId == ID_RECENT);
    int isLab    = (activeNavId == ID_ALGORITHMS);
    int isBench  = (activeNavId == ID_BENCHMARK);
    int isScen   = (activeNavId == ID_SCENARIOS);

    int showBooksView = !isFullWidthPage(activeNavId);
    int showBannerBtn = (isRec || isFav || isBor || isHist || isRecent);

    ShowWindow(searchBox,                          (isDash || isSearch) ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_SEARCH_BUTTON), (isDash || isSearch) ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_SHOW_ALL),      (isDash || isSearch) ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_TOP_RATED),     isDash ? SW_SHOW : SW_HIDE);
    ShowWindow(searchFieldCombo,                   isSearch ? SW_SHOW : SW_HIDE);
    ShowWindow(searchAlgoCombo,                    isSearch ? SW_SHOW : SW_HIDE);

    ShowWindow(genreCombo,                         isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(ratingCombo,                        isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(availCombo,                         isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(sortFieldCombo,                     isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(sortAlgoCombo,                      isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_APPLY_SORT),    isBrowse ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_BROWSE_RESET),  isBrowse ? SW_SHOW : SW_HIDE);

    HWND bannerBtn = GetDlgItem(hwnd, ID_BANNER_ACTION);
    ShowWindow(bannerBtn, showBannerBtn ? SW_SHOW : SW_HIDE);
    if (isRec)         SetWindowText(bannerBtn, "Refresh Picks");
    else if (isFav)    SetWindowText(bannerBtn, "Browse Books");
    else if (isBor)    SetWindowText(bannerBtn, "Return All Books");
    else if (isHist)   SetWindowText(bannerBtn, "Clear History");
    else if (isRecent) SetWindowText(bannerBtn, "Clear Recent");

    ShowWindow(GetDlgItem(hwnd, ID_LAB_MERGE),    isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_QUICK),    isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_ITER_BIN), isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_REC_BIN),  isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_KMP),      isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_RABIN),    isLab ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_LAB_DIJKSTRA), isLab ? SW_SHOW : SW_HIDE);

    ShowWindow(GetDlgItem(hwnd, ID_RUN_BENCHMARK), isBench ? SW_SHOW : SW_HIDE);

    ShowWindow(GetDlgItem(hwnd, ID_SCEN_NORMAL),   isScen ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_SCEN_CAPACITY), isScen ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_SCEN_STRESS),   isScen ? SW_SHOW : SW_HIDE);
    ShowWindow(capLimitCombo,                      isScen ? SW_SHOW : SW_HIDE);

    ShowWindow(bookList,                          showBooksView ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_ADD_HISTORY),  showBooksView ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_ADD_FAVORITE), showBooksView ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_FIND_SIMILAR), showBooksView ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(hwnd, ID_BORROW_BOOK),  showBooksView ? SW_SHOW : SW_HIDE);
}


/* =========================================================
   PURE GDI VECTOR ICON HELPERS
   ========================================================= */
void drawHeartIcon(HDC hdc, int cx, int cy, int s, COLORREF color, int filled)
{
    POINT pts[12] = {
        {cx,                cy - (s * 35) / 100},
        {cx + (s * 35)/100, cy - (s * 85) / 100},
        {cx + (s * 85)/100, cy - (s * 75) / 100},
        {cx + s,            cy - (s * 20) / 100},
        {cx + (s * 78)/100, cy + (s * 28) / 100},
        {cx + (s * 38)/100, cy + (s * 68) / 100},
        {cx,                cy + s},
        {cx - (s * 38)/100, cy + (s * 68) / 100},
        {cx - (s * 78)/100, cy + (s * 28) / 100},
        {cx - s,            cy - (s * 20) / 100},
        {cx - (s * 85)/100, cy - (s * 75) / 100},
        {cx - (s * 35)/100, cy - (s * 85) / 100}
    };

    HPEN pen = CreatePen(PS_SOLID, filled ? 1 : 2, color);
    HBRUSH brush = filled ? CreateSolidBrush(color) : NULL;
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, filled ? (HGDIOBJ)brush : GetStockObject(NULL_BRUSH));

    Polygon(hdc, pts, 12);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    if (brush) DeleteObject(brush);
}

void drawOpenBookIcon(HDC hdc, int cx, int cy, int halfW, int halfH, COLORREF color, int filled)
{
    POINT leftPage[4]  = {{cx - halfW, cy - halfH}, {cx - 1, cy - halfH + 3}, {cx - 1, cy + halfH}, {cx - halfW, cy + halfH - 2}};
    POINT rightPage[4] = {{cx + 1, cy - halfH + 3}, {cx + halfW, cy - halfH}, {cx + halfW, cy + halfH - 2}, {cx + 1, cy + halfH}};

    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HBRUSH brush = filled ? CreateSolidBrush(color) : NULL;
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, filled ? (HGDIOBJ)brush : GetStockObject(NULL_BRUSH));

    Polygon(hdc, leftPage, 4);
    Polygon(hdc, rightPage, 4);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    if (brush) DeleteObject(brush);
}

void drawHomeIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    POINT roof[3] = {{cx, cy - 8}, {cx + 9, cy}, {cx - 9, cy}};
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HBRUSH brush = CreateSolidBrush(color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, brush);
    Polygon(hdc, roof, 3);
    Rectangle(hdc, cx - 6, cy, cx + 7, cy + 8);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(brush);
    DeleteObject(pen);
}

void drawSearchIcon(HDC hdc, int cx, int cy, int r, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Ellipse(hdc, cx - r - 1, cy - r - 1, cx + r - 1, cy + r - 1);
    MoveToEx(hdc, cx + r - 3, cy + r - 3, NULL);
    LineTo(hdc, cx + r + 3, cy + r + 3);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawStarIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    POINT pts[10] = {
        {cx, cy - 8}, {cx + 2, cy - 2}, {cx + 8, cy - 2}, {cx + 3, cy + 1}, {cx + 5, cy + 7},
        {cx, cy + 4}, {cx - 5, cy + 7}, {cx - 3, cy + 1}, {cx - 8, cy - 2}, {cx - 2, cy - 2}
    };
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Polygon(hdc, pts, 10);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawClockIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Ellipse(hdc, cx - 8, cy - 8, cx + 8, cy + 8);
    MoveToEx(hdc, cx, cy - 4, NULL);
    LineTo(hdc, cx, cy);
    LineTo(hdc, cx + 4, cy + 2);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawBookmarkIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    POINT pts[5] = {{cx - 6, cy - 8}, {cx + 6, cy - 8}, {cx + 6, cy + 8}, {cx, cy + 3}, {cx - 6, cy + 8}};
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Polygon(hdc, pts, 5);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawEyeIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Ellipse(hdc, cx - 9, cy - 5, cx + 9, cy + 5);
    Ellipse(hdc, cx - 3, cy - 3, cx + 3, cy + 3);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawCodeIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    MoveToEx(hdc, cx - 4, cy - 4, NULL); LineTo(hdc, cx - 9, cy); LineTo(hdc, cx - 4, cy + 4);
    MoveToEx(hdc, cx + 2, cy - 5, NULL); LineTo(hdc, cx - 2, cy + 5);
    MoveToEx(hdc, cx + 4, cy - 4, NULL); LineTo(hdc, cx + 9, cy); LineTo(hdc, cx + 4, cy + 4);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawChartIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HBRUSH brush = CreateSolidBrush(color);
    RECT b1 = {cx - 8, cy + 1, cx - 5, cy + 7};
    RECT b2 = {cx - 3, cy - 2, cx,     cy + 7};
    RECT b3 = {cx + 2, cy - 5, cx + 5, cy + 7};
    RECT b4 = {cx + 6, cy - 8, cx + 9, cy + 7};
    FillRect(hdc, &b1, brush);
    FillRect(hdc, &b2, brush);
    FillRect(hdc, &b3, brush);
    FillRect(hdc, &b4, brush);
    DeleteObject(brush);
}

void drawGearIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    MoveToEx(hdc, cx, cy - 8, NULL); LineTo(hdc, cx, cy - 5);
    MoveToEx(hdc, cx, cy + 5, NULL); LineTo(hdc, cx, cy + 8);
    MoveToEx(hdc, cx - 8, cy, NULL); LineTo(hdc, cx - 5, cy);
    MoveToEx(hdc, cx + 5, cy, NULL); LineTo(hdc, cx + 8, cy);
    Ellipse(hdc, cx - 5, cy - 5, cx + 6, cy + 6);
    Ellipse(hdc, cx - 2, cy - 2, cx + 3, cy + 3);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawTagIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    POINT pts[5] = {{cx - 8, cy - 8}, {cx - 1, cy - 8}, {cx + 8, cy + 1}, {cx + 1, cy + 8}, {cx - 8, cy - 1}};
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HBRUSH dot = CreateSolidBrush(color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Polygon(hdc, pts, 5);
    SelectObject(hdc, dot);
    Ellipse(hdc, cx - 5, cy - 5, cx - 2, cy - 2);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(dot);
    DeleteObject(pen);
}

void drawInfoIcon(HDC hdc, int cx, int cy, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, 2, color);
    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Ellipse(hdc, cx - 9, cy - 9, cx + 9, cy + 9);
    MoveToEx(hdc, cx, cy - 4, NULL); LineTo(hdc, cx, cy - 3);
    MoveToEx(hdc, cx, cy - 1, NULL); LineTo(hdc, cx, cy + 5);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(pen);
}

void drawBookStackIllustration(HDC hdc, int x, int y)
{
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(158, 72, 102));
    HBRUSH bLight  = CreateSolidBrush(RGB(246, 174, 198));
    HBRUSH bMid    = CreateSolidBrush(RGB(236, 146, 176));
    HBRUSH bDark   = CreateSolidBrush(RGB(214, 114, 148));
    HBRUSH bRibbon = CreateSolidBrush(RGB(176, 82, 116));
    HBRUSH bPage   = CreateSolidBrush(RGB(255, 248, 250));

    HGDIOBJ oldP = SelectObject(hdc, pen);
    HGDIOBJ oldB = SelectObject(hdc, bLight);

    POINT b3Top[4]   = {{x + 18, y + 64}, {x + 122, y + 52}, {x + 146, y + 65}, {x + 42, y + 77}};
    POINT b3Front[4] = {{x + 18, y + 64}, {x + 42,  y + 77}, {x + 42,  y + 89}, {x + 18, y + 76}};
    POINT b3Side[4]  = {{x + 42, y + 77}, {x + 146, y + 65}, {x + 146, y + 77}, {x + 42, y + 89}};
    SelectObject(hdc, bDark);  Polygon(hdc, b3Front, 4);
    SelectObject(hdc, bMid);   Polygon(hdc, b3Top, 4);
    SelectObject(hdc, bPage);  Polygon(hdc, b3Side, 4);

    POINT b2Top[4]   = {{x + 24, y + 46}, {x + 126, y + 34}, {x + 148, y + 47}, {x + 46, y + 59}};
    POINT b2Front[4] = {{x + 24, y + 46}, {x + 46,  y + 59}, {x + 46,  y + 71}, {x + 24, y + 58}};
    POINT b2Side[4]  = {{x + 46, y + 59}, {x + 148, y + 47}, {x + 148, y + 59}, {x + 46, y + 71}};
    SelectObject(hdc, bMid);   Polygon(hdc, b2Front, 4);
    SelectObject(hdc, bLight); Polygon(hdc, b2Top, 4);
    SelectObject(hdc, bPage);  Polygon(hdc, b2Side, 4);

    POINT b1Top[4]   = {{x + 28, y + 28}, {x + 118, y + 16}, {x + 140, y + 29}, {x + 50, y + 41}};
    POINT b1Front[4] = {{x + 28, y + 28}, {x + 50,  y + 41}, {x + 50,  y + 53}, {x + 28, y + 40}};
    POINT b1Side[4]  = {{x + 50, y + 41}, {x + 140, y + 29}, {x + 140, y + 41}, {x + 50, y + 53}};
    SelectObject(hdc, bDark);  Polygon(hdc, b1Front, 4);
    SelectObject(hdc, bLight); Polygon(hdc, b1Top, 4);
    SelectObject(hdc, bPage);  Polygon(hdc, b1Side, 4);

    POINT ribTop[4]  = {{x + 68, y + 22}, {x + 80, y + 21}, {x + 102, y + 34}, {x + 90, y + 35}};
    POINT ribSide[4] = {{x + 90, y + 35}, {x + 102, y + 34}, {x + 102, y + 81}, {x + 90, y + 83}};
    SelectObject(hdc, bRibbon);
    Polygon(hdc, ribTop, 4);
    Polygon(hdc, ribSide, 4);
    Ellipse(hdc, x + 56, y + 5,  x + 84, y + 23);
    Ellipse(hdc, x + 82, y + 7,  x + 110, y + 25);
    Ellipse(hdc, x + 76, y + 14, x + 90, y + 26);

    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(bLight); DeleteObject(bMid); DeleteObject(bDark);
    DeleteObject(bRibbon); DeleteObject(bPage); DeleteObject(pen);

    drawHeartIcon(hdc, x + 6,   y + 26, 6, RGB(224, 126, 158), 1);
    drawHeartIcon(hdc, x + 10,  y + 58, 5, RGB(236, 150, 178), 1);
    drawHeartIcon(hdc, x + 150, y + 18, 6, RGB(224, 126, 158), 1);
    drawHeartIcon(hdc, x + 158, y + 50, 6, RGB(212, 108, 142), 1);
}

void drawTextWithBullets(HDC hdc, int x, int y, const char *text, COLORREF color)
{
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);

    const char *p = text;
    int curX = x;
    HBRUSH dotBrush = CreateSolidBrush(color);
    HPEN dotPen = CreatePen(PS_SOLID, 1, color);

    while (*p != '\0')
    {
        const char *sep = strchr(p, '|');
        int len = sep ? (int)(sep - p) : (int)strlen(p);

        if (len > 0)
        {
            TextOut(hdc, curX, y, p, len);
            SIZE sz = {0};
            GetTextExtentPoint32(hdc, p, len, &sz);
            curX += sz.cx;
        }
        if (!sep) break;

        HGDIOBJ oldB = SelectObject(hdc, dotBrush);
        HGDIOBJ oldP = SelectObject(hdc, dotPen);
        Ellipse(hdc, curX + 4, y + 7, curX + 9, y + 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        curX += 14;
        p = sep + 1;
    }

    DeleteObject(dotBrush);
    DeleteObject(dotPen);
}


/* =========================================================
   OWNER-DRAWN BUTTONS & LISTBOX
   ========================================================= */
void drawSidebarButton(LPDRAWITEMSTRUCT dis)
{
    RECT r = dis->rcItem;
    HDC hdc = dis->hDC;
    int id = (int)dis->CtlID;
    int isActive = (id == activeNavId);
    int pressed = (dis->itemState & ODS_SELECTED) != 0;

    FillRect(hdc, &r, maroonBrush);

    if (isActive || pressed)
    {
        COLORREF fill = isActive ? COLOR_ACTIVE_NAV : COLOR_DARK;
        HBRUSH brush = CreateSolidBrush(fill);
        HPEN pen = CreatePen(PS_SOLID, 1, fill);
        HGDIOBJ oldB = SelectObject(hdc, brush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, r.left + 1, r.top + 1, r.right - 1, r.bottom - 1, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);
        DeleteObject(pen);
        DeleteObject(brush);
    }

    COLORREF fg = isActive ? COLOR_MAROON : COLOR_WHITE;
    int icx = r.left + 24;
    int icy = (r.top + r.bottom) / 2;

    switch (id)
    {
        case ID_DASHBOARD:   drawHomeIcon(hdc, icx, icy, fg); break;
        case ID_BROWSE:      drawOpenBookIcon(hdc, icx, icy, 8, 6, fg, 0); break;
        case ID_SEARCH_PAGE: drawSearchIcon(hdc, icx, icy, 5, fg); break;
        case ID_RECOMMEND:   drawStarIcon(hdc, icx, icy, fg); break;
        case ID_FAVORITES:   drawHeartIcon(hdc, icx, icy, 7, fg, isActive ? 1 : 0); break;
        case ID_BORROWED:    drawBookmarkIcon(hdc, icx, icy, fg); break;
        case ID_HISTORY:     drawClockIcon(hdc, icx, icy, fg); break;
        case ID_RECENT:      drawEyeIcon(hdc, icx, icy, fg); break;
        case ID_ALGORITHMS:  drawCodeIcon(hdc, icx, icy, fg); break;
        case ID_BENCHMARK:   drawChartIcon(hdc, icx, icy, fg); break;
        case ID_SCENARIOS:   drawGearIcon(hdc, icx, icy, fg); break;
    }

    char text[128];
    GetWindowText(dis->hwndItem, text, sizeof(text));

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, fg);
    HGDIOBJ oldFont = SelectObject(hdc, isActive ? fontBold : fontNormal);

    RECT textRect = {r.left + 46, r.top, r.right - 8, r.bottom};
    DrawText(hdc, text, -1, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldFont);
}

void drawActionButton(LPDRAWITEMSTRUCT dis, COLORREF outerBg)
{
    RECT r = dis->rcItem;
    HDC hdc = dis->hDC;
    int id = (int)dis->CtlID;
    int pressed = (dis->itemState & ODS_SELECTED) != 0;

    int isSecondary = (
        id == ID_SHOW_ALL ||
        id == ID_BROWSE_RESET ||
        id == ID_FIND_SIMILAR ||
        id == ID_BANNER_ACTION ||
        id == ID_LAB_QUICK ||
        id == ID_LAB_REC_BIN ||
        id == ID_LAB_RABIN ||
        id == ID_SCEN_CAPACITY
    );

    HBRUSH outerBrush = CreateSolidBrush(outerBg);
    FillRect(hdc, &r, outerBrush);
    DeleteObject(outerBrush);

    COLORREF fill = isSecondary
        ? (pressed ? COLOR_SECONDARY_DK : COLOR_SECONDARY)
        : (pressed ? COLOR_DARK : COLOR_MAROON);

    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, fill);
    HGDIOBJ oldB = SelectObject(hdc, brush);
    HGDIOBJ oldP = SelectObject(hdc, pen);

    RoundRect(hdc, r.left, r.top, r.right, r.bottom, 12, 12);

    SelectObject(hdc, oldP);
    SelectObject(hdc, oldB);
    DeleteObject(pen);
    DeleteObject(brush);

    char text[256];
    GetWindowText(dis->hwndItem, text, sizeof(text));

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, COLOR_WHITE);
    HGDIOBJ oldFont = SelectObject(hdc, fontBold);
    DrawText(hdc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, oldFont);
}

void drawBookListItem(LPDRAWITEMSTRUCT dis)
{
    if (dis->itemID == (UINT)-1) return;

    HDC hdc = dis->hDC;
    RECT r = dis->rcItem;
    int selected = (dis->itemState & ODS_SELECTED) != 0;

    HBRUSH bg = CreateSolidBrush(selected ? COLOR_SELECT_PINK : COLOR_WHITE);
    FillRect(hdc, &r, bg);
    DeleteObject(bg);

    char label[320] = "";
    SendMessage(dis->hwndItem, LB_GETTEXT, dis->itemID, (LPARAM)label);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, COLOR_TEXT);
    HGDIOBJ oldFont = SelectObject(hdc, selected ? fontBold : fontNormal);

    RECT tr = {r.left + 10, r.top, r.right - 8, r.bottom};
    DrawText(hdc, label, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, oldFont);
}


/* =========================================================
   DISPLAY LIST MANAGEMENT
   ========================================================= */
void clearDisplayList(void)
{
    displayCount = 0;
    SendMessage(bookList, LB_RESETCONTENT, 0, 0);
}

void addDisplayBook(int bookIdx, int score, const char *reason)
{
    if (displayCount >= MAX_DISPLAY_BOOKS || bookIdx < 0 || bookIdx >= bookCount) return;

    int pos = displayCount++;
    displayBookIndices[pos] = bookIdx;
    displayScores[pos] = score;
    snprintf(displayReasons[pos], sizeof(displayReasons[pos]), "%s", reason ? reason : "");

    char rowText[320];
    if (score > 0)
        snprintf(rowText, sizeof(rowText), "%s  (Score: %d | %.1f)", books[bookIdx].title, score, books[bookIdx].rating);
    else
        snprintf(rowText, sizeof(rowText), "%s", books[bookIdx].title);

    int lbIdx = (int)SendMessage(bookList, LB_ADDSTRING, 0, (LPARAM)rowText);
    if (lbIdx != LB_ERR && lbIdx != LB_ERRSPACE)
    {
        SendMessage(bookList, LB_SETITEMDATA, lbIdx, (LPARAM)pos);
    }
}

void syncSelectionFromList(int userTriggered)
{
    int sel = (int)SendMessage(bookList, LB_GETCURSEL, 0, 0);
    if (sel == LB_ERR)
    {
        selectedBookIndex = -1;
        selectedDisplayPos = -1;
    }
    else
    {
        int pos = (int)SendMessage(bookList, LB_GETITEMDATA, sel, 0);
        if (pos >= 0 && pos < displayCount)
        {
            selectedDisplayPos = pos;
            selectedBookIndex = displayBookIndices[pos];
            if (userTriggered && !suppressRecentTrack && selectedBookIndex >= 0)
            {
                recordRecentlyViewed(books[selectedBookIndex].id);
            }
        }
    }

    updateDetailsButtonLabels(mainWindow);
    InvalidateRect(mainWindow, NULL, FALSE);
}

void finalizeList(const char *emptyMsg)
{
    if (displayCount > 0)
    {
        suppressRecentTrack = 1;
        SendMessage(bookList, LB_SETCURSEL, 0, 0);
        syncSelectionFromList(0);
        suppressRecentTrack = 0;
    }
    else
    {
        selectedBookIndex = -1;
        selectedDisplayPos = -1;
        snprintf(detailsStatusText, sizeof(detailsStatusText), "%s", emptyMsg);
        updateDetailsButtonLabels(mainWindow);
        InvalidateRect(mainWindow, NULL, FALSE);
    }
}


/* =========================================================
   BOOK VIEWS (FEATURES 1 - 9)
   ========================================================= */
void showAllBooksView(void)
{
    clearDisplayList();
    for (int i = 0; i < bookCount; i++)
        addDisplayBook(i, 0, "");
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Library Collection (%d)", displayCount);
    finalizeList("No books loaded.");
}

/* Feature 7: Top-Rated Books (computed from CSV) */
void showTopRatedBooks(void)
{
    Book *copy = malloc(bookCount * sizeof(Book));
    if (!copy) return;
    memcpy(copy, books, bookCount * sizeof(Book));

    double ms = sortBooksArray(copy, bookCount, 2, 0); /* Rating High-Low via Merge Sort */

    clearDisplayList();
    int limit = (bookCount > 5) ? 5 : bookCount;
    for (int i = 0; i < limit; i++)
    {
        int origIdx = findBookIndexById(copy[i].id);
        char reason[200];
        snprintf(reason, sizeof(reason), "Top #%d highest-rated book in collection (%.1f / 5.0)", i + 1, copy[i].rating);
        if (origIdx != -1) addDisplayBook(origIdx, 0, reason);
    }

    free(copy);
    snprintf(midBannerInfo, sizeof(midBannerInfo), "Top 5 Rated Books computed via Merge Sort (%.3f ms)", ms);
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Top 5 Rated Books");
    finalizeList("No books available.");
}

/* Feature 2: Find Similar Books */
void showSimilarBooksForSelected(HWND hwnd)
{
    if (selectedBookIndex < 0 || selectedBookIndex >= bookCount)
    {
        MessageBox(hwnd, "Select a book first to find similar books.", "Similar Books", MB_OK | MB_ICONWARNING);
        return;
    }

    Book base = books[selectedBookIndex];

    typedef struct { int idx; int score; char reason[256]; } SimCand;
    SimCand *cands = malloc(bookCount * sizeof(SimCand));
    if (!cands) return;

    int count = 0;
    for (int i = 0; i < bookCount; i++)
    {
        if (books[i].id == base.id) continue;
        cands[count].idx = i;
        cands[count].score = computeSimilarityScore(&base, &books[i], cands[count].reason, sizeof(cands[count].reason));
        count++;
    }

    /* Sort by similarity score descending, then rating descending */
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (cands[j].score > cands[i].score ||
               (cands[j].score == cands[i].score && books[cands[j].idx].rating > books[cands[i].idx].rating))
            {
                SimCand t = cands[i];
                cands[i] = cands[j];
                cands[j] = t;
            }
        }
    }

    clearDisplayList();
    int limit = (count > 5) ? 5 : count;
    for (int i = 0; i < limit; i++)
    {
        addDisplayBook(cands[i].idx, cands[i].score, cands[i].reason);
    }

    free(cands);

    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Similar to: %.24s (Top 5)", base.title);
    snprintf(midBannerInfo, sizeof(midBannerInfo), "Top 5 similar books for \"%s\" (Genre +5, Shared Keyword +2, Rating <=0.5 +1)", base.title);
    finalizeList("No similar books found.");
}

/* Features 3 & 4: Browse Books with Combined Filters + Advanced Sorting */
void applyBrowseFilterAndSort(void)
{
    char selGenre[64] = "All Genres";
    int gSel = (int)SendMessage(genreCombo, CB_GETCURSEL, 0, 0);
    if (gSel != CB_ERR) SendMessage(genreCombo, CB_GETLBTEXT, gSel, (LPARAM)selGenre);

    int rSel = (int)SendMessage(ratingCombo, CB_GETCURSEL, 0, 0);
    float minRating = 0.0f;
    if (rSel == 1) minRating = 4.0f;
    else if (rSel == 2) minRating = 4.2f;
    else if (rSel == 3) minRating = 4.5f;
    else if (rSel == 4) minRating = 4.7f;

    int aSel = (int)SendMessage(availCombo, CB_GETCURSEL, 0, 0); /* 0=All, 1=Available, 2=Unavailable */
    int sortMode = (int)SendMessage(sortFieldCombo, CB_GETCURSEL, 0, 0);
    if (sortMode < 0) sortMode = 0;
    int useQuick = ((int)SendMessage(sortAlgoCombo, CB_GETCURSEL, 0, 0) == 1);

    Book *filtered = malloc(bookCount * sizeof(Book));
    if (!filtered) return;

    int count = 0;
    int allGenres = (strcmp(selGenre, "All Genres") == 0);

    for (int i = 0; i < bookCount; i++)
    {
        if (!allGenres && strcmp(books[i].genre, selGenre) != 0) continue;
        if (books[i].rating < minRating - 0.0001f) continue;
        if (aSel == 1 && !books[i].available) continue;
        if (aSel == 2 && books[i].available) continue;
        filtered[count++] = books[i];
    }

    double ms = sortBooksArray(filtered, count, sortMode, useQuick);

    clearDisplayList();
    for (int i = 0; i < count; i++)
    {
        int origIdx = findBookIndexById(filtered[i].id);
        if (origIdx != -1) addDisplayBook(origIdx, 0, "");
    }
    free(filtered);

    snprintf(
        midBannerInfo,
        sizeof(midBannerInfo),
        "Sorted %d books using %s | Time: %.3f ms | Complexity: %s",
        count,
        useQuick ? "Quick Sort" : "Merge Sort",
        ms,
        useQuick ? "Avg O(n log n)" : "O(n log n)"
    );
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Filtered Collection (%d)", count);
    finalizeList("No books match the selected filters. Click Reset Filters.");
}

/* Feature 9: Advanced Smart Search with Field & Algorithm Selection */
void runSmartSearch(void)
{
    char query[150];
    getSearchQuery(query, sizeof(query));

    if (strlen(query) == 0)
    {
        midBannerInfo[0] = '\0';
        showAllBooksView();
        return;
    }

    int field = (activeNavId == ID_SEARCH_PAGE) ? (int)SendMessage(searchFieldCombo, CB_GETCURSEL, 0, 0) : 0;
    int algo  = (activeNavId == ID_SEARCH_PAGE) ? (int)SendMessage(searchAlgoCombo,  CB_GETCURSEL, 0, 0) : 0;
    if (field < 0) field = 0;
    if (algo < 0) algo = 0;
    /* field: 0=All, 1=Title, 2=Author, 3=Genre, 4=Keyword, 5=Book ID */
    /* algo:  0=Linear Search, 1=Binary Search, 2=KMP, 3=Rabin-Karp */

    char lowerQuery[150];
    lowerCopy(query, lowerQuery, sizeof(lowerQuery));

    clearDisplayList();
    int matches = 0;
    const char *algoName = "Linear Search";
    const char *complexity = "O(n)";

    clock_t start = clock();

    if (algo == 1) /* Binary Search */
    {
        algoName = "Binary Search";
        complexity = "O(log n)";
        int targetId = atoi(query);

        if (targetId > 0)
        {
            /* Ensure ID-sorted copy for guaranteed valid binary search */
            Book *idSorted = malloc(bookCount * sizeof(Book));
            if (idSorted)
            {
                memcpy(idSorted, books, bookCount * sizeof(Book));
                sortBooksArray(idSorted, bookCount, 4, 0);
                start = clock();
                int found = iterativeBinarySearch(idSorted, bookCount, targetId);
                if (found != -1)
                {
                    int origIdx = findBookIndexById(idSorted[found].id);
                    if (origIdx != -1)
                    {
                        addDisplayBook(origIdx, 0, "Exact match found via Iterative Binary Search on Book ID.");
                        matches = 1;
                    }
                }
                free(idSorted);
            }
        }
        else
        {
            /* Exact/prefix binary search on title-sorted copy */
            Book *titleSorted = malloc(bookCount * sizeof(Book));
            if (titleSorted)
            {
                memcpy(titleSorted, books, bookCount * sizeof(Book));
                mergeSort(titleSorted, 0, bookCount - 1);
                start = clock();
                int lo = 0, hi = bookCount - 1, qlen = (int)strlen(query);
                while (lo <= hi)
                {
                    int mid = lo + (hi - lo) / 2;
                    int cmp = _strnicmp(titleSorted[mid].title, query, qlen);
                    if (cmp == 0)
                    {
                        int left = mid;
                        while (left > 0 && _strnicmp(titleSorted[left - 1].title, query, qlen) == 0) left--;
                        for (int k = left; k < bookCount && _strnicmp(titleSorted[k].title, query, qlen) == 0; k++)
                        {
                            int origIdx = findBookIndexById(titleSorted[k].id);
                            if (origIdx != -1)
                            {
                                addDisplayBook(origIdx, 0, "Matched via Binary Search on Title-sorted catalog.");
                                matches++;
                            }
                        }
                        break;
                    }
                    else if (cmp < 0) lo = mid + 1;
                    else hi = mid - 1;
                }
                free(titleSorted);
            }
        }
    }
    else
    {
        if (algo == 2)      { algoName = "KMP";        complexity = "O(n + m)"; }
        else if (algo == 3) { algoName = "Rabin-Karp"; complexity = "Avg O(n + m)"; }

        int targetId = atoi(query);

        for (int i = 0; i < bookCount; i++)
        {
            int hit = 0;
            if (field == 5)
            {
                hit = (targetId > 0 && books[i].id == targetId);
            }
            else
            {
                char lt[256], la[256], lg[64], lk[400];
                lowerCopy(books[i].title, lt, sizeof(lt));
                lowerCopy(books[i].author, la, sizeof(la));
                lowerCopy(books[i].genre, lg, sizeof(lg));
                lowerCopy(books[i].keywords, lk, sizeof(lk));

                const char *targets[4] = {lt, la, lg, lk};
                int startF = (field == 0) ? 0 : (field - 1);
                int endF   = (field == 0) ? 3 : (field - 1);

                for (int f = startF; f <= endF; f++)
                {
                    if (algo == 2)      hit = kmpSearch(targets[f], lowerQuery);
                    else if (algo == 3) hit = rabinKarpSearch(targets[f], lowerQuery);
                    else                hit = (strstr(targets[f], lowerQuery) != NULL);

                    if (hit) break;
                }
                if (!hit && field == 0 && targetId > 0 && books[i].id == targetId) hit = 1;
            }

            if (hit)
            {
                addDisplayBook(i, 0, "");
                matches++;
            }
        }
    }

    double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

    snprintf(
        midBannerInfo,
        sizeof(midBannerInfo),
        "Algorithm: %s | Matches: %d | Time: %.3f ms | Complexity: %s",
        algoName, matches, ms, complexity
    );
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Search Results (%d)", matches);

    char emptyMsg[256];
    snprintf(emptyMsg, sizeof(emptyMsg), "No books matched \"%s\" using %s.", query, algoName);
    finalizeList(emptyMsg);
}

/* Feature 8: Improved Personalized Recommendations */
void showPersonalizedRecommendations(void)
{
    typedef struct { int idx; int score; char reason[256]; } RecItem;
    RecItem *recs = malloc(bookCount * sizeof(RecItem));
    if (!recs) return;

    /* Count genre preferences across reading history + favorites */
    int genreWeights[64] = {0};
    char prefKeywords[64][40];
    int prefKwCount = 0;

    int signalCount = currentUser.historyCount + session.favoriteCount;

    for (int i = 0; i < currentUser.historyCount; i++)
    {
        int bIdx = findBookIndexById(currentUser.history[i]);
        if (bIdx == -1) continue;
        for (int g = 0; g < uniqueGenreCount; g++)
            if (strcmp(uniqueGenres[g], books[bIdx].genre) == 0) genreWeights[g] += 3;

        char kws[12][40];
        int n = extractKeywords(books[bIdx].keywords, kws, 12);
        for (int k = 0; k < n && prefKwCount < 64; k++)
            snprintf(prefKeywords[prefKwCount++], 40, "%s", kws[k]);
    }

    for (int i = 0; i < session.favoriteCount; i++)
    {
        int bIdx = findBookIndexById(session.favorites[i]);
        if (bIdx == -1) continue;
        for (int g = 0; g < uniqueGenreCount; g++)
            if (strcmp(uniqueGenres[g], books[bIdx].genre) == 0) genreWeights[g] += 4;

        char kws[12][40];
        int n = extractKeywords(books[bIdx].keywords, kws, 12);
        for (int k = 0; k < n && prefKwCount < 64; k++)
            snprintf(prefKeywords[prefKwCount++], 40, "%s", kws[k]);
    }

    char topGenre[40] = "All Genres";
    if (currentUser.historyCount > 0)
    {
        findFavoriteGenre(&currentUser, books, bookCount, topGenre);
    }
    else if (session.favoriteCount > 0)
    {
        int bestG = 0;
        for (int g = 1; g < uniqueGenreCount; g++)
            if (genreWeights[g] > genreWeights[bestG]) bestG = g;
        snprintf(topGenre, sizeof(topGenre), "%s", uniqueGenres[bestG]);
    }

    int count = 0;
    for (int i = 0; i < bookCount; i++)
    {
        if (isBookInHistory(books[i].id)) continue;

        int score = (int)(books[i].rating * 2.0f);
        int gWeight = 0;
        for (int g = 0; g < uniqueGenreCount; g++)
        {
            if (strcmp(uniqueGenres[g], books[i].genre) == 0)
            {
                gWeight = genreWeights[g];
                break;
            }
        }
        score += gWeight * 2;

        /* Shared keywords with history/favorites */
        char candKws[12][40];
        int cn = extractKeywords(books[i].keywords, candKws, 12);
        char matchedKw[40] = "";
        int kwMatches = 0;
        for (int c = 0; c < cn; c++)
        {
            for (int p = 0; p < prefKwCount; p++)
            {
                if (strcmp(candKws[c], prefKeywords[p]) == 0)
                {
                    if (kwMatches == 0) snprintf(matchedKw, sizeof(matchedKw), "%s", candKws[c]);
                    kwMatches++;
                    score += 3;
                    break;
                }
            }
        }

        if (books[i].rating >= 4.5f) score += 2;

        recs[count].idx = i;
        recs[count].score = score;

        if (signalCount > 0)
        {
            char rbuf[256] = "Recommended because: ";
            int parts = 0;
            if (gWeight > 0)
            {
                char tmp[96];
                snprintf(tmp, sizeof(tmp), "You enjoy %s", books[i].genre);
                strncat(rbuf, tmp, sizeof(rbuf) - strlen(rbuf) - 1);
                parts++;
            }
            if (kwMatches > 0)
            {
                char tmp[96];
                snprintf(tmp, sizeof(tmp), "%sShares keyword \"%s\"", parts ? " | " : "", matchedKw);
                strncat(rbuf, tmp, sizeof(rbuf) - strlen(rbuf) - 1);
                parts++;
            }
            if (books[i].rating >= 4.4f || parts == 0)
            {
                char tmp[64];
                snprintf(tmp, sizeof(tmp), "%sHigh rating (%.1f/5)", parts ? " | " : "", books[i].rating);
                strncat(rbuf, tmp, sizeof(rbuf) - strlen(rbuf) - 1);
            }
            snprintf(recs[count].reason, sizeof(recs[count].reason), "%s", rbuf);
        }
        else
        {
            snprintf(recs[count].reason, sizeof(recs[count].reason),
                     "Top rated pick (%.1f/5). Add books to History or Favorites to personalize!", books[i].rating);
        }
        count++;
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (recs[j].score > recs[i].score ||
               (recs[j].score == recs[i].score && books[recs[j].idx].rating > books[recs[i].idx].rating))
            {
                RecItem t = recs[i];
                recs[i] = recs[j];
                recs[j] = t;
            }
        }
    }

    clearDisplayList();
    int limit = (count > 12) ? 12 : count;
    for (int i = 0; i < limit; i++)
    {
        addDisplayBook(recs[i].idx, signalCount > 0 ? recs[i].score : 0, recs[i].reason);
    }
    free(recs);

    if (signalCount > 0)
    {
        snprintf(midBannerInfo, sizeof(midBannerInfo),
                 "Top Genre: %s | History: %d | Favorites: %d | Unread picks ranked by match",
                 topGenre, currentUser.historyCount, session.favoriteCount);
    }
    else
    {
        snprintf(midBannerInfo, sizeof(midBannerInfo),
                 "Showing Top Rated Picks | Add books to Reading History or Favorites to personalize");
    }

    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Recommended For You (%d)", limit);
    finalizeList("You have read every book in the library!");
}

/* Feature 1: Favorites View */
void showFavoritesView(void)
{
    clearDisplayList();
    for (int i = 0; i < session.favoriteCount; i++)
    {
        int idx = findBookIndexById(session.favorites[i]);
        if (idx != -1) addDisplayBook(idx, 0, "Saved in your Favorites / Wishlist.");
    }
    snprintf(midBannerInfo, sizeof(midBannerInfo), "Saved Favorites: %d book(s) | Select any book to inspect or remove", session.favoriteCount);
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Favorites / Wishlist (%d)", displayCount);
    finalizeList("Your Favorites list is empty. Select any book and click \"Add to Favorites\".");
}

/* Feature 5: Borrowed Books View */
void showBorrowedView(void)
{
    clearDisplayList();
    for (int i = 0; i < session.borrowedCount; i++)
    {
        int idx = findBookIndexById(session.borrowed[i]);
        if (idx != -1) addDisplayBook(idx, 0, "Currently borrowed in this session. Click Return Book to make it available.");
    }
    snprintf(midBannerInfo, sizeof(midBannerInfo), "Active Loans: %d book(s) currently borrowed", session.borrowedCount);
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Borrowed Books (%d)", displayCount);
    finalizeList("You have no borrowed books. Select any available book and click \"Borrow Book\".");
}

/* Reading History View */
void showHistoryView(void)
{
    clearDisplayList();
    for (int i = 0; i < currentUser.historyCount; i++)
    {
        int idx = findBookIndexById(currentUser.history[i]);
        if (idx != -1) addDisplayBook(idx, 0, "Recorded in your Reading History.");
    }
    if (currentUser.historyCount > 0)
    {
        char fav[40] = "";
        findFavoriteGenre(&currentUser, books, bookCount, fav);
        snprintf(midBannerInfo, sizeof(midBannerInfo), "Books Read: %d | Favorite Genre: %s", currentUser.historyCount, fav);
    }
    else
    {
        snprintf(midBannerInfo, sizeof(midBannerInfo), "Reading History is empty | Add books from Dashboard or Browse");
    }
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Reading History (%d)", displayCount);
    finalizeList("Your reading history is empty. Select a book and click \"Add to Reading History\".");
}

/* Feature 6: Recently Viewed View */
void showRecentView(void)
{
    clearDisplayList();
    for (int i = 0; i < session.recentCount; i++)
    {
        int idx = findBookIndexById(session.recent[i]);
        char r[128];
        snprintf(r, sizeof(r), "Recently viewed #%d (most recent first).", i + 1);
        if (idx != -1) addDisplayBook(idx, 0, r);
    }
    snprintf(midBannerInfo, sizeof(midBannerInfo), "Showing latest %d unique viewed book(s) (max 10)", session.recentCount);
    snprintf(listHeaderTitle, sizeof(listHeaderTitle), "Recently Viewed (%d)", displayCount);
    finalizeList("No books viewed yet. Click any book in Dashboard or Browse Books.");
}


/* =========================================================
   BOOK DETAIL BUTTON ACTIONS
   ========================================================= */
void toggleHistoryAction(HWND hwnd)
{
    if (selectedBookIndex < 0)
    {
        MessageBox(hwnd, "Select a book first.", "Reading History", MB_OK | MB_ICONWARNING);
        return;
    }

    int id = books[selectedBookIndex].id;
    if (isBookInHistory(id))
    {
        for (int i = 0; i < currentUser.historyCount; i++)
        {
            if (currentUser.history[i] == id)
            {
                for (int j = i; j < currentUser.historyCount - 1; j++)
                    currentUser.history[j] = currentUser.history[j + 1];
                currentUser.historyCount--;
                break;
            }
        }
        if (activeNavId == ID_HISTORY) showHistoryView();
        else { updateDetailsButtonLabels(hwnd); InvalidateRect(hwnd, NULL, FALSE); }
    }
    else
    {
        addToHistory(&currentUser, books, bookCount, id);
        if (activeNavId == ID_RECOMMEND) showPersonalizedRecommendations();
        else { updateDetailsButtonLabels(hwnd); InvalidateRect(hwnd, NULL, FALSE); }
        MessageBox(hwnd, "Book added to your Reading History!", "Reading History", MB_OK | MB_ICONINFORMATION);
    }
}

void toggleFavoriteAction(HWND hwnd)
{
    if (selectedBookIndex < 0)
    {
        MessageBox(hwnd, "Select a book first.", "Favorites", MB_OK | MB_ICONWARNING);
        return;
    }

    int id = books[selectedBookIndex].id;
    if (isBookFavorite(id))
    {
        for (int i = 0; i < session.favoriteCount; i++)
        {
            if (session.favorites[i] == id)
            {
                for (int j = i; j < session.favoriteCount - 1; j++)
                    session.favorites[j] = session.favorites[j + 1];
                session.favoriteCount--;
                break;
            }
        }
        if (activeNavId == ID_FAVORITES) showFavoritesView();
        else { updateDetailsButtonLabels(hwnd); InvalidateRect(hwnd, NULL, FALSE); }
    }
    else
    {
        if (session.favoriteCount < MAX_FAVORITES)
        {
            session.favorites[session.favoriteCount++] = id;
            updateDetailsButtonLabels(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            MessageBox(hwnd, "Book added to your Favorites!", "Favorites", MB_OK | MB_ICONINFORMATION);
        }
    }
}

void toggleBorrowAction(HWND hwnd)
{
    if (selectedBookIndex < 0)
    {
        MessageBox(hwnd, "Select a book first.", "Borrow / Return", MB_OK | MB_ICONWARNING);
        return;
    }

    Book *b = &books[selectedBookIndex];
    if (isBookBorrowedByUser(b->id))
    {
        /* Return book */
        b->available = 1;
        for (int i = 0; i < session.borrowedCount; i++)
        {
            if (session.borrowed[i] == b->id)
            {
                for (int j = i; j < session.borrowedCount - 1; j++)
                    session.borrowed[j] = session.borrowed[j + 1];
                session.borrowedCount--;
                break;
            }
        }
        if (activeNavId == ID_BORROWED) showBorrowedView();
        else { updateDetailsButtonLabels(hwnd); InvalidateRect(hwnd, NULL, FALSE); }
        MessageBox(hwnd, "Book returned successfully! It is now Available.", "Return Book", MB_OK | MB_ICONINFORMATION);
    }
    else if (b->available)
    {
        if (session.borrowedCount < MAX_BORROWED)
        {
            b->available = 0;
            session.borrowed[session.borrowedCount++] = b->id;
            updateDetailsButtonLabels(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            MessageBox(hwnd, "Book borrowed successfully! View it in Borrowed Books.", "Borrow Book", MB_OK | MB_ICONINFORMATION);
        }
    }
    else
    {
        MessageBox(hwnd, "This book is currently unavailable for borrowing.", "Borrow Book", MB_OK | MB_ICONINFORMATION);
    }
}


/* =========================================================
   FEATURES 10, 11, 12: ALGORITHM LAB, BENCHMARKS, SCENARIOS
   ========================================================= */
void runAlgorithmLabAction(int actionId)
{
    labHasResult = 1;
    memset(&labReport, 0, sizeof(labReport));

    if (actionId == ID_LAB_MERGE || actionId == ID_LAB_QUICK)
    {
        int isQuick = (actionId == ID_LAB_QUICK);
        Book *copy = malloc(bookCount * sizeof(Book));
        if (!copy) return;
        memcpy(copy, books, bookCount * sizeof(Book));

        clock_t start = clock();
        if (isQuick) quickSort(copy, 0, bookCount - 1);
        else mergeSort(copy, 0, bookCount - 1);
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        snprintf(labReport.name, sizeof(labReport.name), "%s", isQuick ? "QUICK SORT" : "MERGE SORT");
        snprintf(labReport.purpose, sizeof(labReport.purpose), "Alphabetical sorting of library books by title");
        snprintf(labReport.inputSize, sizeof(labReport.inputSize), "%d Books", bookCount);
        snprintf(labReport.execTime, sizeof(labReport.execTime), "%.4f ms", ms);
        snprintf(labReport.timeComplex, sizeof(labReport.timeComplex), "%s", isQuick ? "Avg O(n log n), Worst O(n^2)" : "O(n log n)");
        snprintf(labReport.spaceComplex, sizeof(labReport.spaceComplex), "%s", isQuick ? "O(log n)" : "O(n)");
        snprintf(labReport.status, sizeof(labReport.status), "Completed Successfully");

        snprintf(labReport.resultText, sizeof(labReport.resultText),
                 "First 5 sorted titles:\n1. %s\n2. %s\n3. %s\n4. %s\n5. %s",
                 bookCount > 0 ? copy[0].title : "-",
                 bookCount > 1 ? copy[1].title : "-",
                 bookCount > 2 ? copy[2].title : "-",
                 bookCount > 3 ? copy[3].title : "-",
                 bookCount > 4 ? copy[4].title : "-");
        free(copy);
    }
    else if (actionId == ID_LAB_ITER_BIN || actionId == ID_LAB_REC_BIN)
    {
        int isRec = (actionId == ID_LAB_REC_BIN);
        int targetId = (selectedBookIndex >= 0) ? books[selectedBookIndex].id : books[0].id;

        Book *idSorted = malloc(bookCount * sizeof(Book));
        if (!idSorted) return;
        memcpy(idSorted, books, bookCount * sizeof(Book));
        sortBooksArray(idSorted, bookCount, 4, 0);

        clock_t start = clock();
        int idx = isRec
            ? recursiveBinarySearch(idSorted, 0, bookCount - 1, targetId)
            : iterativeBinarySearch(idSorted, bookCount, targetId);
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        snprintf(labReport.name, sizeof(labReport.name), "%s", isRec ? "RECURSIVE BINARY SEARCH" : "ITERATIVE BINARY SEARCH");
        snprintf(labReport.purpose, sizeof(labReport.purpose), "Logarithmic lookup of Book ID on sorted catalog");
        snprintf(labReport.inputSize, sizeof(labReport.inputSize), "%d Books (Target ID: %d)", bookCount, targetId);
        snprintf(labReport.execTime, sizeof(labReport.execTime), "%.4f ms", ms);
        snprintf(labReport.timeComplex, sizeof(labReport.timeComplex), "O(log n)");
        snprintf(labReport.spaceComplex, sizeof(labReport.spaceComplex), "%s", isRec ? "O(log n) call stack" : "O(1)");
        snprintf(labReport.status, sizeof(labReport.status), idx != -1 ? "Book Found" : "Not Found");

        if (idx != -1)
            snprintf(labReport.resultText, sizeof(labReport.resultText),
                     "Located at sorted index %d:\nID: %d\nTitle: %s\nAuthor: %s\nGenre: %s | Rating: %.1f",
                     idx, idSorted[idx].id, idSorted[idx].title, idSorted[idx].author, idSorted[idx].genre, idSorted[idx].rating);
        else
            snprintf(labReport.resultText, sizeof(labReport.resultText), "Book ID %d was not found.", targetId);

        free(idSorted);
    }
    else if (actionId == ID_LAB_KMP || actionId == ID_LAB_RABIN)
    {
        int isRabin = (actionId == ID_LAB_RABIN);
        char query[120];
        getSearchQuery(query, sizeof(query));
        if (strlen(query) == 0) strcpy(query, "love");

        char lq[120];
        lowerCopy(query, lq, sizeof(lq));

        int matches = 0;
        char sample[512] = "";
        int shown = 0;

        clock_t start = clock();
        for (int i = 0; i < bookCount; i++)
        {
            char lt[256], la[256], lk[400];
            lowerCopy(books[i].title, lt, sizeof(lt));
            lowerCopy(books[i].author, la, sizeof(la));
            lowerCopy(books[i].keywords, lk, sizeof(lk));

            int hit = isRabin
                ? (rabinKarpSearch(lt, lq) || rabinKarpSearch(la, lq) || rabinKarpSearch(lk, lq))
                : (kmpSearch(lt, lq) || kmpSearch(la, lq) || kmpSearch(lk, lq));

            if (hit)
            {
                matches++;
                if (shown < 4)
                {
                    char line[120];
                    snprintf(line, sizeof(line), "- %s (%s)\n", books[i].title, books[i].genre);
                    strncat(sample, line, sizeof(sample) - strlen(sample) - 1);
                    shown++;
                }
            }
        }
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        snprintf(labReport.name, sizeof(labReport.name), "%s", isRabin ? "RABIN-KARP PATTERN MATCHING" : "KMP PATTERN MATCHING");
        snprintf(labReport.purpose, sizeof(labReport.purpose), "%s",
                 isRabin ? "Rolling-hash substring search across titles, authors & keywords"
                         : "Prefix-function (LPS) linear-time substring matching");
        snprintf(labReport.inputSize, sizeof(labReport.inputSize), "%d Books (Pattern: \"%s\")", bookCount, query);
        snprintf(labReport.execTime, sizeof(labReport.execTime), "%.4f ms", ms);
        snprintf(labReport.timeComplex, sizeof(labReport.timeComplex), "%s", isRabin ? "Avg O(n + m), Worst O(nm)" : "O(n + m)");
        snprintf(labReport.spaceComplex, sizeof(labReport.spaceComplex), "%s", isRabin ? "O(1)" : "O(m)");
        snprintf(labReport.status, sizeof(labReport.status), "Completed Successfully");

        snprintf(labReport.resultText, sizeof(labReport.resultText),
                 "Total matches for \"%s\": %d\n\nSample Matches:\n%s",
                 query, matches, shown > 0 ? sample : "None (enter a search term on Dashboard or Smart Search to test custom patterns).");
    }
    else if (actionId == ID_LAB_DIJKSTRA)
    {
        int id = (selectedBookIndex >= 0) ? books[selectedBookIndex].id : 5;
        if (id != 1 && id != 2 && id != 5 && id != 6 && id != 19 && id != 21) id = 5;

        clock_t start = clock();
        dijkstraRecommendation(books, bookCount, id);
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        int bIdx = findBookIndexById(id);
        snprintf(labReport.name, sizeof(labReport.name), "DIJKSTRA SHORTEST-PATH GRAPH");
        snprintf(labReport.purpose, sizeof(labReport.purpose), "Weighted book-similarity graph recommendation");
        snprintf(labReport.inputSize, sizeof(labReport.inputSize), "Start Node ID %d (%s)", id, bIdx != -1 ? books[bIdx].title : "Book");
        snprintf(labReport.execTime, sizeof(labReport.execTime), "%.4f ms", ms);
        snprintf(labReport.timeComplex, sizeof(labReport.timeComplex), "O(V^2) adjacency matrix");
        snprintf(labReport.spaceComplex, sizeof(labReport.spaceComplex), "O(V^2)");
        snprintf(labReport.status, sizeof(labReport.status), "Shortest Paths Computed");
        snprintf(labReport.resultText, sizeof(labReport.resultText),
                 "Executed backend dijkstraRecommendation() from Book ID %d (%s).\n"
                 "Lower edge weights represent stronger book-to-book similarity.\n"
                 "Tip: Select ID 1, 2, 5, 6, 19, or 21 in the library to test other graph anchor nodes.",
                 id, bIdx != -1 ? books[bIdx].title : "Selected Book");
    }

    InvalidateRect(mainWindow, NULL, FALSE);
}

void runFullBenchmarks(void)
{
    int sizes[5] = {100, 300, 1000, 5000, 10000};

    for (int s = 0; s < 5; s++)
    {
        int n = sizes[s];
        Book *mData = malloc(n * sizeof(Book));
        Book *qData = malloc(n * sizeof(Book));
        if (!mData || !qData)
        {
            free(mData);
            free(qData);
            continue;
        }

        if (n <= bookCount)
        {
            memcpy(mData, books, n * sizeof(Book));
        }
        else
        {
            /* Deterministic shuffled permutation (7919 is coprime with all 5 sizes) */
            for (int i = 0; i < n; i++)
            {
                int v = (i * 7919 + 104729) % n;
                mData[i].id = v + 1;
                snprintf(mData[i].title, sizeof(mData[i].title), "Benchmark Book %05d", v);
                strcpy(mData[i].author, "Author");
                strcpy(mData[i].genre, "General");
                strcpy(mData[i].keywords, "benchmark");
                mData[i].rating = 4.0f;
                mData[i].available = 1;
            }
        }
        memcpy(qData, mData, n * sizeof(Book));

        clock_t t1 = clock();
        mergeSort(mData, 0, n - 1);
        double mMs = ((double)(clock() - t1) / CLOCKS_PER_SEC) * 1000.0;

        clock_t t2 = clock();
        quickSort(qData, 0, n - 1);
        double qMs = ((double)(clock() - t2) / CLOCKS_PER_SEC) * 1000.0;

        benchRows[s].size = n;
        benchRows[s].mergeMs = mMs;
        benchRows[s].quickMs = qMs;
        if (mMs < qMs) strcpy(benchRows[s].winner, "Merge Sort");
        else if (qMs < mMs) strcpy(benchRows[s].winner, "Quick Sort");
        else strcpy(benchRows[s].winner, "Tie");

        free(mData);
        free(qData);
    }

    benchHasRun = 1;
    InvalidateRect(mainWindow, NULL, FALSE);
}

void runScenarioAction(int scenId)
{
    scenHasResult = 1;
    memset(&scenReport, 0, sizeof(scenReport));

    if (scenId == ID_SCEN_NORMAL)
    {
        clock_t start = clock();
        int tech = 0, prog = 0, avail = 0;
        for (int i = 0; i < bookCount; i++)
        {
            if (strcmp(books[i].genre, "Technology") == 0) tech++;
            if (containsText(books[i].keywords, "programming")) prog++;
            if (books[i].available) avail++;
        }
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        snprintf(scenReport.title, sizeof(scenReport.title), "SCENARIO 1 - NORMAL OPERATION");
        snprintf(scenReport.status, sizeof(scenReport.status), "SUCCESS");
        snprintf(scenReport.datasetInfo, sizeof(scenReport.datasetInfo), "%d Books across %d Genres", bookCount, uniqueGenreCount);
        snprintf(scenReport.algorithmInfo, sizeof(scenReport.algorithmInfo), "Catalog Scan + Keyword Matching + Recommendation Readiness");
        snprintf(scenReport.execTime, sizeof(scenReport.execTime), "%.4f ms", ms);
        snprintf(scenReport.details, sizeof(scenReport.details),
                 "Dataset loaded from data/books.csv successfully.\n"
                 "- Available books right now: %d / %d\n"
                 "- Technology genre matches: %d\n"
                 "- \"programming\" keyword matches: %d\n"
                 "- Active user reading history: %d | Favorites: %d | Borrowed: %d\n\n"
                 "All search, filter, sort, and recommendation services are operational.",
                 avail, bookCount, tech, prog,
                 currentUser.historyCount, session.favoriteCount, session.borrowedCount);
    }
    else if (scenId == ID_SCEN_CAPACITY)
    {
        int capIdx = (int)SendMessage(capLimitCombo, CB_GETCURSEL, 0, 0);
        int limit = (capIdx == 1) ? 5 : ((capIdx == 2) ? 10 : 3);

        clock_t start = clock();
        Book *availCopy = malloc(bookCount * sizeof(Book));
        if (!availCopy) return;
        int nAvail = 0;
        for (int i = 0; i < bookCount; i++)
            if (books[i].available) availCopy[nAvail++] = books[i];

        sortBooksArray(availCopy, nAvail, 2, 0); /* Rating High-Low */
        double ms = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        int picked = (nAvail < limit) ? nAvail : limit;

        snprintf(scenReport.title, sizeof(scenReport.title), "SCENARIO 2 - CAPACITY / CONSTRAINT SHOCK");
        snprintf(scenReport.status, sizeof(scenReport.status), "CONSTRAINT HANDLED");
        snprintf(scenReport.datasetInfo, sizeof(scenReport.datasetInfo), "%d Available Books (Cap Limit = %d)", nAvail, limit);
        snprintf(scenReport.algorithmInfo, sizeof(scenReport.algorithmInfo), "Greedy Top-K Selection via Merge Sort by Rating");
        snprintf(scenReport.execTime, sizeof(scenReport.execTime), "%.4f ms", ms);

        snprintf(scenReport.details, sizeof(scenReport.details),
                 "Constraint: Maximum %d available resources may be allocated.\nSelected highest-rated available books:\n\n", limit);
        for (int i = 0; i < picked; i++)
        {
            char line[200];
            snprintf(line, sizeof(line), "%d. %s  —  %s (%s)  |  Rating: %.1f / 5\n",
                     i + 1, availCopy[i].title, availCopy[i].author, availCopy[i].genre, availCopy[i].rating);
            strncat(scenReport.details, line, sizeof(scenReport.details) - strlen(scenReport.details) - 1);
        }
        free(availCopy);
    }
    else if (scenId == ID_SCEN_STRESS)
    {
        const int size = 5000;
        Book *mData = malloc(size * sizeof(Book));
        Book *qData = malloc(size * sizeof(Book));
        if (!mData || !qData) { free(mData); free(qData); return; }

        for (int i = 0; i < size; i++)
        {
            int v = (i * 7919 + 104729) % size;
            mData[i].id = v + 1;
            snprintf(mData[i].title, sizeof(mData[i].title), "Synthetic Book %06d", v);
            strcpy(mData[i].author, "Stress Author");
            strcpy(mData[i].genre, "Synthetic");
            strcpy(mData[i].keywords, "stress scalability");
            mData[i].rating = 4.0f;
            mData[i].available = 1;
            qData[i] = mData[i];
        }

        clock_t t1 = clock();
        mergeSort(mData, 0, size - 1);
        double mMs = ((double)(clock() - t1) / CLOCKS_PER_SEC) * 1000.0;

        clock_t t2 = clock();
        quickSort(qData, 0, size - 1);
        double qMs = ((double)(clock() - t2) / CLOCKS_PER_SEC) * 1000.0;

        free(mData);
        free(qData);

        snprintf(scenReport.title, sizeof(scenReport.title), "SCENARIO 3 - LARGE-DATA STRESS TEST");
        snprintf(scenReport.status, sizeof(scenReport.status), "COMPLETED");
        snprintf(scenReport.datasetInfo, sizeof(scenReport.datasetInfo), "%d Synthetic Book Records (Heap Allocated)", size);
        snprintf(scenReport.algorithmInfo, sizeof(scenReport.algorithmInfo), "Merge Sort O(n log n) vs Quick Sort Avg O(n log n)");
        snprintf(scenReport.execTime, sizeof(scenReport.execTime), "Merge: %.3f ms | Quick: %.3f ms", mMs, qMs);
        snprintf(scenReport.details, sizeof(scenReport.details),
                 "Stress Test Summary:\n"
                 "- Synthetic Dataset: %d records\n"
                 "- Merge Sort Time:   %.4f ms  (Guaranteed Worst-Case O(n log n))\n"
                 "- Quick Sort Time:   %.4f ms  (Average O(n log n), Worst O(n^2))\n"
                 "- Measured Winner:   %s\n\n"
                 "Dynamic heap memory allocated and freed cleanly with zero crashes.",
                 size, mMs, qMs,
                 mMs < qMs ? "Merge Sort" : (qMs < mMs ? "Quick Sort" : "Tie"));
    }

    InvalidateRect(mainWindow, NULL, FALSE);
}


/* =========================================================
   SWITCH SIDEBAR PAGE
   ========================================================= */
void switchToPage(HWND hwnd, int navId)
{
    int prevId = activeNavId;
    activeNavId = navId;

    if (prevId != activeNavId)
    {
        HWND oldBtn = GetDlgItem(hwnd, prevId);
        HWND newBtn = GetDlgItem(hwnd, activeNavId);
        if (oldBtn) InvalidateRect(oldBtn, NULL, FALSE);
        if (newBtn) InvalidateRect(newBtn, NULL, FALSE);
    }

    updatePageControlVisibility(hwnd);
    layoutControls(hwnd);
    midBannerInfo[0] = '\0';

    switch (navId)
    {
        case ID_DASHBOARD:
            strcpy(currentPageTitle, "Digital Library Dashboard");
            strcpy(currentPageSubtitle, "Search | Discover | Read | Recommend");
            resetSearchPlaceholder();
            showAllBooksView();
            break;

        case ID_BROWSE:
            strcpy(currentPageTitle, "Browse Books");
            strcpy(currentPageSubtitle, "Multi-Filter | Advanced Merge & Quick Sort");
            applyBrowseFilterAndSort();
            break;

        case ID_SEARCH_PAGE:
            strcpy(currentPageTitle, "Smart Search");
            strcpy(currentPageSubtitle, "Linear | Binary Search | KMP | Rabin-Karp");
            showAllBooksView();
            SetFocus(searchBox);
            break;

        case ID_RECOMMEND:
            strcpy(currentPageTitle, "Recommendations");
            strcpy(currentPageSubtitle, "History | Favorites | Genres | Keywords | Ratings");
            showPersonalizedRecommendations();
            break;

        case ID_FAVORITES:
            strcpy(currentPageTitle, "Favorites & Wishlist");
            strcpy(currentPageSubtitle, "Your Saved Books Collection");
            showFavoritesView();
            break;

        case ID_BORROWED:
            strcpy(currentPageTitle, "Borrowed Books");
            strcpy(currentPageSubtitle, "Active Session Loans | Borrow & Return");
            showBorrowedView();
            break;

        case ID_HISTORY:
            strcpy(currentPageTitle, "Reading History");
            strcpy(currentPageSubtitle, "Books You Have Read");
            showHistoryView();
            break;

        case ID_RECENT:
            strcpy(currentPageTitle, "Recently Viewed");
            strcpy(currentPageSubtitle, "Latest 10 Unique Books Explored");
            showRecentView();
            break;

        case ID_ALGORITHMS:
            strcpy(currentPageTitle, "DAA Algorithm Lab");
            strcpy(currentPageSubtitle, "Live C Backend Execution & Complexity Analysis");
            if (!labHasResult) runAlgorithmLabAction(ID_LAB_MERGE);
            break;

        case ID_BENCHMARK:
            strcpy(currentPageTitle, "Algorithm Benchmarks");
            strcpy(currentPageSubtitle, "Empirical Merge Sort vs Quick Sort Timing");
            if (!benchHasRun) runFullBenchmarks();
            break;

        case ID_SCENARIOS:
            strcpy(currentPageTitle, "Test Scenarios");
            strcpy(currentPageSubtitle, "Normal Operation | Capacity Shock | Stress Test");
            if (!scenHasResult) runScenarioAction(ID_SCEN_NORMAL);
            break;
    }

    InvalidateRect(hwnd, NULL, FALSE);
}


/* =========================================================
   PAINTING HELPERS
   ========================================================= */
void drawCardWithPinkHeader(HDC hdc, int x, int y, int w, int h, int headerH)
{
    HPEN borderPen = CreatePen(PS_SOLID, 1, COLOR_BORDER);
    HGDIOBJ oldP = SelectObject(hdc, borderPen);
    HGDIOBJ oldB = SelectObject(hdc, whiteBrush);

    RoundRect(hdc, x, y, x + w, y + h, 16, 16);

    SaveDC(hdc);
    IntersectClipRect(hdc, x, y, x + w, y + headerH);
    SelectObject(hdc, pinkBrush);
    RoundRect(hdc, x, y, x + w, y + h, 16, 16);
    RestoreDC(hdc, -1);

    MoveToEx(hdc, x + 1, y + headerH, NULL);
    LineTo(hdc, x + w - 1, y + headerH);

    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(borderPen);
}

void paintAlgorithmLabCard(HDC hdc, const Layout *L)
{
    drawCardWithPinkHeader(hdc, L->contentX, L->bottomY, L->contentW, L->bottomH, 46);
    drawCodeIcon(hdc, L->contentX + 26, L->bottomY + 23, COLOR_TITLE);
    SelectObject(hdc, fontHeading);
    SetTextColor(hdc, COLOR_TITLE);
    TextOut(hdc, L->contentX + 46, L->bottomY + 12, labHasResult ? labReport.name : "Select an Algorithm Above",
            (int)strlen(labHasResult ? labReport.name : "Select an Algorithm Above"));

    if (!labHasResult) return;

    int x0 = L->contentX + 20;
    int y0 = L->bottomY + 60;
    int colW = (L->contentW - 60) / 3;

    const char *tileLabels[6] = {"DATASET / INPUT", "EXECUTION TIME", "STATUS", "TIME COMPLEXITY", "SPACE COMPLEXITY", "PURPOSE"};
    const char *tileVals[6]   = {labReport.inputSize, labReport.execTime, labReport.status, labReport.timeComplex, labReport.spaceComplex, labReport.purpose};

    HPEN pen = CreatePen(PS_SOLID, 1, COLOR_BORDER);
    for (int i = 0; i < 6; i++)
    {
        int col = i % 3;
        int row = i / 3;
        int tx = x0 + col * (colW + 10);
        int ty = y0 + row * 68;
        int tw = (col == 2) ? (L->contentRight - 20 - tx) : colW;

        HGDIOBJ oldB = SelectObject(hdc, softPinkBrush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, tx, ty, tx + tw, ty + 58, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        SelectObject(hdc, fontSmall);
        SetTextColor(hdc, COLOR_MUTED);
        TextOut(hdc, tx + 12, ty + 8, tileLabels[i], (int)strlen(tileLabels[i]));

        SelectObject(hdc, fontBold);
        SetTextColor(hdc, (i == 1 || i == 2) ? COLOR_TITLE : COLOR_TEXT);
        RECT vr = {tx + 12, ty + 28, tx + tw - 10, ty + 52};
        DrawText(hdc, tileVals[i], -1, &vr, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    /* Result Output Panel */
    int resY = y0 + 146;
    int resH = (L->bottomY + L->bottomH - 16) - resY;
    if (resH > 60)
    {
        HGDIOBJ oldB = SelectObject(hdc, whiteBrush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, x0, resY, L->contentRight - 20, resY + resH, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        SelectObject(hdc, fontBold);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, x0 + 14, resY + 10, "Execution Result:", 17);

        SelectObject(hdc, fontNormal);
        SetTextColor(hdc, COLOR_TEXT);
        RECT rr = {x0 + 14, resY + 34, L->contentRight - 34, resY + resH - 10};
        DrawText(hdc, labReport.resultText, -1, &rr, DT_LEFT | DT_WORDBREAK);
    }

    DeleteObject(pen);
}

void paintBenchmarksCard(HDC hdc, const Layout *L)
{
    drawCardWithPinkHeader(hdc, L->contentX, L->bottomY, L->contentW, L->bottomH, 46);
    drawChartIcon(hdc, L->contentX + 26, L->bottomY + 23, COLOR_TITLE);
    SelectObject(hdc, fontHeading);
    SetTextColor(hdc, COLOR_TITLE);
    TextOut(hdc, L->contentX + 46, L->bottomY + 12, "Merge Sort vs Quick Sort — Real C Execution Benchmark", 53);

    int tx = L->contentX + 20;
    int ty = L->bottomY + 60;
    int tw = L->contentW - 40;
    int colW = tw / 4;

    /* Table Header */
    RECT hdr = {tx, ty, tx + tw, ty + 34};
    FillRect(hdc, &hdr, maroonBrush);

    SelectObject(hdc, fontBold);
    SetTextColor(hdc, COLOR_WHITE);
    const char *cols[4] = {"Dataset Size", "Merge Sort Time", "Quick Sort Time", "Measured Winner"};
    for (int c = 0; c < 4; c++)
    {
        RECT cr = {tx + c * colW + 14, ty, tx + (c + 1) * colW - 8, ty + 34};
        DrawText(hdc, cols[c], -1, &cr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    /* 5 Measured Rows */
    int rowH = 34;
    for (int i = 0; i < 5; i++)
    {
        int ry = ty + 34 + i * rowH;
        RECT rr = {tx, ry, tx + tw, ry + rowH};
        FillRect(hdc, &rr, (i % 2 == 0) ? whiteBrush : softPinkBrush);

        char c0[32], c1[32], c2[32];
        snprintf(c0, sizeof(c0), "%d books", benchRows[i].size);
        snprintf(c1, sizeof(c1), "%.4f ms", benchRows[i].mergeMs);
        snprintf(c2, sizeof(c2), "%.4f ms", benchRows[i].quickMs);
        const char *vals[4] = {c0, c1, c2, benchRows[i].winner};

        for (int c = 0; c < 4; c++)
        {
            SelectObject(hdc, (c == 0 || c == 3) ? fontBold : fontNormal);
            SetTextColor(hdc, (c == 3) ? COLOR_TITLE : COLOR_TEXT);
            RECT cr = {tx + c * colW + 14, ry, tx + (c + 1) * colW - 8, ry + rowH};
            DrawText(hdc, vals[c], -1, &cr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }
    }

    /* Theoretical Complexity Footer */
    int fy = ty + 34 + 5 * rowH + 14;
    int fh = (L->bottomY + L->bottomH - 14) - fy;
    if (fh >= 56)
    {
        HPEN pen = CreatePen(PS_SOLID, 1, COLOR_BORDER);
        HGDIOBJ oldB = SelectObject(hdc, softPinkBrush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, tx, fy, tx + tw, fy + fh, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);
        DeleteObject(pen);

        SelectObject(hdc, fontBold);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, tx + 14, fy + 8, "Theoretical Complexity Comparison:", 34);

        SelectObject(hdc, fontSmall);
        SetTextColor(hdc, COLOR_TEXT);
        TextOut(hdc, tx + 14, fy + 30, "Merge Sort:  Best O(n log n)  |  Average O(n log n)  |  Worst O(n log n)  |  Extra Space O(n)", 92);
        if (fh >= 68)
            TextOut(hdc, tx + 14, fy + 50, "Quick Sort:  Best O(n log n)  |  Average O(n log n)  |  Worst O(n^2)      |  Extra Space O(log n)", 96);
    }
}

void paintScenarioCard(HDC hdc, const Layout *L)
{
    drawCardWithPinkHeader(hdc, L->contentX, L->bottomY, L->contentW, L->bottomH, 46);
    drawGearIcon(hdc, L->contentX + 26, L->bottomY + 23, COLOR_TITLE);
    SelectObject(hdc, fontHeading);
    SetTextColor(hdc, COLOR_TITLE);
    TextOut(hdc, L->contentX + 46, L->bottomY + 12, scenHasResult ? scenReport.title : "Select a Test Scenario Above",
            (int)strlen(scenHasResult ? scenReport.title : "Select a Test Scenario Above"));

    if (!scenHasResult) return;

    int x0 = L->contentX + 20;
    int y0 = L->bottomY + 60;
    int halfW = (L->contentW - 50) / 2;

    HPEN pen = CreatePen(PS_SOLID, 1, COLOR_BORDER);
    const char *mLbl[4] = {"DATASET SIZE", "STATUS", "ALGORITHM", "EXECUTION TIME"};
    const char *mVal[4] = {scenReport.datasetInfo, scenReport.status, scenReport.algorithmInfo, scenReport.execTime};

    for (int i = 0; i < 4; i++)
    {
        int col = i % 2;
        int row = i / 2;
        int tx = x0 + col * (halfW + 10);
        int ty = y0 + row * 62;
        int tw = (col == 1) ? (L->contentRight - 20 - tx) : halfW;

        HGDIOBJ oldB = SelectObject(hdc, softPinkBrush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, tx, ty, tx + tw, ty + 54, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        SelectObject(hdc, fontSmall);
        SetTextColor(hdc, COLOR_MUTED);
        TextOut(hdc, tx + 12, ty + 6, mLbl[i], (int)strlen(mLbl[i]));

        SelectObject(hdc, fontBold);
        SetTextColor(hdc, (i == 1 || i == 3) ? COLOR_TITLE : COLOR_TEXT);
        RECT vr = {tx + 12, ty + 25, tx + tw - 10, ty + 48};
        DrawText(hdc, mVal[i], -1, &vr, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    int dy = y0 + 132;
    int dh = (L->bottomY + L->bottomH - 16) - dy;
    if (dh > 60)
    {
        HGDIOBJ oldB = SelectObject(hdc, whiteBrush);
        HGDIOBJ oldP = SelectObject(hdc, pen);
        RoundRect(hdc, x0, dy, L->contentRight - 20, dy + dh, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        SelectObject(hdc, fontNormal);
        SetTextColor(hdc, COLOR_TEXT);
        RECT dr = {x0 + 14, dy + 12, L->contentRight - 34, dy + dh - 10};
        DrawText(hdc, scenReport.details, -1, &dr, DT_LEFT | DT_WORDBREAK);
    }

    DeleteObject(pen);
}

void paintMainWindow(HDC hdc, const RECT *rc)
{
    Layout L;
    computeLayout(rc->right, rc->bottom, &L);

    /* 1. Background & Deep-Maroon Sidebar */
    FillRect(hdc, rc, backgroundBrush);
    RECT sidebar = {0, 0, SIDEBAR_W, rc->bottom};
    FillRect(hdc, &sidebar, maroonBrush);

    /* Brand */
    drawOpenBookIcon(hdc, 40, 40, 14, 11, COLOR_WHITE, 1);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, COLOR_WHITE);
    HGDIOBJ oldFont = SelectObject(hdc, fontBrand);
    TextOut(hdc, 68, 18, "Libracore", 9);

    SIZE bSz = {0};
    GetTextExtentPoint32(hdc, "Libracore", 9, &bSz);
    drawHeartIcon(hdc, 68 + bSz.cx + 12, 32, 6, COLOR_ACTIVE_NAV, 1);

    SelectObject(hdc, fontSmall);
    SetTextColor(hdc, RGB(240, 200, 214));
    TextOut(hdc, 69, 44, "Digital Library", 15);

    /* Bottom Status Pill */
    HBRUSH pillBrush = CreateSolidBrush(COLOR_SIDEBAR_PILL);
    HPEN pillPen = CreatePen(PS_SOLID, 1, COLOR_SIDEBAR_PILL);
    HGDIOBJ oldB = SelectObject(hdc, pillBrush);
    HGDIOBJ oldP = SelectObject(hdc, pillPen);
    RoundRect(hdc, 16, L.sidebarPillY, SIDEBAR_W - 16, L.sidebarPillY + 38, 18, 18);

    HBRUSH dotBrush = CreateSolidBrush(COLOR_ONLINE);
    HPEN dotPen = CreatePen(PS_SOLID, 1, COLOR_ONLINE);
    SelectObject(hdc, dotBrush);
    SelectObject(hdc, dotPen);
    Ellipse(hdc, 32, L.sidebarPillY + 13, 44, L.sidebarPillY + 25);

    SelectObject(hdc, oldP);
    SelectObject(hdc, oldB);
    DeleteObject(dotBrush); DeleteObject(dotPen);
    DeleteObject(pillBrush); DeleteObject(pillPen);

    SelectObject(hdc, fontBold);
    SetTextColor(hdc, COLOR_WHITE);
    TextOut(hdc, 54, L.sidebarPillY + 10, "System Online", 13);

    /* 2. Top Header */
    SelectObject(hdc, fontTitle);
    SetTextColor(hdc, COLOR_TITLE);
    TextOut(hdc, L.contentX, 16, currentPageTitle, (int)strlen(currentPageTitle));

    SIZE tSz = {0};
    GetTextExtentPoint32(hdc, currentPageTitle, (int)strlen(currentPageTitle), &tSz);
    drawHeartIcon(hdc, L.contentX + tSz.cx + 20, 34, 10, COLOR_TITLE, 0);

    SelectObject(hdc, fontSubtitle);
    drawTextWithBullets(hdc, L.contentX + 2, 60, currentPageSubtitle, COLOR_TEXT);

    drawBookStackIllustration(hdc, L.bookArtX, L.bookArtY);

    /* 3. Three Stat Cards */
    char s0[64], s1[64], s2[64];
    snprintf(s0, sizeof(s0), "%d Books", bookCount);
    snprintf(s1, sizeof(s1), "%d Genres", uniqueGenreCount);
    snprintf(s2, sizeof(s2), "%d History | %d Fav", currentUser.historyCount, session.favoriteCount);

    const char *statNums[3] = {s0, s1, s2};
    const char *statSubs[3] = {"Total CSV Collection", "Diverse Categories", "Borrowed / Saved Activity"};

    HPEN cardBorder = CreatePen(PS_SOLID, 1, COLOR_BORDER);
    HBRUSH iconCircle = CreateSolidBrush(COLOR_PINK);

    for (int i = 0; i < 3; i++)
    {
        int x = L.statX[i];
        int y = L.statY;
        int w = (i == 2) ? (L.contentRight - x) : L.statW;
        int h = L.statH;

        oldB = SelectObject(hdc, whiteBrush);
        oldP = SelectObject(hdc, cardBorder);
        RoundRect(hdc, x, y, x + w, y + h, 16, 16);

        HPEN noPen = CreatePen(PS_SOLID, 1, COLOR_PINK);
        SelectObject(hdc, iconCircle);
        SelectObject(hdc, noPen);
        Ellipse(hdc, x + 16, y + 16, x + 68, y + 68);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);
        DeleteObject(noPen);

        int icx = x + 42, icy = y + 42;
        if (i == 0) drawOpenBookIcon(hdc, icx, icy, 11, 8, COLOR_TITLE, 0);
        else if (i == 1) drawTagIcon(hdc, icx, icy, COLOR_TITLE);
        else drawHeartIcon(hdc, icx, icy, 9, COLOR_TITLE, 0);

        SelectObject(hdc, fontStatNum);
        SetTextColor(hdc, i == 2 ? COLOR_TITLE : COLOR_TEXT);
        TextOut(hdc, x + 82, y + 18, statNums[i], (int)strlen(statNums[i]));

        SelectObject(hdc, fontSmall);
        SetTextColor(hdc, COLOR_MUTED);
        TextOut(hdc, x + 82, y + 48, statSubs[i], (int)strlen(statSubs[i]));
    }
    DeleteObject(iconCircle);

    /* 4. Middle Contextual Pink Card */
    oldB = SelectObject(hdc, pinkBrush);
    oldP = SelectObject(hdc, cardBorder);
    RoundRect(hdc, L.contentX, L.midCardY, L.contentRight, L.midCardY + L.midCardH, 16, 16);
    SelectObject(hdc, oldP);
    SelectObject(hdc, oldB);

    HPEN inputPen = CreatePen(PS_SOLID, 1, COLOR_INPUT_BORDER);

    if (activeNavId == ID_DASHBOARD || activeNavId == ID_SEARCH_PAGE)
    {
        drawSearchIcon(hdc, L.contentX + 24, L.midCardY + 22, 7, COLOR_TITLE);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        const char *hdr = (activeNavId == ID_SEARCH_PAGE) ? "Smart Search" : "Search Library";
        TextOut(hdc, L.contentX + 42, L.midCardY + 11, hdr, (int)strlen(hdr));

        if (strlen(midBannerInfo) > 0)
        {
            SelectObject(hdc, fontSmall);
            SetTextColor(hdc, COLOR_TEXT);
            RECT ir = {L.contentX + 200, L.midCardY + 14, L.contentRight - 18, L.midCardY + 36};
            DrawText(hdc, midBannerInfo, -1, &ir, DT_RIGHT | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        oldB = SelectObject(hdc, whiteBrush);
        oldP = SelectObject(hdc, inputPen);
        RoundRect(hdc, L.inputBoxX, L.inputBoxY, L.inputBoxX + L.inputBoxW, L.inputBoxY + L.inputBoxH, 12, 12);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        if (activeNavId == ID_SEARCH_PAGE)
        {
            SelectObject(hdc, fontBold);
            SetTextColor(hdc, COLOR_TEXT);
            TextOut(hdc, L.contentX + 20,  307, "Field:", 6);
            TextOut(hdc, L.contentX + 266, 307, "Algorithm:", 10);
        }
    }
    else if (activeNavId == ID_BROWSE)
    {
        drawOpenBookIcon(hdc, L.contentX + 24, L.midCardY + 22, 9, 7, COLOR_TITLE, 0);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.contentX + 42, L.midCardY + 11, "Filter & Sort Catalog", 21);

        if (strlen(midBannerInfo) > 0)
        {
            SelectObject(hdc, fontSmall);
            SetTextColor(hdc, COLOR_TEXT);
            RECT ir = {L.contentX + 260, L.midCardY + 14, L.contentRight - 18, L.midCardY + 36};
            DrawText(hdc, midBannerInfo, -1, &ir, DT_RIGHT | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        SelectObject(hdc, fontBold);
        SetTextColor(hdc, COLOR_TEXT);
        TextOut(hdc, L.contentX + 16,  260, "Genre:", 6);
        TextOut(hdc, L.contentX + 258, 260, "Rating:", 7);
        TextOut(hdc, L.contentX + 432, 260, "Status:", 7);

        TextOut(hdc, L.contentX + 16,  308, "Sort By:", 8);
        TextOut(hdc, L.contentX + 260, 308, "Algorithm:", 10);
    }
    else if (activeNavId == ID_ALGORITHMS)
    {
        drawCodeIcon(hdc, L.contentX + 24, L.midCardY + 22, COLOR_TITLE);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.contentX + 42, L.midCardY + 11, "Run C Backend Algorithms", 24);
    }
    else if (activeNavId == ID_BENCHMARK)
    {
        drawChartIcon(hdc, L.contentX + 24, L.midCardY + 22, COLOR_TITLE);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.contentX + 42, L.midCardY + 11, "Sorting Performance Benchmark", 29);

        SelectObject(hdc, fontNormal);
        SetTextColor(hdc, COLOR_TEXT);
        TextOut(hdc, L.contentX + 20, 282, "Real clock() timings on 100, 300, 1000, 5000, and 10000 books.", 62);
    }
    else if (activeNavId == ID_SCENARIOS)
    {
        drawGearIcon(hdc, L.contentX + 24, L.midCardY + 22, COLOR_TITLE);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.contentX + 42, L.midCardY + 11, "Evaluation Test Scenarios", 25);

        int scW = (L.contentW - 36 - 140 - 3 * 12) / 3;
        if (scW < 150) scW = 150;
        SelectObject(hdc, fontBold);
        SetTextColor(hdc, COLOR_TEXT);
        TextOut(hdc, L.contentX + 18 + 2 * scW + 20, 284, "Limit:", 6);
    }
    else
    {
        /* Recommendations / Favorites / Borrowed / History / Recent summary banner */
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.contentX + 20, L.midCardY + 14, currentPageTitle, (int)strlen(currentPageTitle));

        SelectObject(hdc, fontNormal);
        drawTextWithBullets(hdc, L.contentX + 20, 284, midBannerInfo, COLOR_TEXT);
    }

    /* 5. Bottom Area */
    if (activeNavId == ID_ALGORITHMS)
    {
        paintAlgorithmLabCard(hdc, &L);
    }
    else if (activeNavId == ID_BENCHMARK)
    {
        paintBenchmarksCard(hdc, &L);
    }
    else if (activeNavId == ID_SCENARIOS)
    {
        paintScenarioCard(hdc, &L);
    }
    else
    {
        /* Left Card: Library Collection */
        drawCardWithPinkHeader(hdc, L.leftX, L.bottomY, L.leftW, L.bottomH, 46);
        drawOpenBookIcon(hdc, L.leftX + 26, L.bottomY + 23, 9, 7, COLOR_TITLE, 0);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TEXT);
        TextOut(hdc, L.leftX + 46, L.bottomY + 12, listHeaderTitle, (int)strlen(listHeaderTitle));

        oldB = SelectObject(hdc, whiteBrush);
        oldP = SelectObject(hdc, inputPen);
        RoundRect(hdc, L.listBorderX, L.listBorderY, L.listBorderX + L.listBorderW, L.listBorderY + L.listBorderH, 10, 10);
        SelectObject(hdc, oldP);
        SelectObject(hdc, oldB);

        /* Right Card: Book Details */
        drawCardWithPinkHeader(hdc, L.rightX, L.bottomY, L.rightW, L.bottomH, 46);
        drawInfoIcon(hdc, L.rightX + 26, L.bottomY + 23, COLOR_TITLE);
        SelectObject(hdc, fontHeading);
        SetTextColor(hdc, COLOR_TITLE);
        TextOut(hdc, L.rightX + 46, L.bottomY + 12, "Book Details", 12);

        if (selectedBookIndex >= 0 && selectedBookIndex < bookCount)
        {
            Book *b = &books[selectedBookIndex];
            char ratingBuf[32], kwPretty[420];
            snprintf(ratingBuf, sizeof(ratingBuf), "%.1f / 5", b->rating);
            formatKeywordsPretty(b->keywords, kwPretty, sizeof(kwPretty));

            const char *availLabel = b->available
                ? "Available"
                : (isBookBorrowedByUser(b->id) ? "Borrowed (By You)" : "Unavailable");

            const char *labels[6] = {"Title:", "Author:", "Genre:", "Rating:", "Availability:", "Keywords:"};
            const char *values[6] = {b->title, b->author, b->genre, ratingBuf, availLabel, kwPretty};

            int labelX = L.rightX + 18;
            int valueX = L.rightX + 128;
            int valueR = L.rightX + L.rightW - 18;
            int rowY = L.bottomY + 56;

            for (int i = 0; i < 6; i++)
            {
                SelectObject(hdc, fontNormal);
                SetTextColor(hdc, COLOR_MUTED);
                TextOut(hdc, labelX, rowY, labels[i], (int)strlen(labels[i]));

                int emph = (i == 0 || i == 4);
                SelectObject(hdc, emph ? fontBold : fontNormal);
                SetTextColor(hdc, emph ? COLOR_TITLE : COLOR_TEXT);

                RECT vr = {valueX, rowY, valueR, (i == 5) ? (rowY + 38) : (rowY + 22)};
                UINT flags = (i == 5) ? (DT_LEFT | DT_WORDBREAK) : (DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
                DrawText(hdc, values[i], -1, &vr, flags);

                rowY += 23;
            }

            /* Recommendation / Similarity Reason Box (when present) */
            if (selectedDisplayPos >= 0 && selectedDisplayPos < displayCount && strlen(displayReasons[selectedDisplayPos]) > 0)
            {
                int boxTop = rowY + 18;
                int boxBot = L.detBtnY1 - 8;
                if (boxBot - boxTop >= 32)
                {
                    oldB = SelectObject(hdc, softPinkBrush);
                    oldP = SelectObject(hdc, cardBorder);
                    RoundRect(hdc, L.rightX + 16, boxTop, L.rightX + L.rightW - 16, boxBot, 10, 10);
                    SelectObject(hdc, oldP);
                    SelectObject(hdc, oldB);

                    SelectObject(hdc, fontSmall);
                    SetTextColor(hdc, COLOR_TITLE);
                    RECT rr = {L.rightX + 24, boxTop + 6, L.rightX + L.rightW - 24, boxBot - 4};
                    DrawText(hdc, displayReasons[selectedDisplayPos], -1, &rr, DT_LEFT | DT_WORDBREAK);
                }
            }
        }
        else
        {
            SelectObject(hdc, fontNormal);
            SetTextColor(hdc, COLOR_MUTED);
            RECT mr = {L.rightX + 20, L.bottomY + 72, L.rightX + L.rightW - 20, L.detBtnY1 - 12};
            DrawText(hdc, detailsStatusText, -1, &mr, DT_LEFT | DT_WORDBREAK);
        }
    }

    SelectObject(hdc, oldFont);
    DeleteObject(inputPen);
    DeleteObject(cardBorder);
}


/* =========================================================
   CREATE INTERFACE
   ========================================================= */
void createInterface(HWND hwnd, HINSTANCE inst)
{
    /* 11 Sidebar Navigation Buttons */
    const char *menuLabels[11] = {
        "Dashboard",
        "Browse Books",
        "Smart Search",
        "Recommendations",
        "Favorites",
        "Borrowed Books",
        "Reading History",
        "Recently Viewed",
        "Algorithm Lab",
        "Benchmarks",
        "Test Scenarios"
    };

    int y = 78;
    for (int i = 0; i < 11; i++)
    {
        HWND btn = CreateWindow(
            "BUTTON", menuLabels[i], WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            12, y, SIDEBAR_W - 24, 38,
            hwnd, (HMENU)(INT_PTR)(ID_DASHBOARD + i), inst, NULL
        );
        setFont(btn, fontNormal);
        y += 42;
    }

    /* Dashboard & Smart Search controls */
    searchBox = CreateWindow("EDIT", SEARCH_PLACEHOLDER, WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                             0, 0, 200, 24, hwnd, (HMENU)ID_SEARCH_BOX, inst, NULL);
    setFont(searchBox, fontNormal);

    setFont(CreateWindow("BUTTON", "Search",    WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 120, 40, hwnd, (HMENU)ID_SEARCH_BUTTON, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Show All",  WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 120, 40, hwnd, (HMENU)ID_SHOW_ALL,      inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Top Rated", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 134, 40, hwnd, (HMENU)ID_TOP_RATED,     inst, NULL), fontBold);

    searchFieldCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 160, 200, hwnd, (HMENU)ID_SEARCH_FIELD, inst, NULL);
    setFont(searchFieldCombo, fontNormal);
    const char *sFields[6] = {"All Fields", "Title", "Author", "Genre", "Keyword", "Book ID"};
    for (int i = 0; i < 6; i++) SendMessage(searchFieldCombo, CB_ADDSTRING, 0, (LPARAM)sFields[i]);
    SendMessage(searchFieldCombo, CB_SETCURSEL, 0, 0);

    searchAlgoCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 180, 200, hwnd, (HMENU)ID_SEARCH_ALGO, inst, NULL);
    setFont(searchAlgoCombo, fontNormal);
    const char *sAlgos[4] = {"Linear Search", "Binary Search", "KMP", "Rabin-Karp"};
    for (int i = 0; i < 4; i++) SendMessage(searchAlgoCombo, CB_ADDSTRING, 0, (LPARAM)sAlgos[i]);
    SendMessage(searchAlgoCombo, CB_SETCURSEL, 0, 0);

    /* Browse Books Filters & Sorting */
    genreCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 175, 260, hwnd, (HMENU)ID_GENRE_COMBO, inst, NULL);
    setFont(genreCombo, fontNormal);
    SendMessage(genreCombo, CB_ADDSTRING, 0, (LPARAM)"All Genres");
    for (int i = 0; i < uniqueGenreCount; i++) SendMessage(genreCombo, CB_ADDSTRING, 0, (LPARAM)uniqueGenres[i]);
    SendMessage(genreCombo, CB_SETCURSEL, 0, 0);

    ratingCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 98, 200, hwnd, (HMENU)ID_RATING_COMBO, inst, NULL);
    setFont(ratingCombo, fontNormal);
    const char *rOpts[5] = {"All", "4.0+", "4.2+", "4.5+", "4.7+"};
    for (int i = 0; i < 5; i++) SendMessage(ratingCombo, CB_ADDSTRING, 0, (LPARAM)rOpts[i]);
    SendMessage(ratingCombo, CB_SETCURSEL, 0, 0);

    availCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 122, 180, hwnd, (HMENU)ID_AVAIL_COMBO, inst, NULL);
    setFont(availCombo, fontNormal);
    const char *aOpts[3] = {"All", "Available", "Unavailable"};
    for (int i = 0; i < 3; i++) SendMessage(availCombo, CB_ADDSTRING, 0, (LPARAM)aOpts[i]);
    SendMessage(availCombo, CB_SETCURSEL, 0, 0);

    sortFieldCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 165, 220, hwnd, (HMENU)ID_SORT_FIELD, inst, NULL);
    setFont(sortFieldCombo, fontNormal);
    const char *sfOpts[6] = {"Title A-Z", "Title Z-A", "Rating High-Low", "Rating Low-High", "Book ID", "Genre"};
    for (int i = 0; i < 6; i++) SendMessage(sortFieldCombo, CB_ADDSTRING, 0, (LPARAM)sfOpts[i]);
    SendMessage(sortFieldCombo, CB_SETCURSEL, 0, 0);

    sortAlgoCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 145, 160, hwnd, (HMENU)ID_SORT_ALGO, inst, NULL);
    setFont(sortAlgoCombo, fontNormal);
    SendMessage(sortAlgoCombo, CB_ADDSTRING, 0, (LPARAM)"Merge Sort");
    SendMessage(sortAlgoCombo, CB_ADDSTRING, 0, (LPARAM)"Quick Sort");
    SendMessage(sortAlgoCombo, CB_SETCURSEL, 0, 0);

    setFont(CreateWindow("BUTTON", "Apply Sort",    WS_CHILD | BS_OWNERDRAW, 0, 0, 128, 34, hwnd, (HMENU)ID_APPLY_SORT,   inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Reset Filters", WS_CHILD | BS_OWNERDRAW, 0, 0, 126, 34, hwnd, (HMENU)ID_BROWSE_RESET, inst, NULL), fontBold);

    /* Banner Action Button */
    setFont(CreateWindow("BUTTON", "Action", WS_CHILD | BS_OWNERDRAW, 0, 0, 170, 40, hwnd, (HMENU)ID_BANNER_ACTION, inst, NULL), fontBold);

    /* Algorithm Lab Buttons */
    setFont(CreateWindow("BUTTON", "Merge Sort",       WS_CHILD | BS_OWNERDRAW, 0, 0, 140, 38, hwnd, (HMENU)ID_LAB_MERGE,    inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Quick Sort",       WS_CHILD | BS_OWNERDRAW, 0, 0, 140, 38, hwnd, (HMENU)ID_LAB_QUICK,    inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Iter Binary",      WS_CHILD | BS_OWNERDRAW, 0, 0, 140, 38, hwnd, (HMENU)ID_LAB_ITER_BIN, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Rec Binary",       WS_CHILD | BS_OWNERDRAW, 0, 0, 140, 38, hwnd, (HMENU)ID_LAB_REC_BIN,  inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "KMP Search",       WS_CHILD | BS_OWNERDRAW, 0, 0, 180, 38, hwnd, (HMENU)ID_LAB_KMP,      inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Rabin-Karp",       WS_CHILD | BS_OWNERDRAW, 0, 0, 180, 38, hwnd, (HMENU)ID_LAB_RABIN,    inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Dijkstra Graph",   WS_CHILD | BS_OWNERDRAW, 0, 0, 180, 38, hwnd, (HMENU)ID_LAB_DIJKSTRA, inst, NULL), fontBold);

    /* Benchmark & Scenario controls */
    setFont(CreateWindow("BUTTON", "Run Benchmarks Now", WS_CHILD | BS_OWNERDRAW, 0, 0, 220, 42, hwnd, (HMENU)ID_RUN_BENCHMARK, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "1. Normal Operation", WS_CHILD | BS_OWNERDRAW, 0, 0, 200, 42, hwnd, (HMENU)ID_SCEN_NORMAL,  inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "2. Capacity Shock",   WS_CHILD | BS_OWNERDRAW, 0, 0, 200, 42, hwnd, (HMENU)ID_SCEN_CAPACITY, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "3. Stress Test",      WS_CHILD | BS_OWNERDRAW, 0, 0, 200, 42, hwnd, (HMENU)ID_SCEN_STRESS,  inst, NULL), fontBold);

    capLimitCombo = CreateWindow("COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 68, 160, hwnd, (HMENU)ID_CAP_LIMIT_COMBO, inst, NULL);
    setFont(capLimitCombo, fontNormal);
    SendMessage(capLimitCombo, CB_ADDSTRING, 0, (LPARAM)"3");
    SendMessage(capLimitCombo, CB_ADDSTRING, 0, (LPARAM)"5");
    SendMessage(capLimitCombo, CB_ADDSTRING, 0, (LPARAM)"10");
    SendMessage(capLimitCombo, CB_SETCURSEL, 0, 0);

    /* Book List & 4 Book Details Buttons */
    bookList = CreateWindow(
        "LISTBOX", "",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY |
        LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
        0, 0, 300, 200, hwnd, (HMENU)ID_BOOK_LIST, inst, NULL
    );
    setFont(bookList, fontNormal);

    setFont(CreateWindow("BUTTON", "Add to Reading History", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 200, 38, hwnd, (HMENU)ID_ADD_HISTORY,  inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Add to Favorites",       WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 200, 38, hwnd, (HMENU)ID_ADD_FAVORITE, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Find Similar Books",     WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 200, 38, hwnd, (HMENU)ID_FIND_SIMILAR, inst, NULL), fontBold);
    setFont(CreateWindow("BUTTON", "Borrow Book",            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 0, 0, 200, 38, hwnd, (HMENU)ID_BORROW_BOOK,  inst, NULL), fontBold);

    updatePageControlVisibility(hwnd);
    layoutControls(hwnd);
    showAllBooksView();
}


/* =========================================================
   MAIN WINDOW PROCEDURE
   ========================================================= */
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_GETMINMAXINFO:
        {
            LPMINMAXINFO mmi = (LPMINMAXINFO)lParam;
            mmi->ptMinTrackSize.x = 1080;
            mmi->ptMinTrackSize.y = 700;
            return 0;
        }

        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
            {
                layoutControls(hwnd);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);

            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
            HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

            paintMainWindow(memDC, &rc);
            BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);

            SelectObject(memDC, oldBmp);
            DeleteObject(memBmp);
            DeleteDC(memDC);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_MEASUREITEM:
        {
            LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
            if (mis->CtlID == ID_BOOK_LIST)
            {
                mis->itemHeight = 26;
                return TRUE;
            }
            break;
        }

        case WM_DRAWITEM:
        {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_LISTBOX && dis->CtlID == ID_BOOK_LIST)
            {
                drawBookListItem(dis);
                return TRUE;
            }
            if (dis->CtlType == ODT_BUTTON)
            {
                if (dis->CtlID >= ID_DASHBOARD && dis->CtlID <= ID_SCENARIOS)
                    drawSidebarButton(dis);
                else if (dis->CtlID >= ID_ADD_HISTORY && dis->CtlID <= ID_BORROW_BOOK)
                    drawActionButton(dis, COLOR_WHITE);
                else
                    drawActionButton(dis, COLOR_PINK);
                return TRUE;
            }
            break;
        }

        case WM_COMMAND:
        {
            int id = LOWORD(wParam);
            int ev = HIWORD(wParam);

            if (id == ID_SEARCH_BOX)
            {
                if (ev == EN_SETFOCUS && searchPlaceholderActive)
                {
                    searchPlaceholderActive = 0;
                    SetWindowText(searchBox, "");
                    InvalidateRect(searchBox, NULL, TRUE);
                }
                else if (ev == EN_KILLFOCUS)
                {
                    char tmp[8];
                    GetWindowText(searchBox, tmp, sizeof(tmp));
                    if (strlen(tmp) == 0) resetSearchPlaceholder();
                }
                return 0;
            }

            if (id == ID_BOOK_LIST && ev == LBN_SELCHANGE)
            {
                syncSelectionFromList(1);
                return 0;
            }

            if ((id == ID_GENRE_COMBO || id == ID_RATING_COMBO || id == ID_AVAIL_COMBO ||
                 id == ID_SORT_FIELD || id == ID_SORT_ALGO) && ev == CBN_SELCHANGE)
            {
                applyBrowseFilterAndSort();
                return 0;
            }

            if (id >= ID_DASHBOARD && id <= ID_SCENARIOS)
            {
                switchToPage(hwnd, id);
                return 0;
            }

            switch (id)
            {
                case ID_SEARCH_BUTTON:
                    runSmartSearch();
                    break;

                case ID_SHOW_ALL:
                    resetSearchPlaceholder();
                    midBannerInfo[0] = '\0';
                    showAllBooksView();
                    break;

                case ID_TOP_RATED:
                    showTopRatedBooks();
                    break;

                case ID_APPLY_SORT:
                    applyBrowseFilterAndSort();
                    break;

                case ID_BROWSE_RESET:
                    SendMessage(genreCombo,     CB_SETCURSEL, 0, 0);
                    SendMessage(ratingCombo,    CB_SETCURSEL, 0, 0);
                    SendMessage(availCombo,     CB_SETCURSEL, 0, 0);
                    SendMessage(sortFieldCombo, CB_SETCURSEL, 0, 0);
                    SendMessage(sortAlgoCombo,  CB_SETCURSEL, 0, 0);
                    applyBrowseFilterAndSort();
                    break;

                case ID_BANNER_ACTION:
                    if (activeNavId == ID_RECOMMEND)      showPersonalizedRecommendations();
                    else if (activeNavId == ID_FAVORITES) switchToPage(hwnd, ID_BROWSE);
                    else if (activeNavId == ID_BORROWED)
                    {
                        for (int i = 0; i < session.borrowedCount; i++)
                        {
                            int bIdx = findBookIndexById(session.borrowed[i]);
                            if (bIdx != -1) books[bIdx].available = 1;
                        }
                        session.borrowedCount = 0;
                        showBorrowedView();
                    }
                    else if (activeNavId == ID_HISTORY)
                    {
                        currentUser.historyCount = 0;
                        showHistoryView();
                    }
                    else if (activeNavId == ID_RECENT)
                    {
                        session.recentCount = 0;
                        showRecentView();
                    }
                    break;

                case ID_ADD_HISTORY:  toggleHistoryAction(hwnd); break;
                case ID_ADD_FAVORITE: toggleFavoriteAction(hwnd); break;
                case ID_FIND_SIMILAR: showSimilarBooksForSelected(hwnd); break;
                case ID_BORROW_BOOK:  toggleBorrowAction(hwnd); break;

                case ID_LAB_MERGE:
                case ID_LAB_QUICK:
                case ID_LAB_ITER_BIN:
                case ID_LAB_REC_BIN:
                case ID_LAB_KMP:
                case ID_LAB_RABIN:
                case ID_LAB_DIJKSTRA:
                    runAlgorithmLabAction(id);
                    break;

                case ID_RUN_BENCHMARK:
                    runFullBenchmarks();
                    break;

                case ID_SCEN_NORMAL:
                case ID_SCEN_CAPACITY:
                case ID_SCEN_STRESS:
                    runScenarioAction(id);
                    break;
            }
            return 0;
        }

        case WM_CTLCOLOREDIT:
        {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, searchPlaceholderActive ? COLOR_MUTED : COLOR_TEXT);
            SetBkColor(hdc, COLOR_WHITE);
            return (LRESULT)whiteBrush;
        }

        case WM_CTLCOLORLISTBOX:
        {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, COLOR_TEXT);
            SetBkColor(hdc, COLOR_WHITE);
            return (LRESULT)whiteBrush;
        }

        case WM_DESTROY:
            if (books) { free(books); books = NULL; }
            DeleteObject(fontBrand); DeleteObject(fontTitle); DeleteObject(fontSubtitle);
            DeleteObject(fontStatNum); DeleteObject(fontHeading); DeleteObject(fontBold);
            DeleteObject(fontNormal); DeleteObject(fontSmall); DeleteObject(fontMono);
            DeleteObject(backgroundBrush); DeleteObject(maroonBrush); DeleteObject(pinkBrush);
            DeleteObject(softPinkBrush); DeleteObject(whiteBrush);
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, message, wParam, lParam);
}


/* =========================================================
   WINMAIN
   ========================================================= */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    (void)hPrevInstance;
    (void)lpCmdLine;

    const char CLASS_NAME[] = "LibraCoreFinalWindow";

    books = malloc(MAX_BOOKS * sizeof(Book));
    if (!books)
    {
        MessageBox(NULL, "Memory allocation failed.", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    bookCount = loadBooks("data/books.csv", books);
    if (bookCount == 0)
    {
        MessageBox(
            NULL,
            "Could not load data/books.csv.\n\nRun DigitalLibraryFinal.exe from the main library management folder.",
            "Dataset Error",
            MB_OK | MB_ICONERROR
        );
        free(books);
        return 1;
    }

    collectUniqueGenres();
    initializeUser(&currentUser, 1, "Student");

    fontBrand    = CreateFont(24, 0, 0, 0, FW_BOLD,     FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontTitle    = CreateFont(34, 0, 0, 0, FW_BOLD,     FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontSubtitle = CreateFont(18, 0, 0, 0, FW_NORMAL,   FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontStatNum  = CreateFont(22, 0, 0, 0, FW_BOLD,     FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontHeading  = CreateFont(20, 0, 0, 0, FW_BOLD,     FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontBold     = CreateFont(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontNormal   = CreateFont(16, 0, 0, 0, FW_NORMAL,   FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontSmall    = CreateFont(14, 0, 0, 0, FW_NORMAL,   FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    fontMono     = CreateFont(15, 0, 0, 0, FW_NORMAL,   FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH,   "Consolas");

    backgroundBrush = CreateSolidBrush(COLOR_BG);
    maroonBrush     = CreateSolidBrush(COLOR_MAROON);
    pinkBrush       = CreateSolidBrush(COLOR_PINK);
    softPinkBrush   = CreateSolidBrush(COLOR_SOFT_PINK);
    whiteBrush      = CreateSolidBrush(COLOR_WHITE);

    WNDCLASS wc = {0};
    wc.lpfnWndProc   = WindowProcedure;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = backgroundBrush;

    if (!RegisterClass(&wc))
    {
        MessageBox(NULL, "Window registration failed.", "GUI Error", MB_OK | MB_ICONERROR);
        free(books);
        return 1;
    }

    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;
    RECT wr = {0, 0, WIN_CLIENT_W, WIN_CLIENT_H};
    AdjustWindowRect(&wr, style, FALSE);

    mainWindow = CreateWindowEx(
        0, CLASS_NAME, "Libracore - Digital Library", style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wr.right - wr.left, wr.bottom - wr.top,
        NULL, NULL, hInstance, NULL
    );

    if (!mainWindow)
    {
        MessageBox(NULL, "Could not create application window.", "GUI Error", MB_OK | MB_ICONERROR);
        free(books);
        return 1;
    }

    createInterface(mainWindow, hInstance);

    ShowWindow(mainWindow, nCmdShow);
    UpdateWindow(mainWindow);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}