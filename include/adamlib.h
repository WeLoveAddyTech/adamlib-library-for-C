
#ifndef ADAMLIB_H
#define ADAMLIB_H

/*
 * AdamLib - Personal C Library
 * Version: 0.1.0
 */

#define ADAMLIB_VERSION_MAJOR 0
#define ADAMLIB_VERSION_MINOR 1
#define ADAMLIB_VERSION_PATCH 0

/* Math module */
int ad_min_int(int a, int b);
int ad_max_int(int a, int b);
int ad_is_even(int n);
int ad_is_odd(int n);
char *get_text(const char *prompt);
int get_int(const char *prompt);
float get_float(const char *prompt);


#endif
