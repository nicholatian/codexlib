/*****************************************************************************\
 *                                   Codex                                   *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                Released under THE STRONGEST PUBLIC LICENSE                *
\*****************************************************************************/

#include "block.h"

enum codex_block_coding codex_block_coding_get( struct codex_block * b,
	u16 idx )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	{
		/* get the real physical octet index in memory. */
		const u16 real_idx = idx >> 2;
		/* get the "sub-"index for which quarter of the real octet we want. */
		const u16 sub_idx = idx & 3;
		/* get the quad of coding values containing the value we want. */
		const u8 quad = b->coding[real_idx];
		/* get which of the four values we are after. */
		const u8 ret = sub_idx == 0 ? quad & 3
			: sub_idx == 1 ? (quad >> 2) & 3
			: sub_idx == 2 ? (quad >> 4) & 3
			: quad >> 6;

		return (enum codex_block_coding)ret;
	}
}

void codex_block_coding_set( struct codex_block * b, u16 idx,
	enum codex_block_coding c )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	{
		/* get the real physical octet index in memory. */
		const u16 real_idx = idx >> 2;
		/* get the "sub-"index for which quarter of the real octet we want. */
		const u16 sub_idx = idx & 3;
		/* get the quad of coding values containing the value we want. */
		const u8 old_quad = b->coding[real_idx];
		const u8 old0 = old_quad & 3;
		const u8 old1 = (old_quad >> 2) & 3;
		const u8 old2 = (old_quad >> 4) & 3;
		const u8 old3 = old_quad >> 6;
		/* construct the new octet with the new value in place. */
		const u8 new =
			sub_idx == 0 ? (u8)c | (old1 << 2) | (old2 << 4) | (old3 << 6) :
			sub_idx == 1 ? old0 | ((u8)c << 2) | (old2 << 4) | (old3 << 6) :
			sub_idx == 2 ? old0 | (old1 << 2) | ((u8)c << 4) | (old3 << 6) :
			old0 | (old1 << 2) | (old2 << 4) | ((u8)c << 6);

		/* place the new octet into working memory. */
		b->coding[real_idx] = new;
	}
}

s64 codex_block_epoch_get( struct codex_block * b )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	return b->mdata.epoch;
}

void codex_block_epoch_set( struct codex_block * b, s64 n )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	b->mdata.epoch = n;
}

s32 codex_block_ctime_get( struct codex_block * b )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	return b->mdata.ctime;
}

void codex_block_ctime_set( struct codex_block * b, s32 n )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	b->mdata.ctime = n;
}

s32 codex_block_mtime_get( struct codex_block * b )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	return b->mdata.mtime;
}

void codex_block_mtime_set( struct codex_block * b, s32 n )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	b->mdata.mtime = n;
}

s32 codex_block_atime_get( struct codex_block * b )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	return b->mdata.atime;
}

void codex_block_atime_set( struct codex_block * b, s32 n )
{
	if(b == NULL)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	b->mdata.atime = n;
}

u8 codex_block_octet_get( struct codex_block * b, u16 idx )
{
	if(b == NULL || (u32)idx > CODEX_BLOCK_DATA_SZ)
	{
		uni_die( );

		/* UNREACHABLE */
		return 0;
	}

	return b->data[idx];
}

void codex_block_octet_set( struct codex_block * b, u16 idx, u8 val )
{
	if(b == NULL || (u32)idx > CODEX_BLOCK_DATA_SZ)
	{
		uni_die( );

		/* UNREACHABLE */
		return;
	}

	b->data[idx] = val;
}

enum codex_block_create_retval codex_block_create( struct codex_state * s,
	u16 hi, u32 lo )
{
}
