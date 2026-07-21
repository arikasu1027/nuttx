#include <nuttx/config.h>
#include <stdint.h>

uint64_t __atomic_fetch_or_8(volatile uint64_t *ptr, uint64_t val, int memorder)
{
  uint64_t old;
  unsigned long mstatus;
  __asm__ volatile("csrrci %0, mstatus, 0x8" : "=r"(mstatus));
  old = *ptr;
  *ptr = old | val;
  __asm__ volatile("csrw mstatus, %0" :: "r"(mstatus));
  return old;
}
