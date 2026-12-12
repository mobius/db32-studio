#ifndef DB32_H
#define DB32_H
#ifdef DB_TCC_LINUX
#include "linux-abi.h"
#else
#include <stdint.h>
#include <stddef.h>
#endif
#define DB_WIDTH 160
#define DB_HEIGHT 120
#define DB_RATE 48000
#define DB_FRAME_TICKS 204800
typedef struct DB32 DB32;
typedef void (*DBAudio)(void *user, const float *stereo, unsigned frames);
enum { DB_LEFT=1, DB_RIGHT=2, DB_UP=4, DB_DOWN=8, DB_A=16, DB_B=32,
       DB_START=64, DB_SELECT=128, DB_POINTER=256, DB_INPUT_RAM=0x2c000 };
/* Opt in after loading. Multiple transitions between frames are accumulated. */
void db_input(DB32 *,uint32_t held,int x,int y);
DB32 *db_create(void);
void db_destroy(DB32 *);
int db_load(DB32 *,const uint8_t *cart,size_t bytes);
int db_frame(DB32 *,DBAudio,void *);
const uint8_t *db_rgb(const DB32 *);
uint32_t db_peek(const DB32 *,uint32_t ram_address);
const char *db_error(const DB32 *);
uint32_t db_gpu_ticks(const DB32 *);
uint32_t db_dispatches(const DB32 *);
#endif
