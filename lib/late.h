/*
 * The libraries that only some transfers need, opened by lib/late.c when one
 * does.
 *
 * late_NAME() opens the library and returns NULL, or the reason why it can't
 * be used.  Code calls it before the library's functions, which are then
 * called as ever, by the macros below.  Include this after the library's own
 * headers.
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

#define LATE_SHELL(_) _(system)
extern __typeof__(system) *late_system;
const char *late_shell(void);

#ifdef EXTERNAL_ZLIB
#define SUPPORT_LATE_ZLIB 1
#endif

#ifdef SUPPORT_LATE_ZLIB
#include <zlib.h>
#define LATE_ZLIB(_) \
	_(deflateInit2_) _(deflateReset) _(deflate) _(inflateInit2_) \
	_(inflateReset) _(inflate) _(inflateSyncPoint)
#define _(f) extern __typeof__(f) *late_##f;
LATE_ZLIB(_)
#undef _
const char *late_zlib(void);
#define deflateInit2_(...) ((*late_deflateInit2_)(__VA_ARGS__))
#define deflateReset(...) ((*late_deflateReset)(__VA_ARGS__))
#define deflate(...) ((*late_deflate)(__VA_ARGS__))
#define inflateInit2_(...) ((*late_inflateInit2_)(__VA_ARGS__))
#define inflateReset(...) ((*late_inflateReset)(__VA_ARGS__))
#define inflate(...) ((*late_inflate)(__VA_ARGS__))
#define inflateSyncPoint(...) ((*late_inflateSyncPoint)(__VA_ARGS__))
#endif

#ifdef SUPPORT_ZSTD
#include <zstd.h>
#define LATE_ZSTD(_) \
	_(ZSTD_minCLevel) _(ZSTD_maxCLevel) _(ZSTD_createCCtx) \
	_(ZSTD_CCtx_setParameter) _(ZSTD_compressStream2) _(ZSTD_isError) \
	_(ZSTD_createDCtx) _(ZSTD_DStreamOutSize) _(ZSTD_decompressStream)
#define _(f) extern __typeof__(f) *late_##f;
LATE_ZSTD(_)
#undef _
const char *late_zstd(void);
#define ZSTD_minCLevel(...) ((*late_ZSTD_minCLevel)(__VA_ARGS__))
#define ZSTD_maxCLevel(...) ((*late_ZSTD_maxCLevel)(__VA_ARGS__))
#define ZSTD_createCCtx(...) ((*late_ZSTD_createCCtx)(__VA_ARGS__))
#define ZSTD_CCtx_setParameter(...) ((*late_ZSTD_CCtx_setParameter)(__VA_ARGS__))
#define ZSTD_compressStream2(...) ((*late_ZSTD_compressStream2)(__VA_ARGS__))
#define ZSTD_isError(...) ((*late_ZSTD_isError)(__VA_ARGS__))
#define ZSTD_createDCtx(...) ((*late_ZSTD_createDCtx)(__VA_ARGS__))
#define ZSTD_DStreamOutSize(...) ((*late_ZSTD_DStreamOutSize)(__VA_ARGS__))
#define ZSTD_decompressStream(...) ((*late_ZSTD_decompressStream)(__VA_ARGS__))
#endif

#ifdef SUPPORT_LZ4
#include <lz4.h>
#define LATE_LZ4(_) \
	_(LZ4_compressBound) _(LZ4_compress_default) _(LZ4_decompress_safe)
#define _(f) extern __typeof__(f) *late_##f;
LATE_LZ4(_)
#undef _
const char *late_lz4(void);
#define LZ4_compressBound(...) ((*late_LZ4_compressBound)(__VA_ARGS__))
#define LZ4_compress_default(...) ((*late_LZ4_compress_default)(__VA_ARGS__))
#define LZ4_decompress_safe(...) ((*late_LZ4_decompress_safe)(__VA_ARGS__))
#endif

#ifdef USE_OPENSSL
#include <openssl/evp.h>
#include <openssl/opensslv.h>
#define LATE_CRYPTO(_) \
	_(EVP_get_digestbyname) _(EVP_MD_CTX_new) _(EVP_DigestInit_ex) \
	_(EVP_DigestUpdate) _(EVP_DigestFinal_ex)
#define _(f) extern __typeof__(f) *late_##f;
LATE_CRYPTO(_)
#undef _
const char *late_crypto(void);
#define EVP_get_digestbyname(...) ((*late_EVP_get_digestbyname)(__VA_ARGS__))
#define EVP_MD_CTX_new(...) ((*late_EVP_MD_CTX_new)(__VA_ARGS__))
#define EVP_DigestInit_ex(...) ((*late_EVP_DigestInit_ex)(__VA_ARGS__))
#define EVP_DigestUpdate(...) ((*late_EVP_DigestUpdate)(__VA_ARGS__))
#define EVP_DigestFinal_ex(...) ((*late_EVP_DigestFinal_ex)(__VA_ARGS__))
#endif

#ifdef HAVE_LIBACL
#include <sys/acl.h>
#include <acl/libacl.h>
#define LATE_ACL(_) \
	_(acl_get_entry) _(acl_get_tag_type) _(acl_get_permset) \
	_(acl_get_perm) _(acl_get_qualifier) _(acl_get_file) _(acl_free) \
	_(acl_init) _(acl_create_entry) _(acl_set_tag_type) \
	_(acl_set_qualifier) _(acl_clear_perms) _(acl_add_perm) \
	_(acl_set_permset) _(acl_valid) _(acl_set_file) \
	_(acl_delete_def_file) _(acl_get_file_at) _(acl_set_file_at) \
	_(acl_delete_def_file_at)
#define _(f) extern __typeof__(f) *late_##f;
LATE_ACL(_)
#undef _
const char *late_acl(void);
#define acl_get_entry(...) ((*late_acl_get_entry)(__VA_ARGS__))
#define acl_get_tag_type(...) ((*late_acl_get_tag_type)(__VA_ARGS__))
#define acl_get_permset(...) ((*late_acl_get_permset)(__VA_ARGS__))
#define acl_get_perm(...) ((*late_acl_get_perm)(__VA_ARGS__))
#define acl_get_qualifier(...) ((*late_acl_get_qualifier)(__VA_ARGS__))
#define acl_get_file(...) ((*late_acl_get_file)(__VA_ARGS__))
#define acl_free(...) ((*late_acl_free)(__VA_ARGS__))
#define acl_init(...) ((*late_acl_init)(__VA_ARGS__))
#define acl_create_entry(...) ((*late_acl_create_entry)(__VA_ARGS__))
#define acl_set_tag_type(...) ((*late_acl_set_tag_type)(__VA_ARGS__))
#define acl_set_qualifier(...) ((*late_acl_set_qualifier)(__VA_ARGS__))
#define acl_clear_perms(...) ((*late_acl_clear_perms)(__VA_ARGS__))
#define acl_add_perm(...) ((*late_acl_add_perm)(__VA_ARGS__))
#define acl_set_permset(...) ((*late_acl_set_permset)(__VA_ARGS__))
#define acl_valid(...) ((*late_acl_valid)(__VA_ARGS__))
#define acl_set_file(...) ((*late_acl_set_file)(__VA_ARGS__))
#define acl_delete_def_file(...) ((*late_acl_delete_def_file)(__VA_ARGS__))
#define acl_get_file_at(...) ((*late_acl_get_file_at)(__VA_ARGS__))
#define acl_set_file_at(...) ((*late_acl_set_file_at)(__VA_ARGS__))
#define acl_delete_def_file_at(...) ((*late_acl_delete_def_file_at)(__VA_ARGS__))
#endif
