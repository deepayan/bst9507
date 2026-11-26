/*    DIR.H
 *******************************************************************************
 * Copyright (C) 1990-1996 Mark Adler, Richard B. Wales, Jean-loup Gailly,     *
 * Kai Uwe Rommel, Onno van der Linden, Christian Spieler and Igor Mandrichenko*
 * Permission is granted to any individual or institution to use, copy, or     *
 * redistribute this software so long as all of the original files are included*
 * ,that it is not sold for profit, and that this copyright notice is retained.*
 *******************************************************************************
 */

#include <stdlib.h>
#include <string.h>
#include <descrip.h>
#include <rms.h>
#include <ssdef.h>
#include <starlet.h>

#define PATH_START      '['
#define PATH_END        ']'
#define PATH_SEPARATOR  '.'

/* Extra malloc() space in names for cutpath() */

#define PAD 5         /* may have to change .FOO] to ]FOO.DIR;1 */


typedef struct dirent {
  int d_wild;                /* flag for wildcard vs. non-wild */
  struct FAB fab;
  struct NAM nam;
  char d_qualwildname[NAM$C_MAXRSS + 1];
  char d_name[NAM$C_MAXRSS + 1];
} DIR;


void vms_wild (char *, DIR *);
DIR *opendir (const char *);
struct dirent *readdir (DIR *);
char *readd (DIR *);
#define closedir free

char wild_version_part[10]=";*\0";
