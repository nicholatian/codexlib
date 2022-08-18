/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#include "init.h"

struct codex_state * codex_init( const char * path )
{
	struct codex_state * const ret = uni_alloc( sizeof ret );

	if( path == NULL )
	{
		uni_die( );
	}

	uni_memset( ret, 0, sizeof(struct codex_state) );

	ret->path_sz = uni_strlen( path );
	ret->path = uni_alloc( ret->path_sz + 1 );

	uni_memcpy( &(ret->path), path, ret->path_sz );

	ret->path[ret->path_sz] = '\0';

	return ret;
}
