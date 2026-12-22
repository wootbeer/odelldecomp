/* ne.h: the player's ODELL.EXE and its resource DLLs, read by the port (ne.c) */
#ifndef NE_H
#define NE_H

#include <stddef.h>
#include <stdint.h>

/* Loads and checks ODELL.EXE and the DLLs in dir (SHA-1); 0 on success, else a message in err */
int ne_open_all(const char *dir, char *err, size_t errlen);
/* A module by its file name: 0 is ODELL.EXE; -1 when there is none */
int ne_module(const char *name);
/* A resource as it is in the file. Type and name are numbers (below 0x10000) or strings. */
const uint8_t *ne_resource(int module, const char *type, const char *name, uint32_t *size);
/* A string table entry, as Windows-1252; its length, 0 when there is none */
int ne_string(int module, unsigned id, char *buf, int n);
/* A resource of ODELL.EXE for the window system: dialogs and menus in Win32's format */
const void *exe_resource(const char *type, const char *name, uint32_t *size);
int exe_string(unsigned id, char *buf, int n);
void sha1(const uint8_t *data, size_t len, uint8_t out[20]);

#endif
