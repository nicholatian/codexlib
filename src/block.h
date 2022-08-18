/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#ifndef INC__CODEXLIB_BLOCK_H
#define INC__CODEXLIB_BLOCK_H

#include <codexlib/codex.h>

#define _XOPEN_SOURCE 700

#include <dirent.h>
#include <uni/decl.h>
#include <uni/types/int.h>
#include <unistd.h>
#include <sys/types.h>

#include "state.h"

enum
{
	/* number of octets in a codex block. */
	CODEX_BLOCK_DATA_SZ = 65536,
	/* div by 4 since coding takes up 2 bits, which is 1/4 of an octet */
	CODEX_CODING_FACTOR = 4
};

struct codex_block_mdata
{
	/* the block's epoch, denominated in seconds since
	 * January 1, 1970 UTC. */
	s64 epoch;
	/* the time the block was created, denominated in seconds relative
	 * to the block's epoch. */
	s32 ctime;
	/* the time the block was last modified, denominated in seconds
	 * relative to the block's epoch. */
	s32 mtime;
	/* the time the block was last accessed, denominated in seconds
	 * relative to the block's epoch. */
	s32 atime;
	/* this data is reserved and must be set to and kept at zero. */
	u8 reserved[492];
} UNI_PACKED;

struct codex_block
{
	u8 data[CODEX_BLOCK_DATA_SZ];
	u8 coding[CODEX_BLOCK_DATA_SZ / CODEX_CODING_FACTOR];
	struct codex_block_mdata mdata;
} UNI_PACKED;

#endif /* INC__CODEXLIB_BLOCK_H */
