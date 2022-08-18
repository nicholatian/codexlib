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
	/* the octet need not appear in any particular manner. */
	CODEX_BLOCK_CODING_UNDEF,
	/* the octet should appear in binary. */
	CODEX_BLOCK_CODING_BINARY,
	/* the octet should appear using IBM-PC codepage 437. */
	CODEX_BLOCK_CODING_CP437,
	/* the octet coding is UTF-8, i.e. ASCII with hinting for future octets. */
	CODEX_BLOCK_CODING_UTF8
};

enum codex_block_create_retval
{
	/* creation successful. */
	CODEX_BLOCK_CREATE_OK,
	/* block of the given address already exists. */
	CODEX_BLOCK_CREATE_EXISTS,
	/* out of "memory", i.e. there is no more disk space for the block. */
	CODEX_BLOCK_CREATE_OOM
};

/**
 * The opaque structure of a codex state, containing up to a diskette's worth,
 * at least ideally.
 */
struct codex_state;

/**
 * A block in the codex. Although the structure is kept opaque, it is a binary
 * file exactly (65536 + 16384 + 512) = 82432 octets in size. The first 64KiB
 * contain the binary data of the file itself; the following 16KiB contain an
 * ordered list of 65,536 2-bit ordered coding fields (see the enum
 * codex_block_coding). The final 512 bytes contain block-wide metadata.
 */
struct codex_block;

#if defined( CFG_DOS ) || defined( CFG_IBMPC )

struct codex_state * codex_init( char );

#else /* hosted platform */

struct codex_state * codex_init( const char * );

#endif /* defined( CFG_DOS ) || defined( CFG_IBMPC ) */

/**
 * Finalise and deallocate memory for the codex library state.
 */
void codex_fini( struct codex_state * );

/**
 * Get the coding of an octet in a block. The second parameter indexes which
 * octet in the block to read.
 */
enum codex_block_coding codex_block_coding_get( struct codex_block *, u16 );

/**
 * Set the coding of an octet in a block. The second parameter indexes which
 * octet in the block to write.
 */
void codex_block_coding_set( struct codex_block *, u16,
	enum codex_block_coding );

/**
 * Get the epoch of a block, relative to 1 January, 1970 UTC, denominated in
 * seconds.
 */
s64 codex_block_epoch_get( struct codex_block * );

/**
 * Set the epoch of a block, relative to 1 January, 1970 UTC, denominated in
 * seconds.
 */
void codex_block_epoch_set( struct codex_block *, s64 );

/**
 * Get the created time, or "ctime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
s32 codex_block_ctime_get( struct codex_block * );

/**
 * Set the created time, or "ctime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
void codex_block_ctime_set( struct codex_block *, s32 );

/**
 * Get the modified time, or "mtime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
s32 codex_block_mtime_get( struct codex_block * );

/**
 * Set the modified time, or "mtime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
void codex_block_mtime_set( struct codex_block *, s32 );

/**
 * Set the accessed time, or "atime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
s32 codex_block_atime_get( struct codex_block * );

/**
 * Get the accessed time, or "atime", of a block, relative to the block's
 * epoch, denominated in seconds.
 */
void codex_block_atime_set( struct codex_block *, s32 );

/**
 * Read the value of an octet in a block. The second parameter indexes which
 * octet will be read.
 */
u8 codex_block_octet_get( struct codex_block *, u16 );

/**
 * Write the value of an octet in a block. The second parameter indexes which
 * octet will be written to. The third parameter is the octet to write.
 */
void codex_block_octet_set( struct codex_block *, u16, u8 );

/**
 * Creates a new block in the codex state. The second value contains the higher
 * 16 bits of the 48-bit block address, and the third contains its lower 32
 * bits.
 */
enum codex_block_create_retval codex_block_create( struct codex_state *,
	u16, u32 );

/**
 * Open an existing block in the codex state. The second value contains the
 * higher 16 bits of the 48-bit block address, and the third contains its
 * lower 32 bits. Returns NULL if the address does not exist in the codex
 * state.
 */
struct codex_block * codex_block_open( struct codex_state *, u16, u32 );

/**
 * Saves a block to the codex state, ergo committing it from memory into the
 * file system. Does nothing if the given block was not opened already using
 * the codex_block_open() function.
 */
void codex_block_save( struct codex_state *, struct codex_block * );

/**
 * Closes a block out from the codex state, freeing the memory it was using.
 * Does nothing if the given block was not opened already using the
 * codex_block_open() function.
 */
void codex_block_close( struct codex_state *, struct codex_block * );

#endif /* INC_API__CODEXLIB_CODEX_H */
