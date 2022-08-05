/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#ifndef INC__CODEXLIB_STATE_H
#define INC__CODEXLIB_STATE_H

#include <uni/types/int.h>

#include "block.h"

enum
{
	CODEX_MAX_BLOCKS = 24,
	CODEX_BLOCK_SIZE = 65536,
	/* div by 4 since coding takes up 2 bits, which is 1/4 of an octet */
	CODEX_CODING_FACTOR = 4
};

struct codex_state
{
	u8 addr[CODEX_MAX_BLOCKS * 6];
	u8 block[CODEX_MAX_BLOCKS][65536];
	u8 coding[CODEX_MAX_BLOCKS][CODEX_BLOCK_SIZE / CODEX_CODING_FACTOR];
	struct codex_block_mdata mdata[CODEX_MAX_BLOCKS];
};

#endif /* INC__CODEXLIB_STATE_H */
