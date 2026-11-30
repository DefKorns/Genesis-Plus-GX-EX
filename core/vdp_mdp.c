#include "shared.h"
#include "vdp_mdp.h"

int mdp_mode = 0;
uint8 mdp_regs[0x40];
uint8 cram_amask = 0x7E;
uint8 cram_imask = 0x3F;

void mdp_detect(const uint8 *rom, int size)
{
  mdp_mode = (size > 0x110) && !memcmp(rom + 0x100, "SEGA PROTO MEGA", 15);
  cram_amask = mdp_mode ? 0xFE : 0x7E;
  cram_imask = mdp_mode ? 0x7F : 0x3F;
  memset(mdp_regs, 0, sizeof(mdp_regs));
}

void mdp_memory_map_init(void)
{
  int i;

  if (!mdp_mode)
    return;

  m68k.memory_map[0xc0].read8   = mdp_vdp_read_byte;
  m68k.memory_map[0xc0].read16  = mdp_vdp_read_word;
  m68k.memory_map[0xc0].write8  = mdp_vdp_write_byte;
  m68k.memory_map[0xc0].write16 = mdp_vdp_write_word;

  for (i = 0xd0; i < 0xd2; i++)
  {
    m68k.memory_map[i].read8   = mdp_vram_read_byte;
    m68k.memory_map[i].read16  = mdp_vram_read_word;
    m68k.memory_map[i].write8  = mdp_vram_write_byte;
    m68k.memory_map[i].write16 = mdp_vram_write_word;
  }
}

static int mdp_window(unsigned int address, unsigned int base, unsigned int len)
{
  return (address >= base) && (address < base + len);
}

static void mdp_reg_write(unsigned int n, unsigned int data)
{
  if (n < 0x18)
    vdp_reg_w_ext(n, data & 0xFF, m68k.cycles);
  else if (n < 0x40)
    mdp_regs[n] = data;
}

static void mdp_cram_write(unsigned int index, unsigned int data)
{
  *(uint16 *)&cram[(index & 0x7F) << 1] = ((data & 0xE00) >> 3) | ((data & 0x0E0) >> 2) | ((data & 0x00E) >> 1);
}

unsigned int mdp_vdp_read_byte(unsigned int address)
{
  return vdp_read_byte(address);
}

unsigned int mdp_vdp_read_word(unsigned int address)
{
  address &= 0xFFFFFF;

  if (mdp_window(address, 0xC00100, 0x80))
    return mdp_regs[(address - 0xC00100) >> 1] | (((address - 0xC00100) >> 1) < 0x18 ? reg[(address - 0xC00100) >> 1] : 0);

  if (mdp_window(address, 0xC00200, 0x80))
    return *(uint16 *)&vsram[(address - 0xC00200) & 0x7E];

  if (mdp_window(address, 0xC00400, 0x100))
  {
    unsigned int d = *(uint16 *)&cram[(address - 0xC00400) & 0xFE];
    return ((d & 0x1C0) << 3) | ((d & 0x038) << 2) | ((d & 0x007) << 1);
  }

  return vdp_read_word(address);
}

void mdp_vdp_write_byte(unsigned int address, unsigned int data)
{
  address &= 0xFFFFFF;

  if (mdp_window(address, 0xC00100, 0x80))
  {
    mdp_reg_write((address - 0xC00100) >> 1, data);
    return;
  }

  if (mdp_window(address, 0xC00200, 0x80))
  {
    vsram[((address - 0xC00200) & 0x7F) ^ 1] = data;
    return;
  }

  if (mdp_window(address, 0xC00400, 0x100))
  {
    unsigned int i = (address - 0xC00400) >> 1;
    unsigned int d = *(uint16 *)&cram[i << 1];
    d = ((d & 0x1C0) << 3) | ((d & 0x038) << 2) | ((d & 0x007) << 1);
    d = (address & 1) ? ((d & 0xFF00) | (data & 0xFF)) : ((d & 0x00FF) | ((data & 0xFF) << 8));
    mdp_cram_write(i, d);
    return;
  }

  vdp_write_byte(address, data);
}

void mdp_vdp_write_word(unsigned int address, unsigned int data)
{
  address &= 0xFFFFFF;

  if (mdp_window(address, 0xC00100, 0x80))
  {
    mdp_reg_write((address - 0xC00100) >> 1, data);
    return;
  }

  if (mdp_window(address, 0xC00200, 0x80))
  {
    *(uint16 *)&vsram[(address - 0xC00200) & 0x7E] = data;
    return;
  }

  if (mdp_window(address, 0xC00400, 0x100))
  {
    mdp_cram_write((address - 0xC00400) >> 1, data);
    return;
  }

  vdp_write_word(address, data);
}

unsigned int mdp_vram_read_byte(unsigned int address)
{
  return vram[(address & 0x1FFFF) ^ 1];
}

unsigned int mdp_vram_read_word(unsigned int address)
{
  return *(uint16 *)&vram[address & 0x1FFFE];
}

void mdp_vram_write_byte(unsigned int address, unsigned int data)
{
  vram[(address & 0x1FFFF) ^ 1] = data;
}

void mdp_vram_write_word(unsigned int address, unsigned int data)
{
  *(uint16 *)&vram[address & 0x1FFFE] = data;
}
