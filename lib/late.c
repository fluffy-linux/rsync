/*
 * The libraries that only some transfers need, opened when one does.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, visit the http://fsf.org website.
 */

#include "rsync.h"
#include "late.h"
#include <dlfcn.h>

/* https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define LATE_JSON(name, description, soname) \
	"[{\"feature\":\"" #name "\",\"description\":\"" description \
	"\",\"priority\":\"recommended\",\"soname\":[\"" soname "\"]}]"
#define LATE_NOTE(name, json_) \
static const struct { \
	uint32 namesz, descsz, type; \
	char vendor[4]; \
	char json[sizeof (json_)]; \
} name ## _note __attribute__((used, aligned(4), section(".note.dlopen"))) = { \
	4, sizeof (json_), 0x407c0c0a, "FDO", json_ \
}

#define LATE_DEFINE(symbol) __typeof__(symbol) *late_ ## symbol;
#define LATE_LOAD(symbol) \
	|| (*(void **)&late_ ## symbol = dlsym(lib, #symbol)) == NULL

#define LATE(name, description, soname, SYMBOLS) \
LATE_NOTE(name, LATE_JSON(name, description, soname)); \
SYMBOLS(LATE_DEFINE) \
const char *late_ ## name(void) \
{ \
	static int tried; \
	static char reason[256]; \
	if (!tried) { \
		void *lib = dlopen(soname, RTLD_NOW); \
		if (lib == NULL SYMBOLS(LATE_LOAD)) \
			strlcpy(reason, dlerror(), sizeof reason); \
		tried = 1; \
	} \
	return *reason ? reason : NULL; \
}

#define LATE_STRING(n) #n
#define LATE_SONAME(n) "libcrypto.so." LATE_STRING(n)

LATE(shell, "Run a daemon's commands", "libglibc-shell.so.1", LATE_SHELL)
#ifdef SUPPORT_LATE_ZLIB
LATE(zlib, "Compress with zlib", "libz.so.1", LATE_ZLIB)
#endif
#ifdef SUPPORT_ZSTD
LATE(zstd, "Compress with zstd", "libzstd.so.1", LATE_ZSTD)
#endif
#ifdef SUPPORT_LZ4
LATE(lz4, "Compress with lz4", "liblz4.so.1", LATE_LZ4)
#endif
#ifdef USE_OPENSSL
LATE(crypto, "Checksums by OpenSSL, and SHA ones", LATE_SONAME(OPENSSL_SHLIB_VERSION), LATE_CRYPTO)
#endif
#ifdef HAVE_LIBACL
LATE(acl, "Copy ACLs", "libacl.so.1", LATE_ACL)
#endif
