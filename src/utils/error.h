/*
    error.h

    Role:
        Single place for fatal errors. Every unrecoverable problem in the
        project (bad input, bad syntax, failed allocation, I/O failure) goes
        through one of these, so the output format is the same everywhere and
        there is exactly one place that calls exit().

    Functions:
        abort_msg   "error: <msg>"                      generic
        abort_errno "error: <msg>: <strerror(errno)>"   failed syscalls/libc
        abort_at    "<path>:<line>: error: <msg>"       problems in source code

    All three take a printf-style format and never return.
*/

#ifndef MYLANG_ERROR_H
#define MYLANG_ERROR_H

#if defined(__GNUC__) || defined(__clang__)
#  define MYLANG_NORETURN __attribute__((noreturn))
#  define MYLANG_PRINTF(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#  define MYLANG_NORETURN
#  define MYLANG_PRINTF(fmt, args)
#endif

MYLANG_NORETURN MYLANG_PRINTF(1, 2)
void abort_msg(const char *fmt, ...);

MYLANG_NORETURN MYLANG_PRINTF(1, 2)
void abort_errno(const char *fmt, ...);

MYLANG_NORETURN MYLANG_PRINTF(3, 4)
void abort_at(const char *path, int line, const char *fmt, ...);

#endif /* MYLANG_ERROR_H */
