#ifndef _RIT_H
#define _RIT_H

#include <stdint.h>

extern void init_rit( uint32_t RITInterval );
extern void enable_rit( void );
extern void disable_rit( void );
extern void reset_rit( void );

extern void RIT_IRQHandler (void);


#endif
