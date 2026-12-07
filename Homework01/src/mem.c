/**
 * Copyright (c) 2025 Rose-Hulman Institute of Technology. All Rights Reserved.
 *
 * Implementation of the memory area with several types.
 *
 * @author Joshua Yang
 * @date   12/7/2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mem.h"

// The length of the header we are using.
#define HLEN 2 * sizeof(int)

/**
 * Implementation of getmem()
 */
void *
getmem(int nc, int ni)
{
  int *data = malloc(HLEN + nc*sizeof(char) + ni*sizeof(int));
  *data = ni;
  *(data+1) = nc;
  return (void *) (data + 2); //we are keeping ni and nc header in front of data
}

/**
 * Implementation of freemem()
 */
void
freemem(void *mem)
{
  free((int *)mem - 2);
}

/**
 * Implementation of getnc()
 */
int
getnc(void *mem)
{
  return *((int *)mem-1);
}

/**
 * Implementation of getni()
 */
int
getni(void *mem)
{
  return *((int *)mem-2);
}

/**
 * Implementation of getstr()
 */
char *
getstr(void *mem)
{
  if(getnc(mem) == 0)
    return 0;
  else
    return (char *)((int *)mem + getni(mem));
}

/**
 * Implementation of getintptr()
 */
int *
getintptr(void *mem)
{
  if(getni(mem) == 0)
    return 0;
  else
    return mem;
}

/**
 * Implementation of getint_at()
 */
int
getint_at(void *mem, int idx, int *res)
{
  if(idx >= getni(mem))
    return -1;
  *res = *((int *)mem + idx);
  return 0;
}

/**
 * Implementation of setint_at()
 */
int
setint_at(void *mem, int idx, int val)
{
  if(idx >= getni(mem))
    return -1;
  *((int *)mem + idx) = val;
  return 0;
}

/**
 * Implementation of cpstr()
 */
size_t
cpstr(void *mem, const char *str, size_t len)
{
  char *dest = getstr(mem);
  if(len < getnc(mem))
  {
    memcpy(dest, str, len);
    return len+1;
  }
  else
  {
    memcpy(dest, str, getnc(mem) - 1);
    *(dest + getnc(mem)-1) = '\0';
    return getnc(mem);
  }
}
