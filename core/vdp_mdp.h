#ifndef _VDP_MDP_H_
#define _VDP_MDP_H_

#include "types.h"

extern int mdp_mode;
extern uint8 mdp_regs[0x40];
extern uint8 cram_amask;
extern uint8 cram_imask;

extern void mdp_detect(const uint8 *rom, int size);
extern void mdp_memory_map_init(void);
extern void vdp_reg_w_ext(unsigned int r, unsigned int d, unsigned int cycles);

extern unsigned int mdp_vdp_read_byte(unsigned int address);
extern unsigned int mdp_vdp_read_word(unsigned int address);
extern void mdp_vdp_write_byte(unsigned int address, unsigned int data);
extern void mdp_vdp_write_word(unsigned int address, unsigned int data);
extern unsigned int mdp_vram_read_byte(unsigned int address);
extern unsigned int mdp_vram_read_word(unsigned int address);
extern void mdp_vram_write_byte(unsigned int address, unsigned int data);
extern void mdp_vram_write_word(unsigned int address, unsigned int data);

#endif
