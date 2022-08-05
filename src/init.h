/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#ifndef INC__CODEXLIB_INIT_H
#define INC__CODEXLIB_INIT_H

#include "state.h"

#if defined( CFG_DOS ) || defined( CFG_IBMPC )

struct codex_state codex_init( char );

#else /* hosted platform */

struct codex_state codex_init( const char * );

#endif /* defined( CFG_DOS ) || defined( CFG_IBMPC ) */

#endif /* INC__CODEXLIB_INIT_H */
