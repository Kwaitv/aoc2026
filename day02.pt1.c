#include "util.h"

#define BUFF_LEN 2048

enum waypoint_t {
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  VIOLET,
  END
};

enum waypoint_t char2enum(char val){
  enum waypoint_t ret = END;
  switch(val){
    case 'r': ret = RED; break;
    case 'o': ret = ORANGE; break;
    case 'y': ret = YELLOW; break;
    case 'g': ret = GREEN; break;
    case 'b': ret = BLUE; break;
    case 'v': ret = VIOLET; break;
    default: ret = END; break;
  }
  return ret;
}

int c_dist(char curr, char next){
  enum waypoint_t en_curr = char2enum(curr),
                en_next = char2enum(next);
  int ret = 0;

  if (next == 10){
    ret = 0;
  } else if (en_curr > en_next){
    ret += (END - en_curr) + en_next;
  } else if (en_curr == en_next){
    ret += END;
  } else {
    ret += en_next - en_curr;
  }
  //printf("%d ", ret);

  return ret;
}

void path_walk(const char *restrict fname){
  char waypoints[BUFF_LEN];

  F_HANDLE(fname, waypoints, BUFF_LEN, {
      int dist = 0;
      char curr = 'r';
      for(int i = 0; i < BUFF_LEN && waypoints[i] != 0; i++){
        char next = waypoints[i];
        //printf("%c", waypoints[i]);
        dist += c_dist(curr, next);
        curr = next;
      }
      printf("Distance Traveled: %d\n", dist);
  })

}

int main(int argc, char **argv){
  if (argc < 2) return 1;

  path_walk(argv[1]);
  return 0;
}
