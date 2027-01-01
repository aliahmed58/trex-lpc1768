#ifndef _SVC_HANDLER_H
#define _SVC_HANDLER_H

#include <stdint.h>

#define SYS_RESET 1

void svc_handler(uint32_t* frame);

#endif // !_SVC_HANDLER_H
