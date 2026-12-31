#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct _IO_FILE FILE; typedef long fpos_t; int fclose(FILE*); void setbuf(FILE*, char*); int setvbuf(FILE*, char*, int, size_t); int fscanf(FILE*, const char*, ...); int vfscanf(FILE*, const char*, va_list); int fgetc(FILE*); char* fgets(char*, int, FILE*); int fputs(const char*, FILE*); int putc(int, FILE*); int fgetpos(FILE*, fpos_t*); int fseek(FILE*, long, int); int fsetpos(FILE*, const fpos_t*); long ftell(FILE*); void rewind(FILE*); void clearerr(FILE*); int feof(FILE*); int ferror(FILE*); void perror(const char*);
FILE* fopen(const char*, const char*); FILE* freopen(const char*, const char*, FILE*); int remove(const char*); int rename(const char*, const char*); FILE* tmpfile(void); char* tmpnam(char*); int getchar(void); char* gets(char*); int scanf(const char*, ...); int vscanf(const char*, va_list); int putchar(int); int puts(const char*); int vprintf(const char*, va_list); int printf(const char*, ...); int vsnprintf(char*, size_t, const char*, va_list); int vasprintf(char**, const char*, va_list); int sscanf(const char*, const char*, ...); int vsscanf(const char*, const char*, va_list); int sprintf(char*, const char*, ...); int vsprintf(char*, const char*, va_list); int fprintf(FILE*, const char*, ...); int vfprintf(FILE*, const char*, va_list); int getc(FILE*); int ungetc(int, FILE*); int fputc(int, FILE*); int fflush(FILE*); size_t fwrite(const void*, size_t, size_t, FILE*); size_t fread(void*, size_t, size_t, FILE*); int snprintf(char*, size_t, const char*, ...);
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#ifdef __cplusplus
}
#endif
