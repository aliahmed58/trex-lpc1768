#include "svc.h"
#include "game.h"

static int svc_reset(uint32_t *frame) {
  
}

void svc_dispatch(uint32_t *frame) {
  uint8_t svc_n = ((uint8_t*) frame[6])[-2];
  if (svc_n == 1) {
    svc_reset(frame);
  }
  return;
}

