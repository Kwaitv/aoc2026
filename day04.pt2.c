#include "util.h"

#define BUF_LEN 8192
#define PART 1

enum colors { UNKNOWN, RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET};

enum colors par_char(char a){
  switch (a) {
    case 'r': return RED;
    case 'o': return ORANGE;
    case 'y': return YELLOW;
    case 'g': return GREEN;
    case 'b': return BLUE;
    case 'v': return VIOLET;
    default: return UNKNOWN;
  }
}

typedef struct {
  int status, end;
} line_stat_t;

// return 0 if all pass, 1 otherwise | offset
line_stat_t handle_line(char *barcode, enum colors *fake_hash, int start, int mod){
  int seq_len = strchr(barcode, '\n') - barcode;
  int i = 0;

  for (; i < seq_len; i++){
    enum colors color = par_char(barcode[i]);
    int hash_idx = (start + i) % mod;

    if (color == UNKNOWN) continue;

    if (fake_hash[hash_idx] == UNKNOWN ||
        fake_hash[hash_idx] == color) fake_hash[hash_idx] = color;
    else break;
  }

  line_stat_t line_stat = {
    (i == seq_len) ? 0 : 1,
    seq_len
  };

  return line_stat;
}

void count_instr(const char *restrict fname){
  char barcode[BUF_LEN] = {UNKNOWN};
  int total = 0;
  int mod = 1;

  enum colors *fake_hash = calloc(sizeof(enum colors), BUF_LEN);

  for (; mod < BUF_LEN; mod++){
    for(int i = 0; i < mod; i++) fake_hash[i] = UNKNOWN;

    int ret = 0;
    int start = 0;
    F_HANDLE(fname, barcode, BUF_LEN, {
      line_stat_t stat = handle_line(barcode, fake_hash, start, mod);
      ret += stat.status;
      start += stat.end;
    })

    if (ret == 0) break;
  }
  free(fake_hash);

  printf("instruction count: %d\n", mod);

}

int main(int argc, char **argv){
  if (argc < 2) return 1;
  
  count_instr(argv[1]);

  return 0;
}
