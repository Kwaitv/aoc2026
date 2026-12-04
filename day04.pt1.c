#include "util.h"
#include <string.h>

#define BUF_LEN 64
#define BUF_LEN_SHORT 16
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


int handle_line(char *barcode){
  int seq_len = strchr(barcode, '\n') - barcode;

  enum colors fake_hash[BUF_LEN_SHORT] = {UNKNOWN};
  int mod = 1;
  for (;mod < BUF_LEN_SHORT; mod++){
    int i = 0;
    for(; i < seq_len; i++){
      enum colors color = par_char(barcode[i]);
      int hash_idx = i % mod;

      if (color == UNKNOWN) continue;

      if(fake_hash[hash_idx] == UNKNOWN || 
         fake_hash[hash_idx] == color) fake_hash[hash_idx] = color;
      else break;
    }
    
    if(i == seq_len) break;

    for (int i = 0; i < mod; i++) fake_hash[i] = UNKNOWN;
  }

  printf("mod: %d\t", mod);
  printf("seq_len: %d\t", seq_len);
  printf("%s", barcode);

  return mod;
}

void count_instr(const char *restrict fname){
  char barcode[BUF_LEN] = {UNKNOWN};
  int total = 0;

  F_HANDLE(fname, barcode, BUF_LEN, {
    total += handle_line(barcode);
  })

  printf("instruction count: %d\n", total);

}

int main(int argc, char **argv){
  if (argc < 2) return 1;
  
  count_instr(argv[1]);

  return 0;
}
