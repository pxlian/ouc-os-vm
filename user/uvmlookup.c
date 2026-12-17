#include "kernel/types.h"
#include "user/user.h"

// Parse a complete hexadecimal address, rejecting malformed or overflowing input.
static int
parse_hex(const char *s, uint64 *value)
{
  uint64 result = 0;
  int digits = 0;

  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    s += 2;
  while(*s){
    int digit;
    if(*s >= '0' && *s <= '9')
      digit = *s - '0';
    else if(*s >= 'a' && *s <= 'f')
      digit = *s - 'a' + 10;
    else if(*s >= 'A' && *s <= 'F')
      digit = *s - 'A' + 10;
    else
      return -1;
    if(result > (~(uint64)0 - digit) / 16)
      return -1;
    result = result * 16 + digit;
    digits++;
    s++;
  }
  if(digits == 0)
    return -1;
  *value = result;
  return 0;
}

int
main(int argc, char **argv)
{
  uint64 va;

  if(argc != 2 || parse_hex(argv[1], &va) < 0){
    fprintf(2, "usage: uvmlookup <virtual_address>\n");
    exit(1);
  }
  printf("=== OUC uvmlookup ===\n");
  printf("query VA : %p\n", (void *)va);
  if(vmlookup(va) < 0)
    exit(1);
  exit(0);
}
