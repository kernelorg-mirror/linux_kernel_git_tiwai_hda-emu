#ifndef _LINUX_IOPOLL_H
#define _LINUX_IOPOLL_H

#define readb_poll_timeout(addr, val, cond, delay_us, timeout_us) ({0;})
#define readw_poll_timeout(addr, val, cond, delay_us, timeout_us) ({0;})
#define readl_poll_timeout(addr, val, cond, delay_us, timeout_us) ({0;})

#endif

