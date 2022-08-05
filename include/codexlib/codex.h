/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#ifndef INC_API__CODEXLIB_CODEX_H
#define INC_API__CODEXLIB_CODEX_H

#include <uni/decl.h>
#include <uni/types/int.h>
#include <uni/types/bound.h>

enum codex_block_coding
{
	CODEX_BLOCK_CODING_UNDEF,
	CODEX_BLOCK_CODING_BINARY,
	CODEX_BLOCK_CODING_CP437,
	CODEX_BLOCK_CODING_UTF8
};

enum codex_block_create_retval
{
	CODEX_BLOCK_CREATE_OK,
	CODEX_BLOCK_CREATE_EXISTS,
	CODEX_BLOCK_CREATE_OOM
};

struct codex_state;

struct codex_block;

#if defined( CFG_DOS ) || defined( CFG_IBMPC )

struct codex_state codex_init( char );

#else /* hosted platform */

struct codex_state codex_init( const char * );

#endif /* defined( CFG_DOS ) || defined( CFG_IBMPC ) */

void codex_fini( struct codex_state * );

enum codex_block_coding codex_block_coding_get( struct codex_block *,
	u16 );

void codex_block_coding_set( struct codex_block *, u16,
	enum codex_block_coding );

u8 codex_block_octet_get( struct codex_block *, u16 );

void codex_block_octet_set( struct codex_block *, u16, u8 );

enum codex_block_create_retval codex_block_create( struct codex_state *,
	u16, u32 );

struct codex_block * codex_block_open( struct codex_state *, u16, u32 );

void codex_block_save( struct codex_state *, struct codex_block * );

void codex_block_close( struct codex_state *, struct codex_block * );

#endif /* INC_API__CODEXLIB_CODEX_H */
