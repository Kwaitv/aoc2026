#include "util.h"
#define BUF_LEN 512
#define PART 2

typedef struct {
  int dim;
  char* dat;
} c_square_t;

int coord2idx(c_square_t* square, int x, int y) { return y * square->dim + x; }

// returns 0 if can continue, 1 if cant
int sq_iter(FILE* fptr, char* sq, int buf_len, c_square_t* square) {
  int row = 0;
  int ret = 1;
  while (fgets(sq, BUF_LEN, fptr) && sq[0] != '\n') {
    int len = 0;
    for (len = 0; sq[len] != '\n'; len++) {}
    square->dim = len;
    memcpy(square->dat + (row * square->dim), sq, square->dim);
    row++;
  }
  if (sq[0] == '\n') ret = 0;

#if 0
  for(int j = 0; j < square->dim; j++){
    for(int i = 0; i < square->dim; i++){
      printf("%c", square->dat[coord2idx(square, i, j)]);
    }
    printf("\n");
  }
#endif

  int count = 0;
  for (int sub_sz = 1; sub_sz <= square->dim; sub_sz++) {
    for (int i = 0; i < square->dim - sub_sz; i++) {
      for (int j = 0; j < square->dim - sub_sz; j++) {
#if PART == 1
        if (square->dat[coord2idx(square, i, j)] == '#' &&
            square->dat[coord2idx(square, i + sub_sz, j)] == '#' &&
            square->dat[coord2idx(square, i, j + sub_sz)] == '#' &&
            square->dat[coord2idx(square, i + sub_sz, j + sub_sz)] == '#')
          count++;
#elif PART == 2
        for (int rot = 0; rot < sub_sz; rot++) {
          if (square->dat[coord2idx(square, i + rot, j)] == '#' &&
              square->dat[coord2idx(square, i + sub_sz, j + rot)] == '#' &&
              square->dat[coord2idx(square, i, j + sub_sz - rot)] == '#' &&
              square->dat[coord2idx(square, i + sub_sz - rot, j + sub_sz)] ==
                  '#')
            count++;
        }
#endif
      }
    }
  }
  printf("count: %d\n", count);
  return ret;
}

void squ_walk(const char* restrict fname) {
  char square_dat[BUF_LEN * BUF_LEN] = {0};

  c_square_t square;
  square.dim = 0;
  square.dat = square_dat;

  char sq[BUF_LEN];
  FILE* fptr = fopen(fname, "r");

  for (int i = 0; i != 1;) i = sq_iter(fptr, sq, BUF_LEN, &square);

  fclose(fptr);
}

int main(int argc, char** argv) {
  if (argc < 2) return 1;

  squ_walk(argv[1]);

  return 0;
}
