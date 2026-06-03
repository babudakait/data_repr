#include <stdio.h>
#include <string.h>

typedef const char * cstr;

#define BASE 2

void bin_add(cstr a, cstr b, char *result)
{
  int n1 = strlen(a) - 1;
  int n2 = strlen(b) - 1;
  int n3 = (n1 > n2 ? n1 : n2) + 1;
  result[n3 + 1] = '\0';

  int d1, d2, sum, carry = 0;
  while (n3 >= 0)
    {
      d1 = (n1 >= 0) ? a[n1--] - '0' : 0;
      d2 = (n2 >= 0) ? b[n2--] - '0' : 0;

      sum = d1 + d2 + carry;
      carry = sum / BASE;
      result[n3--] = (sum % BASE) + '0';
    }
}

void bin_sub(cstr a, cstr b, char *result)
{
  int n1 = strlen(a) - 1;
  int n2 = strlen(b) - 1;
  int n3 = n1 > n2 ? n1 : n2;
  result[n3 + 1] = '\0';

  int borrow = 0;
  while (n3 >= 0)
    {
      int d1 = (n1 >= 0) ? a[n1--] - '0' : 0;
      int d2 = (n2 >= 0) ? b[n2--] - '0' : 0;

      d1 -= borrow;
      if (d1 < d2)
	{
	  d1 += BASE;
	  borrow = 1;
	}
      else
	{
	  borrow = 0;
	}
      result[n3--] = (d1 - d2) + '0';
    }
}

void bin_mul(cstr a, cstr b, char *result)
{
  int n1 = strlen(a) - 1;
  int n2 = strlen(b) - 1;

  char shifted[100];
  strcpy(shifted, a);
  strcpy(result, "0");
  
  while (n2 >= 0)
    {
      if (b[n2--] == '1')
	bin_add(result, shifted, result);
      strcat(shifted, "0");
    }
}

int bin_cmp(cstr a, cstr b)
{
  while (*a == '0') ++a;
  while (*b == '0') ++b;

  int l1 = strlen(a), l2 = strlen(b);
  return (l1 != l2) ? l1 - l2 : strcmp(a, b);
}

void bin_div(cstr dividend, cstr divisor, char *quo, char *rem)
{
  int n1 = strlen(dividend) - 1;
  int n2 = strlen(divisor) - 1;

  char current[100] = "\0";
  quo[0] = '\0';
  
  for (int i = 0; i <= n1; i++)
    {
      int clen = strlen(current);
      current[clen] = dividend[i];
      current[clen + 1] = '\0';

      if (bin_cmp(current, divisor) >= 0)
	{
	  bin_sub(current, divisor, rem);
	  strcat(quo, "1");
	  strcpy(current, rem);
	}
      else
	{
	  strcat(quo, "0");
	}
    }
  strcpy(rem, current);
}

int main(void)
{
  char result[100], rem[100];
  
  bin_mul("111", "111", result);
  printf("%s\n", result);

  bin_div("111", "111", result, rem);
  printf("%s rem: %s\n", result, rem);
  
  return 0;
}
