/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#ifndef INC__CODEXLIB_BLOCK_H
#define INC__CODEXLIB_BLOCK_H

#include <uni/decl.h>
#include <uni/types/int.h>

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

struct codex_block_mdata
{
	/* lower 32 bits of the block's epoch, denominated in seconds since
	 * January 1, 1970 UTC. */
	u32 epoch_lo;
	/* upper 32 bits of the block's epoch, denominated in seconds since
	 * January 1, 1970 UTC. */
	s32 epoch_hi;
	/* the time the block was created, denominated in seconds relative
	 * to the block's epoch. */
	s32 time_create;
	/* the time the block was last modified, denominated in seconds
	 * relative to the block's epoch. */
	s32 time_modify;
	/* the time the block was last accessed, denominated in seconds
	 * relative to the block's epoch. */
	s32 time_access;
	/* this data is reserved and must be set to and kept at zero. */
	u8 reserved[492];
} UNI_PACKED;

#endif /* INC__CODEXLIB_BLOCK_H */
