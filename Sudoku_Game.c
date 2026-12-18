/*
 * Sudoku in C
 * Build:  gcc -O2 -o sudoku sudoku.c
 * Run:    ./sudoku
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 9

static int solution[N][N];
static int board[N][N];
static int given[N][N];

static int is_valid(int g[N][N], int r, int c, int v) {
    for (int i = 0; i < N; i++)
        if (g[r][i] == v || g[i][c] == v) return 0;
    int br = r / 3 * 3, bc = c / 3 * 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (g[br + i][bc + j] == v) return 0;
    return 1;
}

static void shuffle(int *a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

/* Fill a complete random grid with backtracking. */
static int fill(int g[N][N], int pos) {
    if (pos == N * N) return 1;
    int r = pos / N, c = pos % N;
    int nums[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    shuffle(nums, N);
    for (int i = 0; i < N; i++) {
        if (is_valid(g, r, c, nums[i])) {
            g[r][c] = nums[i];
            if (fill(g, pos + 1)) return 1;
            g[r][c] = 0;
        }
    }
    return 0;
}

/* Count solutions, stopping once 2 are found (enough to test uniqueness). */
static void count_solutions(int g[N][N], int *count) {
    if (*count >= 2) return;
    int r = -1, c = -1;
    for (int i = 0; i < N * N && r < 0; i++)
        if (g[i / N][i % N] == 0) { r = i / N; c = i % N; }
    if (r < 0) { (*count)++; return; }
    for (int v = 1; v <= N; v++) {
        if (is_valid(g, r, c, v)) {
            g[r][c] = v;
            count_solutions(g, count);
            g[r][c] = 0;
            if (*count >= 2) return;
        }
    }
}

/* Remove cells while keeping the puzzle uniquely solvable. */
static void make_puzzle(int holes) {
    memcpy(board, solution, sizeof(board));
    int order[N * N];
    for (int i = 0; i < N * N; i++) order[i] = i;
    shuffle(order, N * N);

    int removed = 0;
    for (int i = 0; i < N * N && removed < holes; i++) {
        int r = order[i] / N, c = order[i] % N;
        int saved = board[r][c];
        board[r][c] = 0;

        int copy[N][N], count = 0;
        memcpy(copy, board, sizeof(copy));
        count_solutions(copy, &count);
        if (count == 1) removed++;
        else board[r][c] = saved;
    }
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            given[r][c] = board[r][c] != 0;
}

static void print_board(void) {
    printf("\n     1 2 3   4 5 6   7 8 9\n");
    for (int r = 0; r < N; r++) {
        if (r % 3 == 0) printf("   +-------+-------+-------+\n");
        printf(" %d | ", r + 1);
        for (int c = 0; c < N; c++) {
            if (board[r][c] == 0)
                printf(". ");
            else if (given[r][c])
                printf("\033[1m%d\033[0m ", board[r][c]);
            else
                printf("\033[36m%d\033[0m ", board[r][c]);
            if (c % 3 == 2) printf("| ");
        }
        printf("\n");
    }
    printf("   +-------+-------+-------+\n");
}

static int is_solved(void) {
    return memcmp(board, solution, sizeof(board)) == 0;
}

static void check_mistakes(void) {
    int bad = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (!given[r][c] && board[r][c] && board[r][c] != solution[r][c]) {
                printf("  Wrong value at row %d, col %d\n", r + 1, c + 1);
                bad++;
            }
    if (!bad) printf("  No mistakes so far!\n");
}

static void give_hint(void) {
    int empties[N * N], n = 0;
    for (int i = 0; i < N * N; i++)
        if (board[i / N][i % N] == 0) empties[n++] = i;
    if (!n) { printf("  Nothing left to hint.\n"); return; }
    int p = empties[rand() % n];
    board[p / N][p % N] = solution[p / N][p % N];
    printf("  Hint: row %d, col %d = %d\n", p / N + 1, p % N + 1, board[p / N][p % N]);
}

static void print_help(void) {
    printf("\nCommands:\n"
           "  r c v   place value v (1-9) at row r, column c\n"
           "  r c 0   clear a cell you filled\n"
           "  h       hint (fills one random cell)\n"
           "  k       check for mistakes\n"
           "  s       show solution and give up\n"
           "  ?       show this help\n"
           "  q       quit\n");
}

int main(void) {
    srand((unsigned)time(NULL));

    printf("=== SUDOKU ===\nDifficulty: 1) Easy  2) Medium  3) Hard : ");
    int d = 2;
    char line[128];
    if (fgets(line, sizeof line, stdin)) sscanf(line, "%d", &d);
    int holes = d == 1 ? 36 : d == 3 ? 54 : 46;

    memset(solution, 0, sizeof(solution));
    fill(solution, 0);
    make_puzzle(holes);
    print_help();

    for (;;) {
        print_board();
        if (is_solved()) {
            printf("\n\033[32mCongratulations, you solved it!\033[0m\n");
            break;
        }
        printf("\n> ");
        if (!fgets(line, sizeof line, stdin)) break;

        int r, c, v;
        if (sscanf(line, "%d %d %d", &r, &c, &v) == 3) {
            if (r < 1 || r > N || c < 1 || c > N || v < 0 || v > N)
                printf("  Row, column must be 1-9 and value 0-9.\n");
            else if (given[r - 1][c - 1])
                printf("  That cell is part of the puzzle.\n");
            else if (v != 0 && !is_valid(board, r - 1, c - 1, v) &&
                     board[r - 1][c - 1] != v)
                printf("  %d conflicts with its row, column or box.\n", v);
            else
                board[r - 1][c - 1] = v;
            continue;
        }

        switch (line[0]) {
            case 'h': case 'H': give_hint(); break;
            case 'k': case 'K': check_mistakes(); break;
            case '?': print_help(); break;
            case 's': case 'S':
                memcpy(board, solution, sizeof(board));
                print_board();
                printf("\nSolution shown.\n");
                return 0;
            case 'q': case 'Q':
                printf("Goodbye!\n");
                return 0;
            default:
                printf("  Unknown command. Type ? for help.\n");
        }
    }
    return 0;
              }
