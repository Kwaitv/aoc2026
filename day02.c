#include "util.h"
#define BUFF_LEN 2048
#define PART 2

enum waypoint_t { RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET, END };
typedef struct {
  int freq[6];
} waypoint_freq;

enum waypoint_t char2enum(char val) {
  enum waypoint_t ret = END;
  switch (val) {
    case 'r': ret = RED;    break;
    case 'o': ret = ORANGE; break;
    case 'y': ret = YELLOW; break;
    case 'g': ret = GREEN;  break;
    case 'b': ret = BLUE;   break;
    case 'v': ret = VIOLET; break;
    default:  ret = END;    break;
  }
  return ret;
}
char enum2char(enum waypoint_t val) {
  enum waypoint_t ret = END;
  switch (val) {
    case RED:     ret = 'r'; break;
    case ORANGE:  ret = 'o'; break;
    case YELLOW:  ret = 'y'; break;
    case GREEN:   ret = 'g'; break;
    case BLUE:    ret = 'b'; break;
    case VIOLET:  ret = 'v'; break;
    default:      ret = '\n'; break;
  }
  return ret;
}

int c_dist(char curr, char next) {
  enum waypoint_t en_curr = char2enum(curr), en_next = char2enum(next);
  int ret = 0;

  if (next == 10) ret = 0;
  else if (en_curr > en_next) ret += (END - en_curr) + en_next;
  else if (en_curr == en_next) ret += END;
  else ret += en_next - en_curr;

  return ret;
}

int max_dist(waypoint_freq* freq) {
  int dist = 0;
  for (int i = 0; i < END; i++) if (freq->freq[i] > 0) dist += (freq->freq[i] - 1) * 6;

  char curr = 'r';
  for (int i = VIOLET; i > 0; i--) {
    if (freq->freq[i] > 0) {
      char next = enum2char(i);
      dist += c_dist(curr, next);
      curr = next;
    }
  }

  return dist;
}

void path_walk(const char* restrict fname) {
  char waypoints[BUFF_LEN];

#if PART == 1
  F_HANDLE(fname, waypoints, BUFF_LEN, {
    int dist = 0;
    char curr = 'r';
    for (int i = 0; i < BUFF_LEN && waypoints[i] != 0; i++) {
      char next = waypoints[i];
      dist += c_dist(curr, next);
      curr = next;
    }
    printf("Distance Traveled: %d\n", dist);
  })
#elif PART == 2
  F_HANDLE(fname, waypoints, BUFF_LEN, {
    waypoint_freq freq;
    for (int i = 1; i < END; i++) freq.freq[i] = 0;
    freq.freq[RED] = 1;
    for (int i = 0; i < BUFF_LEN && waypoints[i] != 0; i++) {
      enum waypoint_t point = char2enum(waypoints[i]);
      freq.freq[point]++;
    }

    printf("distance:\t%d\n", max_dist(&freq));
  })
#endif
}

int main(int argc, char** argv) {
  if (argc < 2) return 1;

  path_walk(argv[1]);
  return 0;
}
