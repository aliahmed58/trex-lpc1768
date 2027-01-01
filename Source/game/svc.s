          AREA asm_functions, CODE, READONLY				
          EXPORT sys_reset
sys_reset
          ; GameState* state in r0, uint32_t* game_time_s in r1
          svc #1
          bx lr

          EXPORT SVC_Handler
		  IMPORT svc_handler
SVC_Handler
        ; since we're only working on msp so
        mrs r0, msp
        b svc_handler

        END
