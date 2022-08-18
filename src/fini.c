/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#include "fini.h"

void codex_fini( struct codex_state * s )
{
	if( s == NULL || s->path == NULL )
	{
		return;
	}

	uni_free( s->path );
}
