#include "util.h"

#define PART 2

typedef struct {
  int length, max, min;
  int* dat;
} data_t;

typedef struct {
  int len, max, min;
} len_max_t;

typedef struct {
  int val[3], freq[3];
} mode3_t;

len_max_t file_wcl(const char* restrict fname) {
  char num[20];
  int len = 0;
  int max = 0;
  int min = INT_MAX;

  F_HANDLE(fname, num, 20, {
    ++len;
    int n = atoi(num);
    if (n > max) max = n;
    else if (n < min) min = n;
  })

  len_max_t ret = {len, max, min};

  return ret;
}

void data_load(int* dat_dst, const char* restrict fname) {
  char num[20];
  int i = 0;

  F_HANDLE(fname, num, 20, { dat_dst[i++] = atoi(num); })
}

int main(int argc, char** argv) {
  if (argc < 2) return 1;

  data_t data;
  len_max_t ret = file_wcl(argv[1]);
  data.length = ret.len;
  data.max = ret.max;
  data.min = ret.min;
  data.dat = (int*)malloc(sizeof(int) * data.length);
  data_load(data.dat, argv[1]);

  int* freq = (int*)calloc(data.max - data.min + 1, sizeof(int));

  for (int i = 0; i < data.length; i++) freq[data.dat[i] - data.min]++;

  mode3_t mode3 = {
      {-1, -1, -1},
#if PART == 1
      {0, 0, 0},
#elif PART == 2
      {INT_MAX, INT_MAX, INT_MAX},
#endif
  };

#if 0
  for (int i = 0; i < (data.max - data.min + 1); i++){
    printf("%d  ", i + data.min);
  }
  printf("\n");

  for (int i = 0; i < (data.max - data.min + 1); i++){
    printf("%d   ", freq[i]);
  }
  printf("\n");
#endif

  for (int i = 0; i < (data.max - data.min + 1); i++) {
#if PART == 1
    if (freq[i] > mode3.freq[0]) {
#elif PART == 2
    if (freq[i] < mode3.freq[0] && freq[i] != 0) {
#endif
      mode3.freq[2] = mode3.freq[1];
      mode3.freq[1] = mode3.freq[0];
      mode3.val[2] = mode3.val[1];
      mode3.val[1] = mode3.val[0];

      mode3.freq[0] = freq[i];
      mode3.val[0] = i + data.min;
#if PART == 1
    } else if (freq[i] > mode3.freq[1]) {
#elif PART == 2
    } else if (freq[i] < mode3.freq[1] && freq[i] != 0) {
#endif
    } else if (freq[i] > mode3.freq[1]) {
    } else if (freq[i] > mode3.freq[1]) {
      mode3.freq[2] = mode3.freq[1];
      mode3.val[2] = mode3.val[1];

      mode3.freq[1] = freq[i];
      mode3.val[1] = i + data.min;
#if PART == 1
    } else if (freq[i] > mode3.freq[2]) {
#elif PART == 2
    } else if (freq[i] < mode3.freq[2] && freq[i] != 0) {
#endif
      mode3.freq[2] = freq[i];
      mode3.val[2] = i + data.min;
    }
  }

  for (int i = 0; i < 3; i++) {
    printf("%d,\t%d\n", mode3.val[i], mode3.freq[i]);
  }

  printf("product: %d\n", mode3.val[0] * mode3.val[1] * mode3.val[2]);

  return 0;
}
