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
	CODEX_MAX_OPEN_BLOCKS = 24
};

struct codex_state
{
#if defined( CFG_DOS ) || defined( CFG_IBMPC )
#else
	char * path;
	ptri path_sz;
#endif /* defined( CFG_DOS ) || defined( CFG_IBMPC ) */
	u16 addr_hi[CODEX_MAX_OPEN_BLOCKS];
	u32 addr_lo[CODEX_MAX_OPEN_BLOCKS];
	struct codex_block block[CODEX_MAX_OPEN_BLOCKS];
};

#endif /* INC__CODEXLIB_STATE_H */
