#ifndef __LINUX_UNALIGNED_H
#define __LINUX_UNALIGNED_H

static inline void put_unaligned_le16(u16 val, void *p)
{
	*(u16 *)p = val;
}

static inline void put_unaligned_le32(u32 val, void *p)
{
	*(u32 *)p = val;
}

#endif
